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
#include "imu.h"


/******************************************************************************
 * Static Functions
 *****************************************************************************/

/**
 * @brief Enables writing to the EEPROM
 * 
 */
 static void MAYBE_UNUSED eeprom_write_enable(void)
{
    uint8_t tx_data[1] = {EEPROM_CMD_WREN}; // MSB = 0
    uint8_t rx_data[1];

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 0);

    spi_tx(tx_data, rx_data, 1);

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 1);
}

/**
 * @brief Disables writing to the EEPROM
 * 
 */
static void MAYBE_UNUSED eeprom_write_disable(void)
{
    uint8_t tx_data[1] = {EEPROM_CMD_WRDI}; // MSB = 0
    uint8_t rx_data[1];

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 0);

    spi_tx(tx_data, rx_data, 1);

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 1);
}

/**
 * @brief Reads the status of the EEPROM
 * @param status Pointer to store the status
 */
static void MAYBE_UNUSED eeprom_read_status(uint8_t *status)
{
    uint8_t tx_data[2] = {EEPROM_CMD_RDSR, 0x00}; // MSB = 0
    uint8_t rx_data[2];

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 0);

    spi_tx(tx_data, rx_data, 2);

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 1);

    *status = rx_data[1];
}

/**
 * @brief Waits for a write operation to complete
 * 
 */
static void MAYBE_UNUSED eeprom_wait_for_write(void)
{
    uint8_t status;

    do {
        eeprom_read_status(&status);
    } while (status & 0x1);
}


/**
 * @brief Writes a single byte to the EEPROM
 * 
 * @param address 
 * @param data 
 */
void eeprom_write_u8(uint16_t address, uint8_t data)
{
    eeprom_wait_for_write();
    eeprom_write_enable();

    uint8_t tx_data[4] = {EEPROM_CMD_WRITE, (address >> 8) & 0xFF, address & 0x00FF, data}; // MSB = 0
    uint8_t rx_data[4];

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 0);

    spi_tx(tx_data, rx_data, 4);

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 1);

    eeprom_write_disable();
}

/**
 * @brief Reads a single byte from the EEPROM
 * 
 * @param address 
 * @param data 
 */
void eeprom_read_u8(uint16_t address, uint8_t *data)
{

    eeprom_wait_for_write();

    uint8_t tx_data[4] = {EEPROM_CMD_READ, (address >> 8) & 0xFF, address & 0x00FF, 0x00}; // MSB = 0
    uint8_t rx_data[4];

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 0);

    spi_tx(tx_data, rx_data, 4);

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 1);

    *data = rx_data[3];
}


/**
 * @brief Initializes the EEPROM
 * This function assumes that the SPI interface has already been initialized.
 * @return true if initialization is successful, false otherwise
 */
bool hw_init_eeprom(void)
{
    /* Initialize the CS pin */
    cyhal_gpio_init(BSP_PIN_EEPROM_CS, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, true);

    cyhal_gpio_write(BSP_PIN_EEPROM_CS, 1);

    return true;
}

