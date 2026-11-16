/**
 * @file payload_eeprom.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef PAYLOAD_EEPROM_H
#define PAYLOAD_EEPROM_H

#include <stdint.h>
#include <stdbool.h>
#include "spi.h"

typedef enum 
{
    EEPROM_CMD_NONE = 0,
    EEPROM_CMD_READ_BYTE,
    EEPROM_CMD_WRITE_BYTE,
    EEPROM_CMD_DISABLE,
    EEPROM_CMD_ENABLE
} eeprom_cmd_t;

typedef struct
{
    eeprom_cmd_t   cmd;    // Type of EEPROM command
    uint16_t       address; // Address to read from or write to
    uint8_t        value;   // Value read from the EEPROM or value to write to the EEPROM
} payload_eeprom_t;

#endif