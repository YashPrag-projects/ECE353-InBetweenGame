/**
 * @file payload_cap_touch.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef PAYLOAD_CAP_TOUCH_H_
#define PAYLOAD_CAP_TOUCH_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum 
{
    CAP_TOUCH_CMD_NONE = 0,
    CAP_TOUCH_CMD_READ,
} cap_touch_cmd_t;

typedef struct
{
    cap_touch_cmd_t   cmd;      // Type of Cap Touch command
    uint16_t           x;       // X value read from the Cap Touch Sensor
    uint16_t           y;       // Y value read from the Cap Touch Sensor
    bool             pressed;   // True if the Cap Touch Sensor is currently being pressed       
} payload_cap_touch_t;

#endif