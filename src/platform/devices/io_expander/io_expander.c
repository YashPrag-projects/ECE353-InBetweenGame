/**
 * @file io_expander.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "io_expander.h"
#include "bsp.h"
#include "platform_hal.h"
#include "i2c.h"


bool io_expander_write(uint8_t value)
{
    return i2c_write_u8(IOXP_I2C_ADDR, IOXP_ADDR_OUTPUT_PORT, value);
}


bool io_expander_read(uint8_t *value)
{
    return i2c_read_u8(IOXP_I2C_ADDR, IOXP_ADDR_INPUT_PORT, value);
}

/**
 * @brief Initialize the IO Expander
 * 
 * @return true 
 * @return false 
 */
bool hw_init_io_expander(void)
{
    bool success = i2c_write_u8(IOXP_I2C_ADDR, IOXP_ADDR_CONFIG, IOXP_DEFAULT_CONFIG);
    success &= i2c_write_u8(IOXP_I2C_ADDR, IOXP_ADDR_OUTPUT_PORT, IOXP_DEFAULT_CONFIG);
    
    return success;
}
