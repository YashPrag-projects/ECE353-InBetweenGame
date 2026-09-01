/**
 * @file task_imu.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef TASK_IMU_H_
#define TASK_IMU_H_

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#define TASK_IMU_STACK_SIZE     (5*configMINIMAL_STACK_SIZE)
#define TASK_IMU_PRIORITY       (tskIDLE_PRIORITY + 1)

extern QueueHandle_t xQueue_IMU;

/**
 * @brief Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_imu(SemaphoreHandle_t SPI_Mutex);

#endif // ENABLE_FREERTOS_ECE353

#endif // TASK_IMU_H_