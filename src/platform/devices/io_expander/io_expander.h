/**
 * @file io_expander.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef io_expander_H_
#define io_expander_H_

#include <stdbool.h>
#include <stdint.h>

#define IOXP_I2C_ADDR 0x20

#define IOXP_ADDR_INPUT_PORT            0x00
#define IOXP_ADDR_OUTPUT_PORT           0x01
#define IOXP_ADDR_POLARITY              0x02
#define IOXP_ADDR_CONFIG                0x03
#define IOXP_ADDR_INVALID               0xFF

// active low I2C button on P7 
#define IOXP_MASK_BUTTON   (1 << 7)

#define IOXP_DEFAULT_CONFIG             0x80



/**
 * @brief Write a value to the IO Expander
 * 
 * @param value 
 */
bool io_expander_write(uint8_t value);

/**
 * @brief Read a value from the IO Expander
 * 
 * @param value Pointer to store the read value
 */
bool io_expander_read(uint8_t *value);

/* @brief Initialize the IO Expander
 * 
 * @return true if initialization was successful, false otherwise
 */
bool hw_init_io_expander(void);



#endif