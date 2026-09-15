/**
 * @file tutorial.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Tutorial for Lesson 3 - Timers 
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 3) && (LESSON_TYPE == TUTORIAL)
#include "bsp.h"
#include "platform.h"

/******************************************************************************
 * Macro definitions for task parameters                                                           
 ******************************************************************************/
#define TICK_COUNT_MS_001    100000 // Number of ticks for 1ms
/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Tutorial 03 -- Timers";

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void hw_init_buzzer_tutorial(void);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void  application_start(void)
{
    platform_print_banner(LESSON_NAME);

    hw_init();

    while(1)
    {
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
    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/
 void hw_init(void)
 {
    /* Enable the SysTick timer so that it counts 10mS */

    /* Initialize the buzzer */
    hw_init_buzzer_tutorial();

    /* Initialize the buttons */
    hw_init_buttons();
 }

static void hw_init_buzzer_tutorial(void)
{
    /* Initialize the GPIO pin for the buzzer */
    cyhal_gpio_init(BSP_PIN_BUZZER, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, false);
}

#endif