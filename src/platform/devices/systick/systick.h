/**
 * @file systick.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef __SYSTICK_H_
#define __SYSTICK_H_

#include <stdint.h>
#include <stdbool.h>


/**
 * @brief Initialize the SysTick timer.
 * 
 * @param ticks The number of ticks to count down from.
 * @param enable_interrupts Whether to enable the SysTick interrupt.
 */
void hw_init_systick(uint32_t ticks, bool enable_interrupts);

/**
 * @brief Wait for the SysTick timer to expire.
 * 
 */
void systick_wait_for_expire(void);

#endif /* __SYSTICK_H_ */