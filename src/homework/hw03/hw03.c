/**
 * @file Homework 03
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-10-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 3) && (LESSON_TYPE == HOMEWORK)
#include <stdio.h>
#include "bsp.h"
#include "platform.h"
#include "between.h"

#include "rtos_common.h"
#include "rtos_tasks.h"

#define TASK_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY        (tskIDLE_PRIORITY + 1)
/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char     LESSON_NAME[] = "Fall 2026 - HW03 - Between Sensors";
cyhal_trng_t    trng_obj;

//SemaphoreHandle_t i2c_mutex = NULL;
extern SemaphoreHandle_t LCD_Mutex;
//extern SemaphoreHandle_t spi_mutex;


 /******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_init_event_groups(void);

static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);

static void task_system_control(void *param);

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
    /* Enable the random number generator */
    cyhal_trng_init(&trng_obj);

    hw_init_buttons();
    hw_init_rgb_led_pwm();
    hw_init_buzzer();
    hw_init_lcd();
    //spi_init();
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
    //i2c_mutex = xSemaphoreCreateMutex();

    /*
    if(i2c_mutex == NULL)
    {
        // The mutex was not created successfully.  Loop indefinitely 
        while(1);
    }

    xSemaphoreGive(i2c_mutex);
    */

    LCD_Mutex = xSemaphoreCreateMutex();
    if (LCD_Mutex == NULL) { 
        while (true);
    }

    /*
    spi_mutex = xSemaphoreCreateMutex();

    if(spi_mutex == NULL)
    {
        while(1);
    }

    xSemaphoreGive(spi_mutex);
    */
}

/******************************************************************************
 * The initialization of RTOS Event Groups is done in this function.
 ******************************************************************************/
static void rtos_init_event_groups(void)
{
    rtos_events_init();
}


/******************************************************************************
 * The registration of Gatekeeper tasks is done in this function.   
 ******************************************************************************/
static void rtos_register_gatekeeper_tasks(void)
{
    register_task_console();
    //register_task_io_expander(i2c_mutex);
    register_task_joystick();
    //register_task_eeprom(i2c_mutex);
}

/******************************************************************************
 * The registration Application Tasks is done in this function.
 ******************************************************************************/
static void rtos_register_application_tasks(void)
{
    xTaskCreate(
        task_system_control,
        "System Control Task",
        TASK_STACK_SIZE,
        NULL,
        TASK_PRIORITY,
        NULL
    );
}

static void task_system_control(void *param)
{
    (void)param; // Unused parameter

    while (1)
    {
        vTaskSuspend(NULL); // Suspend the task 
    }
}  
#endif