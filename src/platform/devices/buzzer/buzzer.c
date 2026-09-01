/**
 * @file buzzer.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "buzzer.h"
#include "bsp.h"
#include "platform_hal.h"

/*****************************************************************************/
/* Buzzer Macros                                                             */
/*****************************************************************************/
#define BUZZER_DUTY_CYCLE 50 // 50% duty cycle for a square wave

/*****************************************************************************/
/* Global variables                                                          */
/*****************************************************************************/

/*****************************************************************************/
/* Function Definitions                                                      */
/*****************************************************************************/
bool hw_init_buzzer(void)
{
    return true;
}   

/**
 * @brief Turns the buzzer on by starting the PWM signal
 * 
 */
bool buzzer_on(void)
{
    return true;
}

/**
 * @brief Turns the buzzer off by stopping the PWM signal
 * 
 */
bool buzzer_off(void)
{
    return true;
}

/**
 * @brief Sets the frequency of the buzzer by updating the PWM frequency
 * 
 * @param frequency The frequency to set
 */
bool buzzer_set_frequency(uint32_t frequency)
{
    return true;
}   
