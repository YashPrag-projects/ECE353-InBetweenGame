/**
 * @file tutorial_04_timer_int.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 4) && (LESSON_TYPE == TUTORIAL)
#include "bsp.h"
#include "platform.h"

/******************************************************************************
 * Macro definitions for task parameters                                                           
 ******************************************************************************/
 #define TICK_COUNT_MS_050  5000000 // Number of ticks for 50ms

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Tutorial 04 -- Interrupts";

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
        /* Do nothing, just wait for the timer interrupt to occur */
    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/

 void hw_init(void)
 {
    /* The UART used to print messages was initialize as part of the BSP initialization */

    /* Initialize the RED LED as an output pin*/
 }

/**
 * @brief This function is the interrupt handler for the timer. 
 * It is called when the timer reaches its terminal count.
 * 
 * @param handler_arg 
 * @param event 
 */
static void handler_timer(void *handler_arg, cyhal_timer_event_t event)
{
}


#endif