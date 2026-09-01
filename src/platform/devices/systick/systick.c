/**
 * @file systick.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */

 #include "systick.h"
 #include "platform_hal.h"

 /**
 * @brief Initialize the SysTick timer.
 * 
 * @param ticks The number of ticks to count down from.
 * @param enable_interrupts Whether to enable the SysTick interrupt.
 */
void hw_init_systick(uint32_t ticks, bool enable_interrupts)
{

}

/**
 * @brief Wait for the SysTick timer to expire.
 * 
 */
void systick_wait_for_expire(void)
{

}