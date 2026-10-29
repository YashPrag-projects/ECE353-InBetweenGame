#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 12) && (LESSON_TYPE == EXERCISE)
#include "rtos_common.h"
#include "rtos_tasks.h"

/* Macro definitions for task parameters */
#define TASK_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY        (tskIDLE_PRIORITY + 1)

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 12 -- FreeRTOS ADC";

QueueHandle_t xQueue_SystemControl_Response = NULL;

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
void application_start(void)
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
    hw_init_joystick();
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
    register_task_joystick();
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
    joystick_direction_t direction;
    joystick_direction_t last_direction = JOYSTICK_DIR_CENTER;

    sensor_payload_t request;
    sensor_payload_t send;

    uint16_t xPos;
    uint16_t yPos;

    request.type = PAYLOAD_TYPE_JOYSTICK;
    request.joystick.cmd = JOYSTICK_CMD_READ_POSITION;


    (void)param; // Unused parameter
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
        
        xQueue_SystemControl_Response = send.response_queue;

        xQueueSend(xQueue_Joystick, &request, portMAX_DELAY);
        xQueueReceive(xQueue_SystemControl_Response, &send, portMAX_DELAY);

        direction = send.joystick.direction;

        joystick_get_direction(&direction);
        xPos = send.joystick.x;
        yPos = send.joystick.x;

        if (direction != last_direction) {
            int xVoltage = 3.3 * (xPos/0xFFFF);
            int yVoltage = 3.3 * (yPos/0xFFFF);

            task_console_printf("X-Axis Voltage: %d\n\r", xVoltage);
            task_console_printf("Y-Axis Voltage: %d\n\r", yVoltage);

            switch(direction) {
                case JOYSTICK_DIR_UP:
                    task_console_printf("Joystick Direction: UP\n\r");
                    break;
                case JOYSTICK_DIR_DOWN:
                    task_console_printf("Joystick Direction: DOWN\n\r");
                    break;
                case JOYSTICK_DIR_LEFT:
                     task_console_printf("Joystick Direction: LEFT\n\r");
                     break;
                case JOYSTICK_DIR_RIGHT:
                    task_console_printf("Joystick Direction: RIGHT\n\r");
                    break;
                 case JOYSTICK_DIR_CENTER:
                    task_console_printf("Joystick Direction: CENTER\n\r");
                    break;
                default:
                    task_console_printf("Joystick Direction: UNKNOWN\n\r");
                    break;
            }
        }
        last_direction = direction;
    }
}   


#endif