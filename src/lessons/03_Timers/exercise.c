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

    platform_print_banner(LESSON_NAME);

    hw_init();

    hw_init_buttons();

    while(1) {
        while (buttons_sw1_pressed() == false) {
            /* do nothing, just wait */
        }

        while(buttons_sw1_pressed() == true) {
            /* set the buzzer on */
            BSP_PORT_BUZZER->OUT_SET = BSP_MASK_BUZZER;

            hw_init_systick(TICK_COUNT_MS_001, false);

            /* Wait for hte SysTick timer to expire */
            systick_wait_for_expire();

            /* Set the buzzer off */
            BSP_PORT_BUZZER->OUT_CLR = BSP_MASK_BUZZER;

            /* Wait for the SysTick timer to expire */
            systick_wait_for_expire();
        }

        current_button_press_time = 100 * SysTick->VAL;
        if (current_button_press_time > longest_button_press_time) {
            longest_button_press_time = current_button_press_time;
        }

        printf("Current Button Press Length: " + current_button_press_time);
        printf("Longest Button Press Length: " + longest_button_press_time);
    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/
 void hw_init(void)
 {
    /* Enable the SysTick timer so that it counts 10mS */
    hw_init_systick(TICK_COUNT_MS_001 * 10, false);

    /* Initialize the buzzer */
    hw_init_buzzer();

    /* Initialize the buttons */
    hw_init_buttons();
 }
#endif