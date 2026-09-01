/**
 * @file cap_touch.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef __CAP_TOUCH_H__
#define __CAP_TOUCH_H__

#include <stdint.h>
#include <stdbool.h>

#define CAP_TOUCH_I2C_ADDR                 0x38

/* Registers used to communicate with the capacitive touch sensor */
#define CAP_TOUCH_TD_STATUS_R            0x02
#define CAP_TOUCH_P1_XH_R                0x03
#define CAP_TOUCH_P1_XL_R                0x04
#define CAP_TOUCH_P1_YH_R                0x05
#define CAP_TOUCH_P1_YL_R                0x06

/**
 * @brief  Check if the capacitive touch sensor is currently being pressed
 * 
 * @return true 
 * @return false 
 */
bool cap_touch_is_pressed(void);

/**
 * @brief  Read the Y value of last touch event
 * 
 * @param y_val 
 * @return true 
 * @return false 
 */
bool cap_touch_read_x(uint16_t *x_val);

/**
 * @brief  Read the X value of last touch event
 * 
 * @param x_val 
 * @return true 
 * @return false 
 */
bool cap_touch_read_y(uint16_t *y_val);

#endif

