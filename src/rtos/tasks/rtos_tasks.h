/**
 * @file rtos_tasks.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-06-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef RTOS_TASKS_H
#define RTOS_TASKS_H

#include "lesson_config.h"

#if defined(ENABLE_FREERTOS_ECE353)
#include "rtos/tasks/ambient_light/task_ambient_light.h"
#include "rtos/tasks/buttons/task_buttons.h"
#include "rtos/tasks/buzzer/task_buzzer.h"
#include "rtos/tasks/cap_touch/task_cap_touch.h"
#include "rtos/tasks/console/task_console.h"
#include "rtos/tasks/eeprom/task_eeprom.h"
#include "rtos/tasks/imu/task_imu.h"
#include "rtos/tasks/io_expander/task_io_expander.h"
#include "rtos/tasks/joystick/task_joystick.h"
#include "rtos/tasks/lcd/task_lcd.h"
#include "rtos/tasks/temp_sensor/task_temp_sensor.h"

#endif

#endif /* RTOS_TASKS_H */