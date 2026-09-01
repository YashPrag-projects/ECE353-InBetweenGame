/**
 * @file rtos_common.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2026-06-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef RTOS_COMMON_H_
#define RTOS_COMMON_H_

#include "lesson_config.h"

#if defined(ENABLE_FREERTOS_ECE353)
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>
#include <stdio.h>
#include "platform.h"
#include "devices.h"
#include "payload.h"
#include "freertos_support.h"
#include "rtos_events.h"

#endif

#endif /* RTOS_COMMON_H_ */