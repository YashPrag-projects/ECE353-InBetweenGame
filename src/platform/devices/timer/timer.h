/**
 * @file timer.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef TIMER_H_
#define TIMER_H_

#include <stdint.h>
#include <stdbool.h>

/** 
 * @brief Initialize the timer
 * @param timer_handler Pointer to the timer handler
 * @param timer_period_uS Timer period in microseconds
 * @param timer_handle Pointer to the returned timer handle
 * @param timer_config Pointer to the returned timer configuration
 * @return true if initialization is successful, false otherwise
 */
bool hw_init_timer(
    void *timer_handle,
    void *timer_config,
    void *handler,
    uint8_t timer_interrupt_priority,
    uint32_t timer_period_ticks
);

/**
 * @brief  Starts the timer with the specified timer handle. 
 * The timer will generate an interrupt when it expires, and the interrupt handler 
 * will be called to handle the timer event.
 * 
 * @param timer_handle 
 * @return true 
 * @return false 
 */
bool timer_start(void *timer_handle);

/**
 * @brief  Stops the timer with the specified timer handle.
 * 
 * @param timer_handle 
 * @return true 
 * @return false 
 */
bool timer_stop(void *timer_handle);

#endif /* TIMER_H_ */