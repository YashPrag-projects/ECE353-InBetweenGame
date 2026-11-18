/**
 * @file payload_ambient_light.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Payload structure for ambient light sensor data
 * @version 0.1
 * @date 2026-07-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef PAYLOAD_AMBIENT_LIGHT_H_
#define PAYLOAD_AMBIENT_LIGHT_H_

#include <stdint.h>
#include <stdbool.h>
#include "i2c.h"

typedef enum 
{
    AMBIENT_LIGHT_CMD_NONE = 0,
    AMBIENT_LIGHT_CMD_READ,
    AMBIENT_LIGHT_CMD_SAMPLE,
    AMBIENT_LIGHT_CMD_DISABLE,
    AMBIENT_LIGHT_CMD_ENABLE
} ambient_light_cmd_t;

typedef struct
{
    ambient_light_cmd_t   cmd;    // Type of ambient light command
    uint16_t              value; // Value read from the IN register or value to write to the OUT register
} payload_ambient_light_t;
#endif