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

	// read hte product ID register
	i2c_read_u8(
		LM75_SUBORDINATE_ADDR,
		LM75_PRODUCT_ID_REG,
		&prod_id
	);

	return prod_id;
}

/**
 * @brief Get the temperature from the LM75 temperature sensor
 * 
 * @return float 
 */
float LM75_get_temp(void)
{
	uint16_t raw_value = 0;

	// read 2 bytes from temp register
	i2c_read_u16(
		LM75_SUBORDINATE_ADDR,
		LM75_TEMP_REG,
		&raw_value
	);

	// Need to format the raw val read from sensor
	// the lm75 returns a 9-bit, 2's comp value
	raw_value = (int16_t)(raw_value >> 7);

	// convert raw value to Celsius
	// each bit is worth 0.5 degrees C
	float temp = (double) raw_value / 2;

	return temp;
}

