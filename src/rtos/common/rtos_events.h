/**
 * @file rtos_events.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2026-06-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef RTOS_EVENTS_H_
#define RTOS_EVENTS_H_
#include "lesson_config.h"

#if defined(ENABLE_FREERTOS_ECE353)
#include "freertos_support.h"

#define RTOS_EVENT_SW1_PRESSED              (1 << 0) //Event bit for SW1 pressed
#define RTOS_EVENT_SW2_PRESSED              (1 << 1) //Event bit for SW2 pressed
#define RTOS_EVENT_SW3_PRESSED              (1 << 2) //Event bit for SW3 pressed

#define RTOS_EVENT_CIRCULAR_FULL            (1 << 3)

#define RTOS_EVENT_AMBIENT_LIGHT_STATUS     (1 << 4)

extern EventGroupHandle_t RTOS_EventGroup;

void rtos_events_init(void);


#endif
#endif