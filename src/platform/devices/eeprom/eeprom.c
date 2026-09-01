/**
 * @file eeprom.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "eeprom.h"
#include "bsp.h"
#include "platform_hal.h"
#include "spi.h"

/******************************************************************************
 * Static Functions
 *****************************************************************************/

/**
 * @brief Enables writing to the EEPROM
 * 
 */
 static void MAYBE_UNUSED eeprom_write_enable(void)
{
}

/**
 * @brief Disables writing to the EEPROM
 * 
 */
static void MAYBE_UNUSED eeprom_write_disable(void)
{
}

/**
 * @brief Reads the status of the EEPROM
 * @param status Pointer to store the status
 */
static void MAYBE_UNUSED eeprom_read_status(uint8_t *status)
{
}

/**
 * @brief Waits for a write operation to complete
 * 
 */
static void MAYBE_UNUSED eeprom_wait_for_write(void)
{
}


/**
 * @brief Writes a single byte to the EEPROM
 * 
 * @param address 
 * @param data 
 */
void eeprom_write_u8(uint16_t address, uint8_t data)
{
}

/**
 * @brief Reads a single byte from the EEPROM
 * 
 * @param address 
 * @param data 
 */
void eeprom_read_u8(uint16_t address, uint8_t *data)
{
}


/**
 * @brief Initializes the EEPROM
 * This function assumes that the SPI interface has already been initialized.
 * @return true if initialization is successful, false otherwise
 */
bool hw_init_eeprom(void)
{
    /* Initialize the CS pin */
    return true;
}

