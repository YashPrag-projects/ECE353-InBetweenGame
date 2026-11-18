/**
 * @file task_ambient_light.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-09-18
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "task_ambient_light.h"
#include "task_console.h"

#if defined(ENABLE_FREERTOS_ECE353)

/******************************************************************************/
/* Function Declarations                                                      */
/******************************************************************************/

/******************************************************************************/
/* Global Variables                                                           */
/******************************************************************************/
QueueHandle_t xQueue_Ambient_Light = NULL;
/******************************************************************************/
/* Static Function Definitions                                                */
/******************************************************************************/

/******************************************************************************/
/* Public Function Definitions                                                */
/******************************************************************************/
/**
 * @brief
 * Task used to monitor the reception of command packets sent the ambient light sensor
 * @param param
 * Unused
 */
void task_ambient_light(void *param)
{
    sensor_payload_t request;
    sensor_payload_t response;
    bool enabled = true;

    //check mutex here
    if (param == NULL) {
        task_console_printf("ERROR: I2C Mutex is NULL\n\r");
        vTaskSuspend(NULL);
    }

    xSemaphoreTake(param, portMAX_DELAY);
    if (!hw_init_ambient_light()) {
        task_console_printf("ERROR: Ambient light sensor not found\n\r");
    }
    xSemaphoreGive(param);

    task_console_printf("Starting Ambient Light Task \r\n");
    while (1)
    {
        if (xQueueReceive(xQueue_Ambient_Light, &request, portMAX_DELAY) == pdTRUE) {
            switch (request.amb_light.cmd) {
                case AMBIENT_LIGHT_CMD_READ:
                case AMBIENT_LIGHT_CMD_SAMPLE: {
                    if (!enabled) {
                        task_console_printf("ERROR: Ambient light sensor currently disabled\n");
                        break;
                    }

                    if (request.response_queue == NULL) {
                        task_console_printf("Ambient Light: response queue is NULL!\r\n");
                        break;
                    }

                    uint16_t ch1 = 0;

                    xSemaphoreTake(param, portMAX_DELAY);
                    bool ok = ambient_light_read_ch1(&ch1);
                    xSemaphoreGive(param);

                    response.type = ok ? PAYLOAD_TYPE_AMBIENT_LIGHT : PAYLOAD_TYPE_NONE;
                    response.amb_light.cmd = request.amb_light.cmd;
                    response.amb_light.value = ch1;
                    response.response_queue = NULL;

                    xQueueSend(request.response_queue, &response, portMAX_DELAY);
                    break;
                }
                case AMBIENT_LIGHT_CMD_DISABLE:
                    enabled = false;
                    break;
                case AMBIENT_LIGHT_CMD_ENABLE:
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
 * @brief  Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @param I2C_Mutex 
 * @return true 
 * @return false 
 */
bool register_task_ambient_light(SemaphoreHandle_t I2C_Mutex)
{
	xQueue_Ambient_Light = xQueueCreate(1, sizeof(sensor_payload_t));
    if (xQueue_Ambient_Light == NULL) {
        return false;
    }

    BaseType_t ret = xTaskCreate(
        task_ambient_light,
        "IO Expander",
        TASK_AMBIENT_LIGHT_STACK_SIZE,
        I2C_Mutex,
        TASK_AMBIENT_LIGHT_PRIORITY,
        NULL
    );

    if (ret != pdPASS) {
        return false;
    }

    return true;
}	
#endif