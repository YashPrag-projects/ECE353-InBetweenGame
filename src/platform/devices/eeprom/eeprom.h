/**
 * @file eeprom.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef EEPROM_H_
#define EEPROM_H_

#include <stdint.h>
#include <stdbool.h>

/******************************************************************************/
/* EEPROM MACROS                                                              */
/******************************************************************************/
#define EEPROM_CMD_WREN					0x06
#define EEPROM_CMD_WRDI					0x04
#define EEPROM_CMD_RDSR					0x05
#define EEPROM_CMD_WRSR					0x01
#define EEPROM_CMD_READ					0x03
#define EEPROM_CMD_WRITE				0x02
#define EEPROM_CMD_RDID					0x83
#define EEPROM_CMD_WRID					0x82
#define EEPROM_CMD_RDLS					0x83
#define EEPROM_CMD_LID 					0x82

/******************************************************************************/
/* Public Functions                                                           */
/******************************************************************************/

void eeprom_write_u8(uint16_t address, uint8_t data);

void eeprom_read_u8(uint16_t address, uint8_t *data);

bool hw_init_eeprom(void);

#endif /* EEPROM_H_ */