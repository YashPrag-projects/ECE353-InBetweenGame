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

 /* 50ms of stability required, sampled every 10ms -> 5 consecutive matching samples */
 #define DEBOUNCE_STABLE_SAMPLES 5

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 04 -- Interrupts";
static cyhal_timer_t timer_object_handle;
static cyhal_timer_cfg_t timer_configuration_handle;
static volatile bool application_alert = false;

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

    while(1)
    { 
        if (application_alert == true) {
            count++;
            printf("%d\n", count);
            application_alert = false;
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

    /* Initialize Buttons (SW1-SW3 GPIO pins) */
    hw_init_buttons();

    /* Initialize the RED LED */
    cyhal_gpio_init(BSP_PIN_RGB_RED, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, 0);

    /* Start the timer*/
    if (!timer_start(&timer_object_handle)) {
        printf("Failed to start timer\n\r");
        return;
    }
 }

 /**
  * @brief
  *  Fires every 10ms. Samples SW1's raw state, requires it to stay stable
  *  for DEBOUNCE_STABLE_SAMPLES consecutive samples (50ms) before treating
  *  it as the new debounced state, then flags a falling edge (released ->
  *  pressed) on the debounced state's transition to true.
  */
 void handler_timer(void *handler_arg, cyhal_timer_event_t event)
{
    static bool last_state = false;
    static int stable_count = 0;
    static bool pressed_before = false;

    /* handler_arg is not used in this exercise */
    (void)handler_arg;

    if (event == CYHAL_TIMER_IRQ_TERMINAL_COUNT) {

        bool button_now = buttons_sw1_pressed();

        if (button_now == last_state) {
            stable_count = stable_count + 1;
        } else {
            stable_count = 0;
        }

        last_state = button_now;

        if (stable_count == DEBOUNCE_STABLE_SAMPLES) {
            if (button_now == true && pressed_before == false) {
                application_alert = true;
                BSP_PORT_RGB_RED->OUT_INV = BSP_MASK_RGB_RED;
                //printf("ISR: press detected\n\r");  /* temp debug line */
            }
            pressed_before = button_now;
        }
    }
}

#endif