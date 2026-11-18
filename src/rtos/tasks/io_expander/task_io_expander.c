/**
 * @file task_io_expander.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-09-18
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "task_io_expander.h"
#include "task_console.h"

#if defined(ENABLE_FREERTOS_ECE353)
/******************************************************************************/
/* Function Declarations                                                      */
/******************************************************************************/

/******************************************************************************/
/* Global Variables                                                           */
/******************************************************************************/
QueueHandle_t xQueue_IO_Expander = NULL;
uint8_t ioxp_ValueTracker = 0x00;
/******************************************************************************/
/* Static Function Definitions                                                */
/******************************************************************************/

/******************************************************************************/
/* Public Function Definitions                                                */
/******************************************************************************/
/**
 * @brief
 * Task used to monitor the reception of command packets sent the temp sensor
 * @param param
 * Unused
 */
void task_io_expander(void *param)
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
	hw_init_io_expander();
	xSemaphoreGive(param);
	
    while(1)
    {
        if (xQueueReceive(xQueue_IO_Expander, &request, portMAX_DELAY) == pdTRUE) {
            switch (request.io_expander.cmd) {
                case IO_EXPANDER_CMD_READ:
                    if (!enabled) {
                        task_console_printf("ERROR: IO Expander currently disabled\n");
                        break;
                    }
					if (request.response_queue == NULL) {
                    	task_console_printf("IO Expander: response queue is NULL!\r\n");
                    	break;
                    }

					io_expander_read(&request.io_expander.value);

					response.type = PAYLOAD_TYPE_IOEXPANDER;
                    response.io_expander.cmd = IO_EXPANDER_CMD_READ;
                    response.response_queue = NULL;
 
                    io_expander_read(&request.io_expander.value);
 
                    xQueueSend(request.response_queue, &response, portMAX_DELAY);
                    break;
                case IO_EXPANDER_CMD_WRITE:
                    if (!enabled) {
                        task_console_printf("ERROR: IO Expander currently disabled\n");
                        break;
                    }
					io_expander_write(request.io_expander.value);
                    break;
                case IO_EXPANDER_CMD_LED_ON:
                    if (!enabled) {
                        task_console_printf("ERROR: IO Expander currently disabled\n");
                        break;
                    }

                    if (request.response_queue == NULL) {
                    	task_console_printf("IO Expander: response queue is NULL!\r\n");
                    	break;
                    }

                    response.type = PAYLOAD_TYPE_IOEXPANDER;
                    response.io_expander.cmd = IO_EXPANDER_CMD_LED_ON;
                    response.response_queue = NULL;

                    ioxp_ValueTracker |= (1 << request.io_expander.value);

                    xSemaphoreTake(param, portMAX_DELAY);
                    io_expander_write(ioxp_ValueTracker);
                    xSemaphoreGive(param);

                    xQueueSend(request.response_queue, &response, portMAX_DELAY);
                    break;
                case IO_EXPANDER_CMD_LED_OFF:
                    if (!enabled) {
                        task_console_printf("ERROR: IO Expander currently disabled\n");
                        break;
                    }

                    if (request.response_queue == NULL) {
                    	task_console_printf("IO Expander: response queue is NULL!\r\n");
                    	break;
                    }

                    response.type = PAYLOAD_TYPE_IOEXPANDER;
                    response.io_expander.cmd = IO_EXPANDER_CMD_LED_OFF;
                    response.response_queue = NULL;

                    ioxp_ValueTracker &= ~(1 << request.io_expander.value);

                    xSemaphoreTake(param, portMAX_DELAY);
                    io_expander_write(ioxp_ValueTracker);
                    xSemaphoreGive(param);

                    xQueueSend(request.response_queue, &response, portMAX_DELAY);

                    break;
                case IO_EXPANDER_CMD_LED_ALL_ON:
                    if (!enabled) {
                        task_console_printf("ERROR: IO Expander currently disabled\n");
                        break;
                    }

                    if (request.response_queue == NULL) {
                    	task_console_printf("IO Expander: response queue is NULL!\r\n");
                    	break;
                    }

                    response.type = PAYLOAD_TYPE_IOEXPANDER;
                    response.io_expander.cmd = IO_EXPANDER_CMD_LED_ALL_ON;
                    response.response_queue = NULL;

                    ioxp_ValueTracker = 0x7F;

                    xSemaphoreTake(param, portMAX_DELAY);
                    io_expander_write(ioxp_ValueTracker);
                    xSemaphoreGive(param);

                    xQueueSend(request.response_queue, &response, portMAX_DELAY);

                    break;
                case IO_EXPANDER_CMD_LED_ALL_OFF:
                    if (!enabled) {
                        task_console_printf("ERROR: IO Expander currently disabled\n");
                        break;
                    }

                    if (request.response_queue == NULL) {
                    	task_console_printf("IO Expander: response queue is NULL!\r\n");
                    	break;
                    }

                    response.type = PAYLOAD_TYPE_IOEXPANDER;
                    response.io_expander.cmd = IO_EXPANDER_CMD_LED_ALL_OFF;
                    response.response_queue = NULL;

                    ioxp_ValueTracker = 0x00;

                    xSemaphoreTake(param, portMAX_DELAY);
                    io_expander_write(ioxp_ValueTracker);
                    xSemaphoreGive(param);

                    xQueueSend(request.response_queue, &response, portMAX_DELAY);

                    break;
                case IO_EXPANDER_CMD_BUTTON_STATUS:
                    if (!enabled) {
                        task_console_printf("ERROR: IO Expander currently disabled\n");
                        break;
                    }

                    if (request.response_queue == NULL) {
                    	task_console_printf("IO Expander: response queue is NULL!\r\n");
                    	break;
                    }

                    uint8_t port;

                    xSemaphoreTake(param, portMAX_DELAY);
                    io_expander_read(&port);
                    xSemaphoreGive(param);

                    response.type = PAYLOAD_TYPE_IOEXPANDER;
                    response.io_expander.cmd = IO_EXPANDER_CMD_BUTTON_STATUS;
                    response.io_expander.value = (port & IOXP_MASK_BUTTON) ? 0 : 1;   // active low
                    response.response_queue = NULL;

                    xQueueSend(request.response_queue, &response, portMAX_DELAY);

                    break;
                case IO_EXPANDER_CMD_DISABLE:
                    enabled = false;
                    break;
                case IO_EXPANDER_CMD_ENABLE:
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
bool register_task_io_expander(SemaphoreHandle_t I2C_Mutex)
{
	xQueue_IO_Expander = xQueueCreate(1, sizeof(sensor_payload_t));
    if (xQueue_IO_Expander == NULL) {
        return false;
    }

    BaseType_t ret = xTaskCreate(
        task_io_expander,
        "IO Expander",
        TASK_IO_EXPANDER_STACK_SIZE,
        I2C_Mutex,
        TASK_IO_EXPANDER_PRIORITY,
        NULL
    );

    if (ret != pdPASS) {
        return false;
    }

    return true;
}	
#endif