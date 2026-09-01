/**
 * @file rgb_led.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef RGB_LED_H_
#define RGB_LED_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    RGB_LED_RED = 0,
    RGB_LED_GREEN,
    RGB_LED_BLUE,
} rgb_led_color_t;

/**
 * @brief Initializes the GPIO pins for the RGB LED
 * 
 * @return true if the GPIO pins were initialized successfully, false otherwise
 */
bool hw_init_rgb_led_gpio(void);

/**
 * @brief  Enables the RGB LED to be controlled using PWM.
 */
bool hw_init_rgb_led_pwm(void);

/**
 * @brief Sets the color of the RGB LED
 * 
 * @param color The color to set
 * @param duty_cycle The duty cycle for the specified color
 * @return true if the color was set successfully, false otherwise
 */
bool rgb_set_color(
    rgb_led_color_t color,
    float duty_cycle
);

#endif /* RGB_LED_H_ */ 