/**
 * @file temp_sensor.c
 * @author Joe Krachey (joe.krachey@wisc.edu)
 * @brief  Implementation of the LM75 temperature sensor driver
 * @version 0.1
 * @date 2026-07-16
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "temp_sensor.h"
#include "platform_hal.h"
#include "bsp.h"
#include "i2c.h"

/**
 * @brief Get the product ID of the LM75 temperature sensor
 * 
 * @return uint8_t 
 */
uint8_t LM75_get_product_id(void)
{
	uint8_t prod_id = 0;

	return prod_id;
}

/**
 * @brief Get the temperature from the LM75 temperature sensor
 * 
 * @return float 
 */
float LM75_get_temp(void)
{
	float temp = 0.0;

	return temp;
}

