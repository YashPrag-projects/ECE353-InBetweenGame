/**
 * @file rgb_led.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "rgb_led.h"
#include "bsp.h"
#include "cy_result.h"
#include "platform_hal.h"

/*****************************************************************************/
/* RGB LED Macros                                                            */
/*****************************************************************************/
#define RGB_PWM_FREQUENCY 1000 // 1 kHz
#define RGB_MAX_DUTY_CYCLE 100.0
#define RGB_MIN_DUTY_CYCLE 0.0
#define RGB_DEFAULT_DUTY_CYCLE 0.0

/*****************************************************************************/
/* RGB LED Global Variables                                                  */
/*****************************************************************************/
/* Each LED in the RGB LED needs a TCPWM handle use to access the PWM 
 * functionality.  Add these handles below.  The configuration of the TCPWM 
 * is very similar to the initilization of the buzzer.  Or you can also look
 * at the PSoC6 documentation for the TCPWM driver.  
 */
static cyhal_pwm_t Red_LED_PWM;
static cyhal_pwm_t Blue_LED_PWM;
static cyhal_pwm_t Green_LED_PWM;

/*****************************************************************************/
/* RGB LED Function Definitions                                              */
/*****************************************************************************/

/**
 * @brief Initializes the RGB LED
 * 
 * @param enable_pwm 
 * @return true 
 * @return false 
 */
bool hw_init_rgb_led_gpio(void)
{
    cy_rslt_t rslt;
    cy_rslt_t bslt;
    cy_rslt_t gslt;

    rslt = cyhal_gpio_init(BSP_PIN_RGB_RED,  CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, false);
    if (rslt != CY_RSLT_SUCCESS) {
        return false;
    }

    bslt = cyhal_gpio_init(BSP_PIN_RGB_BLUE,  CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, false);
    if (bslt != CY_RSLT_SUCCESS) {
        return false;
    }

    gslt = cyhal_gpio_init(BSP_PIN_RGB_GREEN,  CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, false);
    if (gslt != CY_RSLT_SUCCESS) {
        return false;
    }

    return true;
}

/**
 * @brief Enables the RGB LED to be controlled using PWM. 
 *
 * The period of the PWM is set to 1mS (1kHz refresh rate).
 * 
 * @return false 
 */
bool hw_init_rgb_led_pwm(void)
{
    cy_rslt_t result;

    /* Init the PWM for the red pin */
    result = cyhal_pwm_init(&Red_LED_PWM, BSP_PIN_RGB_RED, NULL);
    if (result != CY_RSLT_SUCCESS) {
        return false;
    }

    result = cyhal_pwm_set_duty_cycle(&Red_LED_PWM, RGB_DEFAULT_DUTY_CYCLE, RGB_PWM_FREQUENCY);
    if (result != CY_RSLT_SUCCESS) {
        return false;
    }

    /* Init the PWM for the blue pin */
    result = cyhal_pwm_init(&Blue_LED_PWM, BSP_PIN_RGB_BLUE, NULL);
    if (result != CY_RSLT_SUCCESS) {
        return false;
    }

    result = cyhal_pwm_set_duty_cycle(&Blue_LED_PWM, RGB_DEFAULT_DUTY_CYCLE, RGB_PWM_FREQUENCY);
    if (result != CY_RSLT_SUCCESS) {
        return false;
    }

    /* Init the PWM for the green pin */
    result = cyhal_pwm_init(&Green_LED_PWM, BSP_PIN_RGB_GREEN, NULL);
    if (result != CY_RSLT_SUCCESS) {
        return false;
    }

    result = cyhal_pwm_set_duty_cycle(&Green_LED_PWM, RGB_DEFAULT_DUTY_CYCLE, RGB_PWM_FREQUENCY);
    if (result != CY_RSLT_SUCCESS) {
        return false;
    }

    return true;
}

/**
 * @brief Sets the color of the specified LED in the the RGB LED
 * 
 * @param color 
 * @param duty_cycle 
 * @return true 
 * @return false 
 */
bool rgb_set_color(
    rgb_led_color_t color,
    float duty_cycle
)
{

    bool result = false;
    
    if (color == RGB_LED_RED) {
        cyhal_gpio_write(BSP_PIN_RGB_RED, 1);
        cyhal_pwm_start(&Red_LED_PWM);
        result = cyhal_pwm_set_duty_cycle(&Red_LED_PWM, duty_cycle, RGB_PWM_FREQUENCY);
    }

    if (color == RGB_LED_BLUE) {
        cyhal_gpio_write(BSP_PIN_RGB_BLUE, 1);
        cyhal_pwm_start(&Blue_LED_PWM);
        result = cyhal_pwm_set_duty_cycle(&Blue_LED_PWM, duty_cycle, RGB_PWM_FREQUENCY);
    }

    if (color == RGB_LED_GREEN) {
        cyhal_gpio_write(BSP_PIN_RGB_GREEN, 1);
        cyhal_pwm_start(&Green_LED_PWM);
        result = cyhal_pwm_set_duty_cycle(&Green_LED_PWM, duty_cycle, RGB_PWM_FREQUENCY);
    }

    return true;
}