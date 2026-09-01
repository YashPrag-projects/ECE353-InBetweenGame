/**
 * @file exercise.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Exercise for Lesson 3 - Timers 
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 3) && (LESSON_TYPE == EXERCISE)
#include "bsp.h"
#include "platform.h"

/******************************************************************************
 * Macro definitions for task parameters                                                           
 ******************************************************************************/

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 03 -- Timers";

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void hw_init_systick(uint32_t ticks);
static void systick_wait_for_expire(void);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void  application_start(void)
{
    uint32_t longest_button_press_time = 0;
    uint32_t current_button_press_time = 0;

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
 }
#endif