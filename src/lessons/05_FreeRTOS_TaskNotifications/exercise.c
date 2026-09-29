#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 5) && (LESSON_TYPE == EXERCISE)
#include "rtos_common.h"
#include "rtos_tasks.h"
#include "bsp.h"

/* Macro definitions for task parameters */
#define TASK_STACK_SIZE      (3*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY        (tskIDLE_PRIORITY + 1)

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 05 -- FreeRTOS TaskNotifications";

static TaskHandle_t TaskHandle_Red_ON = NULL;
static TaskHandle_t TaskHandle_Red_OFF = NULL;

static TaskHandle_t TaskHandle_Blue_ON = NULL;
static TaskHandle_t TaskHandle_Blue_OFF = NULL;

static TaskHandle_t TaskHandle_Green_ON = NULL;
static TaskHandle_t TaskHandle_Green_OFF = NULL;

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_init_event_groups(void);

static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);

// Button and LED stuff
static void rtos_application_task_button_monitoring(void *arg);

static void rtos_application_task_rgb_red_on(void *arg);
static void rtos_application_task_rgb_red_off(void *arg);

static void rtos_application_task_rgb_blue_on(void *arg);
static void rtos_application_task_rgb_blue_off(void *arg);

static void rtos_application_task_rgb_green_on(void *arg);
static void rtos_application_task_rgb_green_off(void *arg);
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
    hw_init_buttons();
    hw_init_rgb_led_gpio();
    
    cyhal_gpio_write(BSP_PIN_RGB_RED, false);
    cyhal_gpio_write(BSP_PIN_RGB_BLUE, false);
    cyhal_gpio_write(BSP_PIN_RGB_GREEN, false);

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
static void create_task_checked(TaskFunction_t fn, const char *name,
                                UBaseType_t prio, TaskHandle_t *handle)
{
    if (xTaskCreate(fn, name, TASK_STACK_SIZE, NULL, prio, handle) != pdPASS)
    {
        printf("FAILED to create task: %s\n", name);
        while (1) { }
    }
}

static void rtos_register_application_tasks(void)
{
    create_task_checked(rtos_application_task_rgb_red_on,    "LED Red On",    TASK_PRIORITY, &TaskHandle_Red_ON);
    create_task_checked(rtos_application_task_rgb_red_off,   "LED Red Off",   TASK_PRIORITY, &TaskHandle_Red_OFF);
    create_task_checked(rtos_application_task_rgb_green_on,  "LED Green On",  TASK_PRIORITY, &TaskHandle_Green_ON);
    create_task_checked(rtos_application_task_rgb_green_off, "LED Green Off", TASK_PRIORITY, &TaskHandle_Green_OFF);
    create_task_checked(rtos_application_task_rgb_blue_on,   "LED Blue On",   TASK_PRIORITY, &TaskHandle_Blue_ON);
    create_task_checked(rtos_application_task_rgb_blue_off,  "LED Blue Off",  TASK_PRIORITY, &TaskHandle_Blue_OFF);
    create_task_checked(rtos_application_task_button_monitoring, "Button Monitor", TASK_PRIORITY, NULL);

    printf("All tasks created\n");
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

static void rtos_application_task_rgb_blue_on(void *arg) {
    while (1) {
        /*wait for a notif from the button monitor*/
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        printf("Turning on the BLUE LED\n");

        /*turn on the red led*/
        cyhal_gpio_write(BSP_PIN_RGB_BLUE, true);
    }
}

static void rtos_application_task_rgb_blue_off(void *arg) {
    while (1) {
        /*wait for a notif from the button monitor*/
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        printf("Turning off the BLUE LED\n");

        /*turn on the red led*/
        cyhal_gpio_write(BSP_PIN_RGB_BLUE, false);
    }
}

static void rtos_application_task_rgb_green_on(void *arg) {
    while (1) {
        /*wait for a notif from the button monitor*/
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        printf("Turning on the GREEN LED\n");

        /*turn on the red led*/
        cyhal_gpio_write(BSP_PIN_RGB_GREEN, true);
    }
}

static void rtos_application_task_rgb_green_off(void *arg) {
    while (1) {
        /*wait for a notif from the button monitor*/
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        printf("Turning off the GREEN LED\n");

        /*turn on the red led*/
        cyhal_gpio_write(BSP_PIN_RGB_GREEN, false);
    }
}

static void rtos_application_task_button_monitoring(void *arg) {    
    bool prev_sw1 = false;
    bool prev_sw2 = false;
    bool prev_sw3 = false;
    bool prev_all = false;

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(10));

        bool sw1 = buttons_sw1_pressed();
        bool sw2 = buttons_sw2_pressed();
        bool sw3 = buttons_sw3_pressed();
        bool allSw = sw1 && sw2 && sw3;

        if (allSw) {
            if (!prev_all) {
                xTaskNotifyGive(TaskHandle_Red_OFF);
                xTaskNotifyGive(TaskHandle_Blue_OFF);
                xTaskNotifyGive(TaskHandle_Green_OFF);
            }
        } else {
            if (sw1 && !prev_sw1) {
                xTaskNotifyGive(TaskHandle_Red_ON);
                cyhal_gpio_write(BSP_PIN_RGB_BLUE, false);
                cyhal_gpio_write(BSP_PIN_RGB_GREEN, false);
            }
            if (sw2 && !prev_sw2) {
                xTaskNotifyGive(TaskHandle_Green_ON);
                cyhal_gpio_write(BSP_PIN_RGB_BLUE, false);
                cyhal_gpio_write(BSP_PIN_RGB_RED, false);
            }
            if (sw3 && !prev_sw3) {
                xTaskNotifyGive(TaskHandle_Blue_ON);
                cyhal_gpio_write(BSP_PIN_RGB_RED, false);
                cyhal_gpio_write(BSP_PIN_RGB_GREEN, false);
            }
        }

        prev_sw1 = sw1;
        prev_sw2 = sw2;
        prev_sw3 = sw3;
        prev_all = allSw;
    }
}

#endif