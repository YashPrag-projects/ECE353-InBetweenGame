/**
 * @file payload_joystick.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #ifndef PAYLOAD_JOYSTICK_H_
 #define PAYLOAD_JOYSTICK_H_

 #include <stdint.h>
 #include <stdbool.h>
 #include "joystick.h"

 typedef enum 
 {
     JOYSTICK_CMD_NONE = 0,
     JOYSTICK_CMD_READ_POSITION,
     JOYSTICK_CMD_READ_DIRECTION,
     JOYSTICK_CMD_DISABLE,
     JOYSTICK_CMD_ENABLE
 } joystick_cmd_t;

 typedef struct
 {
    joystick_cmd_t cmd;                 // Type of joystick command
    uint16_t x;                          // X position
    uint16_t y;                          // Y position
    joystick_direction_t direction;      // Direction of joystick
 } payload_joystick_t;
 #endif