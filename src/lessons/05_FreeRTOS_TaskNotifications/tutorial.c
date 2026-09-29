#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 5) && (LESSON_TYPE == TUTORIAL)
#include "rtos_common.h"
#include "rtos_tasks.h"
#include "bsp.h"


/* Macro definitions for task parameters */
#define TASK_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY        (tskIDLE_PRIORITY + 1)


/* Red LED macros from bsp.h */
///#define BSP_PIN_RGB_RED        P9_0
//#define BSP_PORT_RGB_RED       GPIO_PRT9
//#define BSP_MASK_RGB_RED       (1 << 0)


/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Tutorial 05 -- FreeRTOS TaskNotifications";

static TaskHandle_t TaskHandle_Red_ON = NULL;
static TaskHandle_t TaskHandle_Red_OFF = NULL;

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_init_event_groups(void);

static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);

static void rtos_application_task_sw1(void *arg);
static void rtos_application_task_rgb_red_on(void *arg);
static void rtos_application_task_rgb_red_off(void *arg);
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
    hw_init_rgb_led_gpio();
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
}

/******************************************************************************
 * The registration Application Tasks is done in this function.
 ******************************************************************************/
static void rtos_register_application_tasks(void)
{
    /* create task*/
    xTaskCreate(
        rtos_application_task_rgb_red_on,
        "LED Red On",
        TASK_STACK_SIZE,
        NULL,
        TASK_PRIORITY,
        &TaskHandle_Red_ON
    );

    xTaskCreate(
        rtos_application_task_rgb_red_off,
        "LED Red Off",
        TASK_STACK_SIZE,
        NULL,
        TASK_PRIORITY,
        &TaskHandle_Red_OFF
    );

    xTaskCreate(
        rtos_application_task_sw1,
        "Button Monitor",
        TASK_STACK_SIZE,
        NULL,
        TASK_PRIORITY,
        NULL
    );
}

/******************************************************************************
 * System Control Task
 ******************************************************************************/
static void task_system_control(void *param)
{
    (void)param; // Unused parameter
    while (1)
    {
        vTaskSuspend(NULL); // Suspend the task
    }
}

static void rtos_application_task_rgb_red_on(void *arg) {
    while (1) {
        /*wait for a notif from the button monitor*/
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        printf("Turning on the RED LED\n");

        /*turn on the red led*/
        cyhal_gpio_write(BSP_PIN_RGB_RED, true);
    }
}

static void rtos_application_task_rgb_red_off(void *arg) {
    while (1) {
        /*wait for a notif from the button monitor*/
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        printf("Turning off the RED LED\n");

        /*turn on the red led*/
        cyhal_gpio_write(BSP_PIN_RGB_RED, false);
    }
}

static void rtos_application_task_sw1(void *arg) {
    while (1) {
        while (!buttons_sw1_pressed()) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        /*Send a task notification*/
        xTaskNotifyGive(TaskHandle_Red_ON);

        /*Wait for 25ms for the button to stop bouncing*/
        vTaskDelay(pdMS_TO_TICKS(25));

        /*wait for the button to be not pressed*/
        while (buttons_sw1_pressed()) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        /*send a task notif*/
        xTaskNotifyGive(TaskHandle_Red_OFF);
    }
}

#endif