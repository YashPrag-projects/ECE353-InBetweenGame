/**
 * @file spi.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef SPI_H_
#define SPI_H_

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/**
 * @brief Initialize the SPI interface
 * 
 * @return true 
 * @return false 
 */
bool spi_init(void);

/**
 * @brief  Transmit and receive data over SPI
 * 
 * @param tx_data 
 * @param rx_data 
 * @param length 
 * @return true 
 * @return false 
 */
bool spi_tx(uint8_t *tx_data, uint8_t *rx_data, size_t length);

#endif /* SPI_H_ */