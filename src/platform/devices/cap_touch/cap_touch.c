/**
 * @file cap_touch.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "cap_touch.h"
#include "platform_hal.h"
#include "bsp.h"
#include "i2c.h"

/**
 * @brief  Check if the capacitive touch sensor is currently being pressed
 * 
 * @return true 
 * @return false 
 */
bool cap_touch_is_pressed(void)
{ 
  return true;
} 


/**
 * @brief  Read the Y value of last touch event
 * 
 * @param y_val 
 * @return true 
 * @return false 
 */
bool cap_touch_read_y(uint16_t *y_val)
{ 
  return true;
} 

/**
 * @brief  Read the X value of last touch event
 * 
 * @param x_val 
 * @return true 
 * @return false 
 */
bool cap_touch_read_x(uint16_t *x_val)
{ 
  return true;
} 