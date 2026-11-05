/**
 * @file temp_sensor.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Temperature sensor driver for the LM75 temperature sensor 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef TEMP_SENSOR_H
#define TEMP_SENSOR_H

#include <stdint.h>
#include <stdbool.h>

#define LM75_SUBORDINATE_ADDR                 0x4F
#define LM75_TEMP_REG						  0x00
#define LM75_PRODUCT_ID_REG                   0x07

#define LM75_PRODUCT_ID                      0xA1

uint8_t LM75_get_product_id(void);
float LM75_get_temp(void);

#endif