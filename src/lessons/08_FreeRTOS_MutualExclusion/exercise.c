/**
 * @file exercise.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Exercise for the FreeRTOS Mutual Exclusion 
 * @version 0.1
 * @date 2026-07-21
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 8) && (LESSON_TYPE == EXERCISE)
#include "rtos_common.h"
#include "rtos_tasks.h"

/* Macro definitions for task parameters */
#define TASK_SW1_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_SW1_PRIORITY        (tskIDLE_PRIORITY + 2)

#define TASK_SW2_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_SW2_PRIORITY        (tskIDLE_PRIORITY + 2)

#define TASK_PRINT_MSG_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_PRINT_MSG_PRIORITY        (tskIDLE_PRIORITY + 3)

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 08 -- FreeRTOS MutualExclusion";

static circular_buffer_t circular_buffer = {.produce_count = 0, .consume_count = 0, .data = {0}};

static SemaphoreHandle_t circular_buffer_mutex;

//extern cyhal_uart_t cy_retarget_io_uart_obj;

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_init_event_groups(void);

static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);

static void task_application_sw1(void *arg);
static void task_application_sw2(void *arg);
static void task_application_print_msg(void *arg);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void  application_start(void)
{
    platform_print_banner(LESSON_NAME);

    /* Initialize hardware */
    hw_init();

    rtos_init_queues();
    rtos_init_mutexes();
    rtos_init_event_groups();

    rtos_register_gatekeeper_tasks();
    rtos_register_application_tasks();

    /* Create the tasks */
    vTaskStartScheduler();

    while(1)
    {
            /* The scheduler should never return, but if it does, loop indefinitely */
    };
}


/******************************************************************************
 * The initialization of the hardware is done in this function.  
 ******************************************************************************/
static void hw_init(void)
{
    /* Console UART, SPI, and I2C Interfaces have already been initialized as part of the UW BSP initialization */

    hw_init_buttons();

}

/******************************************************************************
 * Any Non-Gatekeeper RTOS Queues should be initialized in this function. 
 ******************************************************************************/
static void rtos_init_queues(void)
{
}

/******************************************************************************
 * ALL RTOS Mutexes should be initialized in this function.
 ******************************************************************************/
static void rtos_init_mutexes(void)
{
    /* Initialize the circular buffer mutex */
    circular_buffer_mutex = xSemaphoreCreateMutex();

    if(circular_buffer_mutex == NULL)
    {
        /* The mutex was not created successfully.  Loop indefinitely */
        while(1);
    }

    /* Give the circular buffer mutex */
    xSemaphoreGive(circular_buffer_mutex);

}

/******************************************************************************
 * The initialization of RTOS Event Groups is done in this function.
 ******************************************************************************/
static void rtos_init_event_groups(void)
{
}


/******************************************************************************
 * The registration of Gatekeeper tasks is done in this function.   
 ******************************************************************************/
static void rtos_register_gatekeeper_tasks(void)
{
    /* Create the Console Tasks */
    if(!register_task_console()) {
        // Handle error
        printf("Failed to register console task\n");
        while(1);
    }
}

/******************************************************************************
 * The registration Application Tasks is done in this function.
 ******************************************************************************/
static void rtos_register_application_tasks(void)
{
    xTaskCreate(task_application_sw1, "SW1 Pressed", TASK_SW1_STACK_SIZE, NULL, TASK_SW1_PRIORITY, NULL);
    xTaskCreate(task_application_sw2, "SW2 Pressed", TASK_SW2_STACK_SIZE, NULL, TASK_SW2_PRIORITY, NULL);
    xTaskCreate(task_application_print_msg, "Print MSG", TASK_PRINT_MSG_STACK_SIZE, NULL, TASK_PRINT_MSG_PRIORITY, NULL);
}

static void task_application_sw1(void *arg) {
    while (1) {
        if (!buttons_sw1_pressed()) {
            vTaskDelay(pdMS_TO_TICKS(10));
            continue;
        }

        xSemaphoreTake(circular_buffer_mutex, portMAX_DELAY);
        for (int i = 0; i < 10; i++) {
            while (circular_buffer_add(&circular_buffer, 'A') != CB_SUCCESS) {
                vTaskDelay(pdMS_TO_TICKS(10));
            }
            for (volatile int j = 0; j < 1000000; j++) {
                // Busy wait to simnulate more processing time
            }
        }

        while (circular_buffer_add(&circular_buffer, '\n') != CB_SUCCESS) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        while (circular_buffer_add(&circular_buffer, '\r') != CB_SUCCESS) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        xSemaphoreGive(circular_buffer_mutex);
    }
}

static void task_application_sw2(void *arg) {
    while (1) {
        if (!buttons_sw2_pressed()) {
            vTaskDelay(pdMS_TO_TICKS(10));
            continue;
        }

        xSemaphoreTake(circular_buffer_mutex, portMAX_DELAY);
        for (int i = 0; i < 10; i++) {
            while (circular_buffer_add(&circular_buffer, 'B') != CB_SUCCESS) {
                vTaskDelay(pdMS_TO_TICKS(10));
            }
            for (volatile int j = 0; j < 1000000; j++) {
                // Busy wait to simnulate more processing time
            }
        }

        while (circular_buffer_add(&circular_buffer, '\n') != CB_SUCCESS) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        while (circular_buffer_add(&circular_buffer, '\r') != CB_SUCCESS) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        xSemaphoreGive(circular_buffer_mutex);
    }
}

static void task_application_print_msg(void *arg){
    char c;
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1));
        
        xSemaphoreTake(circular_buffer_mutex, portMAX_DELAY);
        cb_status_t status = circular_buffer_remove(&circular_buffer, &c);
        xSemaphoreGive(circular_buffer_mutex);
        if (status == CB_SUCCESS) {
            cyhal_uart_putc(&cy_retarget_io_uart_obj, (uint32_t)c);
        }
    }
    
}

#endif