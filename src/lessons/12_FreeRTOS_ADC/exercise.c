#include "main.h"
#include "lesson_config.h"
 
#if (LESSON_NUMBER == 12) && (LESSON_TYPE == EXERCISE)
#include "rtos_common.h"
#include "rtos_tasks.h"
 
/* Macro definitions for task parameters */
#define TASK_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY        (tskIDLE_PRIORITY + 1)
 
#define ADC_MAX_VALUE        (65535.0f)
#define ADC_VREF             (3.3f)
 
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
static const char *direction_to_string(joystick_direction_t d);
 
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
 
    /* Start the scheduler */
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
    /* Response queue holds a single sensor_payload_t message */
    xQueue_SystemControl_Response = xQueueCreate(1, sizeof(sensor_payload_t));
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
 * Converts a joystick direction into a human-readable string
 ******************************************************************************/
static const char *direction_to_string(joystick_direction_t d)
{
    switch (d)
    {
        case JOYSTICK_DIR_UP:         return "UP";
        case JOYSTICK_DIR_DOWN:       return "DOWN";
        case JOYSTICK_DIR_LEFT:       return "LEFT";
        case JOYSTICK_DIR_RIGHT:      return "RIGHT";
        case JOYSTICK_DIR_UP_LEFT:    return "UP-LEFT";
        case JOYSTICK_DIR_UP_RIGHT:   return "UP-RIGHT";
        case JOYSTICK_DIR_DOWN_LEFT:  return "DOWN-LEFT";
        case JOYSTICK_DIR_DOWN_RIGHT: return "DOWN-RIGHT";
        case JOYSTICK_DIR_CENTER:     return "CENTER";
        default:                      return "UNKNOWN";
    }
}
 
/******************************************************************************
 * System Control Task
 ******************************************************************************/
static void task_system_control(void *param)
{
    sensor_payload_t request;
    sensor_payload_t response;
 
    float x_voltage;
    float y_voltage;
 
    (void)param; // Unused parameter
 
    request.type = PAYLOAD_TYPE_JOYSTICK;
    request.joystick.cmd = JOYSTICK_CMD_READ_POSITION;
    request.response_queue = xQueue_SystemControl_Response;
 
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
 
        if (xQueueSend(xQueue_Joystick, &request, portMAX_DELAY) != pdTRUE)
        {
            task_console_printf("Error: failed to send joystick request\n\r");
            continue;
        }
 
        if (xQueueReceive(xQueue_SystemControl_Response, &response, portMAX_DELAY) != pdTRUE)
        {
            task_console_printf("Error: no valid joystick response received\n\r");
            continue;
        }
 
        x_voltage = ADC_VREF * ((float)response.joystick.x / ADC_MAX_VALUE);
        y_voltage = ADC_VREF * ((float)response.joystick.y / ADC_MAX_VALUE);

        int x_whole = (int)x_voltage;
        int x_frac  = (int)((x_voltage - (float)x_whole) * 100.0f);
        int y_whole = (int)y_voltage;
        int y_frac  = (int)((y_voltage - (float)y_whole) * 100.0f);
 
        task_console_printf("X-Axis Voltage: %d.%02d V\n\r", x_whole, x_frac);
        task_console_printf("Y-Axis Voltage: %d.%02d V\n\r", y_whole, y_frac);
        task_console_printf("Joystick Direction: %s\n\r",
                            direction_to_string(response.joystick.direction));
    }
}
 
#endif
 