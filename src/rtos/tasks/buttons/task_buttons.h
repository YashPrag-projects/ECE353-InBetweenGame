/**
 * @file task_buttons.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-21
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef TASK_BUTTONS_H_
#define TASK_BUTTONS_H_

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#define TASK_BUTTONS_STACK_SIZE     (1*configMINIMAL_STACK_SIZE)
#define TASK_BUTTONS_PRIORITY       (tskIDLE_PRIORITY + 1)

/**
 * @brief Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_buttons(void);

#endif // ENABLE_FREERTOS_ECE353

#endif // TASK_BUTTONS_H_