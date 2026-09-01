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
    return true;
}


bool io_expander_read(uint8_t *value)
{
    return true;
}

/**
 * @brief Initialize the IO Expander
 * 
 * @return true 
 * @return false 
 */
bool hw_init_io_expander(void)
{
    bool success = true;
    return success;
}
