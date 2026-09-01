/**
 * @file task_joystick.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef TASK_JOYSTICK_H_
#define TASK_JOYSTICK_H_

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#define TASK_JOYSTICK_STACK_SIZE     (5*configMINIMAL_STACK_SIZE)
#define TASK_JOYSTICK_PRIORITY       (tskIDLE_PRIORITY + 1)

extern QueueHandle_t xQueue_Joystick;

/**
 * @brief Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_joystick(void);

#endif // ENABLE_FREERTOS_ECE353

#endif // TASK_JOYSTICK_H_