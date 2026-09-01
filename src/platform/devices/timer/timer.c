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
    if(handler == NULL || timer_handle == NULL || timer_config == NULL)
    {
        return false; // If any of the pointers are NULL, return false
    }

    return true; // Return true if initialization is successful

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
    if(timer_handle == NULL)
    {
        return false; // If the timer handle is NULL, return false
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
    return true; // Return true if the timer stops successfully
}