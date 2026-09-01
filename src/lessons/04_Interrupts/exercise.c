/**
 * @file exercise.c 
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief GPIO Interrupt Exercise 
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 4) && (LESSON_TYPE == EXERCISE)
#include "bsp.h"
#include "platform.h"

/******************************************************************************
 * Macro definitions for task parameters                                                           
 ******************************************************************************/
 #define TICK_COUNT_MS_010 (1000000) // Number of ticks for 10ms

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 04 -- Interrupts";




/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);

static void handler_timer(void *handler_arg, cyhal_timer_event_t event);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void  application_start(void)
{
    platform_print_banner(LESSON_NAME);

    hw_init();

    while(1)
    {




    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/

 void hw_init(void)
 {
    /* The UART used to print messages was initialize as part of the BSP initialization */

    /* Configure the timer so that it generates an interrupt every 10ms (100Hz) */

    /* Initialize Buttons */

    /* Initialize the RED LED */

    /* Start the timer*/

 }

 void handler_timer(void *handler_arg, cyhal_timer_event_t event)
{




    
}

#endif