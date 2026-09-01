/**
 * @file freertos_support.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2026-06-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef FREERTOS_SUPPORT_H_
#define FREERTOS_SUPPORT_H_

#include "lesson_config.h"
#if defined(ENABLE_FREERTOS_ECE353)
#include <FreeRTOS.h>
#include <event_groups.h>
#include <queue.h>
#include <semphr.h>
#include <task.h>
#include "FreeRTOSConfig.h"
#include "portable.h"

/* FreeRTOS callback functions for static memory allocation */
#if (configSUPPORT_STATIC_ALLOCATION == 1)

void vApplicationGetIdleTaskMemory(StaticTask_t** ppxIdleTaskTCBBuffer,
                                    StackType_t** ppxIdleTaskStackBuffer,
                                    uint32_t* pulIdleTaskStackSize);

#if (configUSE_TIMERS == 1)
void vApplicationGetTimerTaskMemory(StaticTask_t** ppxTimerTaskTCBBuffer,
                                     StackType_t** ppxTimerTaskStackBuffer,
                                     uint32_t* pulTimerTaskStackSize);
#endif

#endif /* configSUPPORT_STATIC_ALLOCATION */

#endif /* ENABLE_FREERTOS_ECE353 */
#endif /* FREERTOS_SUPPORT_H_ */