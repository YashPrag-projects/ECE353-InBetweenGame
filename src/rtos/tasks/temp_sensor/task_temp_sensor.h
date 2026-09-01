/**
 * @file task_temp_sensor.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Task definition for temperature sensor
 * @version 0.1
 * @date 2025-09-18
 * 
 * @copyright Copyright (c) 2025
 * 
 */
 #ifndef __TASK_TEMP_SENSOR_H__
#define __TASK_TEMP_SENSOR_H__

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#define TASK_TEMP_SENSOR_STACK_SIZE     (2*configMINIMAL_STACK_SIZE)
#define TASK_TEMP_SENSOR_PRIORITY       (tskIDLE_PRIORITY + 1)

extern QueueHandle_t xQueue_Temp_Sensor;

/**
 * @brief Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_temperature_sensor(SemaphoreHandle_t I2C_Mutex);

#endif // ENABLE_FREERTOS_ECE353

#endif
