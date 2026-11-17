/**
 * @file task_joystick.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #include "task_joystick.h"
 #include "task_console.h"

 #if defined(ENABLE_FREERTOS_ECE353)

 /******************************************************************************/
/* Function Declarations                                                      */
/******************************************************************************/

/******************************************************************************/
/* Global Variables                                                           */
/******************************************************************************/
QueueHandle_t xQueue_Joystick = NULL;
/******************************************************************************/
/* Static Function Definitions                                                */
/******************************************************************************/

/******************************************************************************/
/* Public Function Definitions                                                */
/******************************************************************************/

 void task_joystick(void *arg)
 {
    sensor_payload_t request;
    sensor_payload_t response;

    bool enabled = true;
 
    (void)arg;
    hw_init_joystick();
 
    task_console_printf("Starting Joystick Task \r\n");
    while (1)
    {
        if (xQueueReceive(xQueue_Joystick, &request, portMAX_DELAY) == pdTRUE) {
            switch (request.joystick.cmd) {
                case JOYSTICK_CMD_READ_POSITION:
                    if (!enabled) {
                        task_console_printf("ERROR: Joystick currently disabled\n");
                        break;
                    }
                    if (request.response_queue == NULL)
                    {
                        task_console_printf("Joystick: response queue is NULL!\r\n");
                        break;
                    }
 
                    response.type = enabled ? PAYLOAD_TYPE_JOYSTICK : PAYLOAD_TYPE_NONE;
                    response.joystick.cmd = JOYSTICK_CMD_READ_POSITION;
                    response.response_queue = NULL;

                    joystick_read(&response.joystick.x, &response.joystick.y);
 
                    xQueueSend(request.response_queue, &response, portMAX_DELAY);
                    break;
                case JOYSTICK_CMD_READ_DIRECTION:
                    if (!enabled) {
                        task_console_printf("ERROR: Joystick currently disabled\n");
                        break;
                    }
                    if (request.response_queue == NULL)
                    {
                        task_console_printf("Joystick: response queue is NULL!\r\n");
                        break;
                    }
 
                    response.type = enabled ? PAYLOAD_TYPE_JOYSTICK : PAYLOAD_TYPE_NONE;
                    response.joystick.cmd = JOYSTICK_CMD_READ_DIRECTION;
                    response.response_queue = NULL;
 
                    joystick_get_direction(&response.joystick.direction);
 
                    xQueueSend(request.response_queue, &response, portMAX_DELAY);
                    break;
                case JOYSTICK_CMD_DISABLE:
                    enabled = false;
                    break;
                case JOYSTICK_CMD_ENABLE:
                    enabled = true;
                    break;
                default:
                    task_console_printf("ERROR: Unsupported Command Received\n\r");
                    break;
            }
        }
    }
}


/**
 * @brief Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_joystick(void)
{
    xQueue_Joystick = xQueueCreate(1, sizeof(sensor_payload_t));
    if (xQueue_Joystick == NULL) {
        return false;
    }

    BaseType_t ret = xTaskCreate(
        task_joystick,
        "Joystick",
        TASK_JOYSTICK_STACK_SIZE,
        NULL,
        TASK_JOYSTICK_PRIORITY,
        NULL
    );

    if (ret != pdPASS) {
        return false;
    }

    return true;
}

 #endif // ENABLE_FREERTOS_ECE353