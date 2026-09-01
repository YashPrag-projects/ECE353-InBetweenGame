/**
 * @file task_buzzer.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-21
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef TASK_BUZZER_H_
#define TASK_BUZZER_H_

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#define TASK_BUZZER_STACK_SIZE     (5*configMINIMAL_STACK_SIZE)
#define TASK_BUZZER_PRIORITY       (tskIDLE_PRIORITY + 1)

extern QueueHandle_t xQueue_Buzzer;

/**
 * @brief Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_buzzer(void);

#endif // ENABLE_FREERTOS_ECE353

#endif // TASK_BUZZER_H_