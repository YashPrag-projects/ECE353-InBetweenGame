/**
 * @file task_cap_touch.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef __TASK_CAP_TOUCH_H__
#define __TASK_CAP_TOUCH_H__

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#define TASK_CAP_TOUCH_STACK_SIZE     (2*configMINIMAL_STACK_SIZE)
#define TASK_CAP_TOUCH_PRIORITY       (tskIDLE_PRIORITY + 1)

extern QueueHandle_t xQueue_Cap_Touch;

/**
 * @brief Initializes the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_cap_touch(SemaphoreHandle_t I2C_Mutex);


#endif


#endif