 /**
 * @file task_buzzer.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-21
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #include "task_buzzer.h"
 #include "task_console.h"

 #if defined(ENABLE_FREERTOS_ECE353)

 /******************************************************************************/
/* Function Declarations                                                      */
/******************************************************************************/

/******************************************************************************/
/* Global Variables                                                           */
/******************************************************************************/
QueueHandle_t xQueue_Buzzer = NULL;
/******************************************************************************/
/* Static Function Definitions                                                */
/******************************************************************************/

/******************************************************************************/
/* Public Function Definitions                                                */
/******************************************************************************/

 void task_buzzer(void *arg)
 {
    sensor_payload_t payload;
    uint32_t frequency = 0; //start wiht 0 Hz

    task_console_printf("Starting Buzzer Task \r\n");
    while(1)
    {
        if (xQueueReceive(xQueue_Buzzer, &payload, portMAX_DELAY) == pdTRUE) {
            switch (payload.buzzer.cmd) {
                case BUZZER_CMD_SET_FREQUENCY:
                    frequency = payload.buzzer.frequency;
                    if (frequency == 0) {
                        buzzer_off();
                    } else {
                        buzzer_off();
                        buzzer_set_frequency(frequency);
                        buzzer_on();
                    }
                    break;
                default:
                    break;
            }
        }
    }
}


/**
 * @brief Initializes the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_buzzer(void)
{
    xQueue_Buzzer = xQueueCreate(1, sizeof(sensor_payload_t));
    if (xQueue_Buzzer == NULL) {
        return false;
    }

    BaseType_t ret = xTaskCreate(
        task_buzzer,
        "Buzzer",
        TASK_BUZZER_STACK_SIZE,
        NULL,
        TASK_BUZZER_PRIORITY,
        NULL
    );

    if (ret != pdPASS) {
        return false;
    }

    return true;
}

 #endif // ENABLE_FREERTOS_ECE353