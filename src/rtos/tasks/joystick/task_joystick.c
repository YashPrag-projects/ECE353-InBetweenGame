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
    sensor_payload_t payload;
    joystick_direction_t direction;

    task_console_printf("Starting Joystick Task \r\n");
    while(1)
    {
        if (xQueueReceive(xQueue_Joystick, &payload, portMAX_DELAY) == pdTRUE) {
            switch (payload.joystick.cmd) {
                case JOYSTICK_CMD_READ_POSITION:
                    if (payload.response_queue == NULL) {
                        task_console_printf("Task Response Queue is Empty!");
                    }
                    
                    payload_joystick_t joy = {
                        .cmd = payload.joystick.cmd,
                        .x = payload.joystick.x,
                        .y = payload.joystick.y,
                        .direction = payload.joystick.direction,
                    };
                    
                    joystick_read(&joy.x, &joy.y);

                    joystick_get_direction(&joy.direction);

                    xQueueSend(payload.response_queue, &joy, portMAX_DELAY);
                    break;
                default:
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
        "Buzzer",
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