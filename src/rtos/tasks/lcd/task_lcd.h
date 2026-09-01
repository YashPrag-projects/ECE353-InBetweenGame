/**
 * @file task_lcd.h
 * @author Joe Krachey (joe.krachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-08
 * 
 * 
 */
#ifndef TASK_LCD_H
#define TASK_LCD_H

#include "rtos_common.h"
#if defined(ENABLE_FREERTOS_ECE353)

#define TASK_LCD_STACK_SIZE     (5*configMINIMAL_STACK_SIZE)
#define TASK_LCD_PRIORITY       (tskIDLE_PRIORITY + 1)

extern QueueHandle_t xQueue_LCD;

/**
 * @brief  
 * Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * Hardware initialization of the LCD should be done before calling this function.
 * 
 * This function should be called before starting the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_lcd(void);

#endif // ENABLE_FREERTOS_ECE353
#endif /* TASK_LCD_H */