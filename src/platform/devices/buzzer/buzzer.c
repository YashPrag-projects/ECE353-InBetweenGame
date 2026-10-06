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
static cyhal_pwm_t Buzzer_PWM;
static uint16_t Buzzer_Frequency = 2500; // Default freq of 2.5 kHz

/*****************************************************************************/
/* Function Definitions                                                      */
/*****************************************************************************/
bool hw_init_buzzer(void)
{
    cy_rslt_t result;

    /* Init the PWM for the buzzer pin */
    result = cyhal_pwm_init(&Buzzer_PWM, BSP_PIN_BUZZER, NULL);
    if (result != CY_RSLT_SUCCESS) {
        return false;
    }

    result = cyhal_pwm_set_duty_cycle(&Buzzer_PWM, BUZZER_DUTY_CYCLE, Buzzer_Frequency);
    if (result != CY_RSLT_SUCCESS) {
        return false;
    }

    return true;
}   

/**
 * @brief Turns the buzzer on by starting the PWM signal
 * 
 */
bool buzzer_on(void)
{
    cy_rslt_t result = cyhal_pwm_start(&Buzzer_PWM);
    return (result == CY_RSLT_SUCCESS);
}

/**
 * @brief Turns the buzzer off by stopping the PWM signal
 * 
 */
bool buzzer_off(void)
{
    cy_rslt_t result = cyhal_pwm_stop(&Buzzer_PWM);
    return (result == CY_RSLT_SUCCESS);
}

/**
 * @brief Sets the frequency of the buzzer by updating the PWM frequency
 * 
 * @param frequency The frequency to set
 */
bool buzzer_set_frequency(uint32_t frequency)
{
    Buzzer_Frequency = frequency;

    // Set the duty cycle with hte new freq
    cy_rslt_t result = cyhal_pwm_set_duty_cycle(&Buzzer_PWM, BUZZER_DUTY_CYCLE, Buzzer_Frequency);
    if (result != CY_RSLT_SUCCESS) {
        return false;
    }

    return true;
}   
