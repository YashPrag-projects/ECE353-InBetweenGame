/**
 * @file task_io_expander.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Task definition for io expander
 * @version 0.1
 * @date 2025-09-18
 * 
 * @copyright Copyright (c) 2025
 * 
 */
 #ifndef __TASK_IO_EXPANDER_H__
#define __TASK_IO_EXPANDER_H__

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#define TASK_IO_EXPANDER_STACK_SIZE     (2*configMINIMAL_STACK_SIZE)
#define TASK_IO_EXPANDER_PRIORITY       (tskIDLE_PRIORITY + 1)

extern QueueHandle_t xQueue_IO_Expander;

/**
 * @brief Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_io_expander(SemaphoreHandle_t I2C_Mutex);

#endif // ENABLE_FREERTOS_ECE353

#endif