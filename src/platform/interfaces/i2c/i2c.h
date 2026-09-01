/**
 * @file i2c.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef I2C_H_
#define I2C_H_

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/**
 * @brief Initialize the I2C interface
 * 
 * @return true 
 * @return false 
 */
bool i2c_init(void);

/**
 * @brief Write a single byte to a specific register on an I2C device
 * 
 * @param device_addr 
 * @param reg_addr 
 * @param data 
 * @return true 
 * @return false 
 */
bool i2c_write_u8(uint8_t device_addr, uint8_t reg_addr, uint8_t data);

/**
 * @brief 
 * 
 * @param device_addr 
 * @param reg_addr 
 * @param data 
 * @return true 
 * @return false 
 */
bool i2c_write_u16(uint8_t device_addr, uint8_t reg_addr, uint16_t data);


/**
 * @brief Read a single byte from a specific register on an I2C device
 * 
 * @param device_addr 
 * @param reg_addr 
 * @param data 
 * @return true 
 * @return false 
 */
bool i2c_read_u8(uint8_t device_addr, uint8_t reg_addr, uint8_t *data);

/**
 * @brief Read a single uint16_t from a specific register on an I2C device
 * 
 * @param device_addr 
 * @param reg_addr 
 * @param data 
 * @return true 
 * @return false 
 */
bool i2c_read_u16(uint8_t device_addr, uint8_t reg_addr, uint16_t *data);

#endif /* I2C_H_ */