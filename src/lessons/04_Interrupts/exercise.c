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
 #define TICK_COUNT_MS_050  5000000 // Number of ticks for 50ms

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 04 -- Interrupts";
void *timer_object_handle;
void *timer_configuration_handle;
static bool application_alert = {false};
//static int count = 0;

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

    int count = 0;
    bool releaseBut = false;

    while(1)
    { 
        if (application_alert == true && buttons_sw1_pressed() == true) {
            cyhal_system_delay_ms(50);
            if (application_alert == true && buttons_sw1_pressed() == true) {
                count++;
                application_alert = false;
                printf("%d\n", count);
            }
        }
        
    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/

 void hw_init(void)
 {
    /* The UART used to print messages was initialize as part of the BSP initialization */

    /* Configure the timer so that it generates an interrupt every 10ms (100Hz) */
    if (!hw_init_timer(&timer_object_handle, &timer_configuration_handle,
                        handler_timer, 2, TICK_COUNT_MS_010)) {
        printf("Failed to initialize timer\n\r");
        return;
    }

    /* Initialize Buttons */
    hw_init_buttons();

    /* Initialize the RED LED */
    cyhal_gpio_init(BSP_PIN_RGB_RED, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, 0);

    /* Start the timer*/
    if (!timer_start(&timer_object_handle)) {
        printf("Failed to start timer\n\r");
        return;
    }
    

 }

 void handler_timer(void *handler_arg, cyhal_timer_event_t event)
{
    if (buttons_sw1_pressed() == true && application_alert == false) {
        
        int count = 0;
        
        if ((event & CYHAL_TIMER_IRQ_TERMINAL_COUNT) == CYHAL_TIMER_IRQ_TERMINAL_COUNT) {
            cyhal_system_delay_ms(50);
            if (buttons_sw1_pressed() == true && application_alert == false) {
                count++;

                if (count % 5 == 0) {
                
                application_alert = true;
                /* toggle RED LED*/
                BSP_PORT_RGB_RED-> OUT_INV = BSP_MASK_RGB_RED;
            }
            }
            
        }
    }
    
}

#endif