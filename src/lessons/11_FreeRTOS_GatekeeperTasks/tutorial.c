#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 11) && (LESSON_TYPE == TUTORIAL)
#include "rtos_common.h"
#include "rtos_tasks.h"

/* Macro definitions for task parameters */
#define TASK_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY        (tskIDLE_PRIORITY + 1)

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Tutorial 11 -- FreeRTOS GatekeeperTasks";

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
    /* Console UART, SPI, and I2C Interfaces have already been initialized as part of the UW BSP initialization */
    hw_init_buttons();
    hw_init_buzzer();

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
    rtos_events_init();
}


/******************************************************************************
 * The registration of Gatekeeper tasks is done in this function.   
 ******************************************************************************/
static void rtos_register_gatekeeper_tasks(void)
{
    register_task_console();
    register_task_buttons();
    register_task_buzzer();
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

/******************************************************************************
 * System Control Task
 ******************************************************************************/
static void task_system_control(void *param)
{
    (void)param; // Unused parameter

    sensor_payload_t request;
    uint32_t frequency = 1000;
    EventBits_t uxBits;

    while (1)
    {
        uxBits = xEventGroupWaitBits(
            RTOS_EventGroup,
            RTOS_EVENT_SW1_PRESSED | RTOS_EVENT_SW2_PRESSED,
            pdTRUE,
            pdFALSE,
            portMAX_DELAY
        );

        if ((uxBits & RTOS_EVENT_SW1_PRESSED) == RTOS_EVENT_SW1_PRESSED) {
            frequency += 1000;
            frequency = (frequency > 5000) ? 5000 : frequency;
        }

        if ((uxBits & RTOS_EVENT_SW2_PRESSED) == RTOS_EVENT_SW2_PRESSED) {
            if (frequency >= 1000) {
                frequency -= 1000;
            }
        }

        request.type = PAYLOAD_TYPE_BUZZER;
        request.buzzer.cmd = BUZZER_CMD_SET_FREQUENCY;
        request.buzzer.frequency = frequency;
        request.response_queue = NULL;

        xQueueSend(xQueue_Buzzer, &request, portMAX_DELAY);
    }
}
#endif