/**
 * @file payload_temp_sensor.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Payload structure for temperature sensor data
 * @version 0.1
 * @date 2026-07-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef PAYLOAD_TEMP_SENSOR_H_
#define PAYLOAD_TEMP_SENSOR_H_

#include <stdint.h>
#include <stdbool.h>
#include "i2c.h"

typedef enum 
{
    TEMP_SENSOR_CMD_NONE = 0,
    TEMP_SENSOR_CMD_READ_TEMP,
} temp_sensor_cmd_t;

typedef struct
{
    temp_sensor_cmd_t   cmd;    // Type of temperature sensor command
    float               temp;   // Temperature value read from the sensor
} payload_temp_t;
#endif