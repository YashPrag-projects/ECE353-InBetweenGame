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


extern EventGroupHandle_t RTOS_EventGroup;

void rtos_events_init(void);


#endif
#endif