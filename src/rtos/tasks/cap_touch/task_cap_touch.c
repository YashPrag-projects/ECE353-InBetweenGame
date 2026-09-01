/**
 * @file task_cap_touch.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-09-18
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "task_cap_touch.h"
#include "task_console.h"

#if defined(ENABLE_FREERTOS_ECE353)

/******************************************************************************/
/* Function Declarations                                                      */
/******************************************************************************/

/******************************************************************************/
/* Global Variables                                                           */
/******************************************************************************/

/******************************************************************************/
/* Static Function Definitions                                                */
/******************************************************************************/

/******************************************************************************/
/* Public Function Definitions                                                */
/******************************************************************************/
/**
 * @brief
 * Task used to monitor the reception of command packets sent to the cap touch sensor
 * @param param
 * Unused
 */
void task_cap_touch(void *param)
{
	while(1)
	{
	}
}

/**
 * @brief  Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @param I2C_Mutex 
 * @return true 
 * @return false 
 */
bool register_task_cap_touch(SemaphoreHandle_t I2C_Mutex)
{
	return true;
}	
#endif