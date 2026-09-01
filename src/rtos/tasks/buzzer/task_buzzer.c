 /**
 * @file task_buzzer.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-21
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #include "task_buzzer.h"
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

 void task_buzzer(void *arg)
 {
    while(1)
    {
    }
}


/**
 * @brief Initializes the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_buzzer(void)
{

    return true;
}

 #endif // ENABLE_FREERTOS_ECE353