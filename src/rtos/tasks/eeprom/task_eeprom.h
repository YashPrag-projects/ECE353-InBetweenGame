/**
 * @file task_eeprom.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef __TASK_EEPROM_H__
#define __TASK_EEPROM_H__

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#define TASK_EEPROM_STACK_SIZE     (2*configMINIMAL_STACK_SIZE)
#define TASK_EEPROM_PRIORITY       (tskIDLE_PRIORITY + 1)

extern QueueHandle_t xQueue_EEPROM;

/**
 * @brief Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
 bool register_task_eeprom(SemaphoreHandle_t SPI_Mutex);

#endif

#endif