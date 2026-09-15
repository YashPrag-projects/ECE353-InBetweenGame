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
#define TICK_COUNT_MS_001    100000 // Number of ticks for 1ms
/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 03 -- Timers";

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
void hw_init_systick(uint32_t ticks, bool enable_interrupts);
void systick_wait_for_expire(void);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void  application_start(void)
{
    uint32_t longest_button_press_time = 0;
    uint32_t current_button_press_time = 0;
    uint32_t loops = 0;

    platform_print_banner(LESSON_NAME);

    hw_init();

    while(1) {
        while (buttons_sw1_pressed() == false) {
            /* do nothing, just wait */
        }

        loops = 0;
        while(buttons_sw1_pressed() == true) {            

            /* Wait for hte SysTick timer to expire */
            while (buttons_sw1_pressed() == true) {
                systick_wait_for_expire();
                loops += 1;
            }

            current_button_press_time = loops * 10;

            if (current_button_press_time > longest_button_press_time) {
                longest_button_press_time = current_button_press_time;
            }

            printf("Current Button Press Length: %lu ms\r\n", (unsigned long)current_button_press_time);
            printf("Longest Button Press Length: %lu ms\r\n", (unsigned long)longest_button_press_time);
        }
    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/
 void hw_init(void)
 {
    /* Enable the SysTick timer so that it counts 10mS */
    hw_init_systick(TICK_COUNT_MS_001 * 10, false);

    /* Initialize the buttons */
    hw_init_buttons();
 }
#endif