/**
 * @file platform.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef PLATFORM_H_
#define PLATFORM_H_

#include "platform_hal.h"

/*****************************************************************************
 * Interfaces (low-level) drivers
 *****************************************************************************/
#include "interfaces/interfaces.h"

/*****************************************************************************
 * Devices (built on top of low-level drivers)
 *****************************************************************************/
 #include "devices/devices.h"


/*****************************************************************************
 * Platform initialization
 *****************************************************************************/
void platform_init(void);

/*****************************************************************************
 * Print the platform banner to the console 
 *****************************************************************************/
void platform_print_banner(char *lesson_name);


#endif /* PLATFORM_H_ */