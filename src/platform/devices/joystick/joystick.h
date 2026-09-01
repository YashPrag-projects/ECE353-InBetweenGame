/**
 * @file joystick.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef JOYSTICK_H_
#define JOYSTICK_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    JOYSTICK_DIR_CENTER,
    JOYSTICK_DIR_UP,
    JOYSTICK_DIR_DOWN,
    JOYSTICK_DIR_LEFT,
    JOYSTICK_DIR_RIGHT,
    JOYSTICK_DIR_UP_LEFT,
    JOYSTICK_DIR_UP_RIGHT,
    JOYSTICK_DIR_DOWN_LEFT,
    JOYSTICK_DIR_DOWN_RIGHT
} joystick_direction_t;

/**
 * @brief Initializes the joystick
 * 
 * @return true 
 * @return false 
 */
bool hw_init_joystick(void);

/**
 * @brief Reads the current position of the joystick and returns the x and y values. 
 * 
 * @param x 
 * @param y 
 * @return true 
 * @return false 
 */
bool joystick_read(uint16_t *x, uint16_t *y);

/**
 * @brief Determines the direction of the joystick based on the x and y values. 
 * 
 * @param direction 
 * @return true 
 * @return false 
 */
bool joystick_get_direction(joystick_direction_t *direction);

#endif /* JOYSTICK_H_ */