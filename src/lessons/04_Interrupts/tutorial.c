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
static cyhal_timer_t timer_handle = {0};
static cyhal_timer_cfg_t timer_config = {0};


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

 void hw_init(void) {
    /* The UART used to print messages was initialize as part of the BSP initialization */

    /* Initialize the RED LED as an output pin*/
    cyhal_gpio_init(BSP_PIN_RGB_RED, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, 0);

    if (!hw_init_timer(&timer_handle, &timer_config, handler_timer, 2, TICK_COUNT_MS_050)) {
        printf("Failed to initalize timer\n\r");
        return;
    }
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
    static uint8_t count = 0;
    if ((event & CYHAL_TIMER_IRQ_TERMINAL_COUNT) == CYHAL_TIMER_IRQ_TERMINAL_COUNT) {
        count = (count + 1) % 10; // increment count and wrap around after 10

        if (count == 0) {
            /* toggle RED LED*/
            BSP_PORT_RGB_RED-> OUT_INV = BSP_MASK_RGB_RED;
        }
    }
}


#endif