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

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_init_event_groups(void);

static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);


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
}

/******************************************************************************
 * The registration Application Tasks is done in this function.
 ******************************************************************************/
static void rtos_register_application_tasks(void)
{
}


#endif