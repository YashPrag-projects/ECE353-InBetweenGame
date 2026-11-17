/**
 * @file task_eeprom.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */

 #include "task_eeprom.h"
 #include "task_console.h"

 #if defined(ENABLE_FREERTOS_ECE353)

 /******************************************************************************/
/* Function Declarations                                                      */
/******************************************************************************/

/******************************************************************************/
/* Global Variables                                                           */
/******************************************************************************/
QueueHandle_t xQueue_EEPROM = NULL;
/******************************************************************************/
/* Static Function Definitions                                                */
/******************************************************************************/

/******************************************************************************/
/* Public Function Definitions                                                */
/******************************************************************************/
/**
 * @brief
 * Task used to monitor the reception of command packets sent the EEPROM
 * @param param
 * Unused
 */
void task_eeprom(void *param)
{
	sensor_payload_t request;
    sensor_payload_t response;
	bool enabled = true;

	//check mutex here
	if (param == NULL) {
		task_console_printf("ERROR: SPI Mutex is NULL\n\r");
		vTaskSuspend(NULL);
	}

	xSemaphoreTake(param, portMAX_DELAY);
	hw_init_eeprom();
	xSemaphoreGive(param);
	
    task_console_printf("Starting EEPROM Task \r\n");
    while(1)
    {
        if (xQueueReceive(xQueue_EEPROM, &request, portMAX_DELAY) == pdTRUE) {
            switch (request.eeprom.cmd) {
                case EEPROM_CMD_READ_BYTE:
					if (!enabled) {
                        task_console_printf("ERROR: EEPROM currently disabled\n");
                        break;
                    }

					if (request.response_queue == NULL) {
                    	task_console_printf("IO Expander: response queue is NULL!\r\n");
                    	break;
                    }

                    response.type = PAYLOAD_TYPE_EEPROM;
                    response.eeprom.cmd = EEPROM_CMD_READ_BYTE;
                    response.eeprom.address = request.eeprom.address;
                    response.response_queue = NULL;

					eeprom_read_u8(request.eeprom.address, &response.eeprom.value);
 
                    xQueueSend(request.response_queue, &response, portMAX_DELAY);
                    break;
                case EEPROM_CMD_WRITE_BYTE:
					if (!enabled) {
                        task_console_printf("ERROR: EEPROM currently disabled\n");
                        break;
                    }
                    if (request.response_queue == NULL) {
                    	task_console_printf("IO Expander: response queue is NULL!\r\n");
                    	break;
                    }

                    response.type = PAYLOAD_TYPE_EEPROM;
                    response.eeprom.cmd = EEPROM_CMD_READ_BYTE;
                    response.response_queue = NULL;

					eeprom_write_u8(request.eeprom.address, request.eeprom.value);

                    xQueueSend(request.response_queue, &response, portMAX_DELAY);
                    break;
				case EEPROM_CMD_DISABLE:
					enabled = false;
                    break;
				case EEPROM_CMD_ENABLE:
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
bool register_task_eeprom(SemaphoreHandle_t SPI_Mutex)
{
	xQueue_EEPROM = xQueueCreate(1, sizeof(sensor_payload_t));
    if (xQueue_EEPROM == NULL) {
        return false;
    }

    BaseType_t ret = xTaskCreate(
        task_eeprom,
        "IO Expander",
        TASK_EEPROM_STACK_SIZE,
        SPI_Mutex,
        TASK_EEPROM_PRIORITY,
        NULL
    );

    if (ret != pdPASS) {
        return false;
    }

    return true;
}	
#endif