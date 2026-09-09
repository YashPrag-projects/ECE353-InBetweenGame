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
    return true;
}