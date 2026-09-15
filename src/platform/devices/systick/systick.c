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
    /* Disable the SysTick timer */
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;

    /* Set the reload value */
    SysTick->LOAD = ticks - 1;

    /* Clear the current value */
    SysTick->VAL = 0;

    /* Set the clock source and enable the timer */
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    /* Enable the SysTick interrupt if requested */
    if(enable_interrupts) {
        SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk;
    } else {
        SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;
    }
}

/**
 * @brief Wait for the SysTick timer to expire.
 * 
 */
void systick_wait_for_expire(void)
{
    while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0) {
        /* Nothing */
    }
}