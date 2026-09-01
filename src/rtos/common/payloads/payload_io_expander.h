/**
 * @file payload_io_expander.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Payload structure for I/O expander data
 * @version 0.1
 * @date 2026-07-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef PAYLOAD_IO_EXPANDER_H_
#define PAYLOAD_IO_EXPANDER_H_

#include <stdint.h>
#include <stdbool.h>
#include "i2c.h"

typedef enum 
{
    IO_EXPANDER_CMD_NONE = 0,
    IO_EXPANDER_CMD_READ,
    IO_EXPANDER_CMD_WRITE,
} io_expander_cmd_t;

typedef struct
{
    io_expander_cmd_t   cmd;    // Type of I/O expander command
    uint8_t              value; // Value read from the IN register or value to write to the OUT register
} payload_io_expander_t;
#endif