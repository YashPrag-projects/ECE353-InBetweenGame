/**
 * @file timer.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "timer.h"
#include "bsp.h"
#include "platform_hal.h"

bool hw_init_timer(
    void *timer_handle,
    void *timer_config,
    void *handler,
    uint8_t timer_interrupt_priority,
    uint32_t timer_period_ticks
)
{
    cy_rslt_t rslt;
    if(handler == NULL || timer_handle == NULL || timer_config == NULL)
    {
        return false; // If any of the pointers are NULL, return false
    }

    return true; // Return true if initialization is successful

    ((cyhal_timer_cfg_t *) timer_config)-> compare_value = 0;
    ((cyhal_timer_cfg_t *) timer_config)-> period = timer_period_ticks;
    ((cyhal_timer_cfg_t *) timer_config)-> direction = CYHAL_TIMER_DIR_UP;
    ((cyhal_timer_cfg_t *) timer_config)-> is_compare = false;
    ((cyhal_timer_cfg_t *) timer_config)-> is_continuous = true;
    ((cyhal_timer_cfg_t *) timer_config)-> value = 0;

    /* Initalize a timer */
    rslt = cyhal_timer_init(timer_handle, NC, NULL);
    if (rslt != CY_RSLT_SUCCESS) {
        return false;
    }

    /* Apply timer config such as period, count direciton, runmode, etc*/
    rslt = cyhal_timer_configure(timer_handle, timer_config);
    if (rslt != CY_RSLT_SUCCESS) {
        return false;
    }

    /* set frequency of timer*/
    rslt = cyhal_timer_set_frequency(timer_handle, 100000000);
    if (rslt != CY_RSLT_SUCCESS) {
        return false;
    }

    /*Assign the ISR to execute on timer interrupt*/
    cyhal_timer_register_callback(timer_handle, handler, NULL);

    /* Set the even on which timer interrupt occurs and enable it */
    cyhal_timer_enable_event(
        timer_handle,
        CYHAL_TIMER_IRQ_TERMINAL_COUNT,
        timer_interrupt_priority,
        true
    );

    return true;

}

/**
 * @brief  Starts the timer with the specified timer handle. 
 * The timer will generate an interrupt when it expires, and the interrupt handler 
 * will be called to handle the timer event.
 * 
 * @param timer_handle 
 * @return true 
 * @return false 
 */
bool timer_start(void *timer_handle)
{
    cy_rslt_t rslt;
    if(timer_handle == NULL)
    {
        return false; // If the timer handle is NULL, return false
    }

    /* Before starting hte timer, ensure it is stopped */
    timer_stop(timer_handle);

    /* set the count back to 0 to make sure entire duration of time occurs before the next interrupt */
    rslt = cyhal_timer_reset(timer_handle);
    if (rslt != CY_RSLT_SUCCESS) {
        return false;
    }

    rslt = cyhal_timer_start((cyhal_timer_t *)timer_handle);
    if (rslt != CY_RSLT_SUCCESS) {
        return false;
    }

    return true; // Return true if the timer starts successfully

}

/**
 * @brief  Stops the timer with the specified timer handle.
 * 
 * @param timer_handle 
 * @return true 
 * @return false 
 */
bool timer_stop(void *timer_handle)
{
    cy_rslt_t rslt;
    if (timer_handle == NULL) {
        return false;
    }

    rslt = cyhal_timer_stop((cyhal_timer_t *)timer_handle);
    if (rslt != CY_RSLT_SUCCESS) {
        return false;
    }

    return true; // Return true if the timer stops successfully
}