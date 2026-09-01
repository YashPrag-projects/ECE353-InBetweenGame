/**
 * @file spi.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "spi.h"
#include "bsp.h"
#include "platform_hal.h"

static cyhal_spi_t SPI_Obj;
/**
 * @brief Initialize the SPI interface  
 * 
 * @return true 
 * @return false 
 */
bool spi_init(void)
{
	cy_rslt_t   rslt;

	memset(&SPI_Obj, 0, sizeof(SPI_Obj));

    // Configuring the  SPI master:  Specify the SPI interface pins, frame size, SPI Motorola mode
    // and master mode
    rslt = cyhal_spi_init(
    						&SPI_Obj,
							BSP_PIN_SPI_MOSI,	    // MOSI Pin
							BSP_PIN_SPI_MISO,	    // MISO Pin
							BSP_PIN_SPI_CLK,	    // Clock Pin
							NC,				        // CS -- Will control using an IO pin
							NULL,				    // Clock Source -- if not provided a new clock will be allocated
							8,					    // Bits per frame
							CYHAL_SPI_MODE_00_MSB,  // SPI Mode
							false					// Is Subordinate??
						);

    if (rslt == CY_RSLT_SUCCESS)
    {
        // Set the data rate to 1 Mbps
    	rslt = cyhal_spi_set_frequency(&SPI_Obj, BSP_SPI_FREQ);
    }

    if (rslt != CY_RSLT_SUCCESS)
    {
        return false;
    }

    return true;
}


/**
 * @brief  Transmit and receive data over SPI
 * 
 * @param tx_data 
 * @param rx_data 
 * @param length 
 * @return true 
 * @return false 
 */
bool spi_tx(uint8_t *tx_data, uint8_t *rx_data, size_t length)
{
    cy_rslt_t rslt = cyhal_spi_transfer(
        &SPI_Obj,   // SPI object
        tx_data,    // Transmit buffer 
        length,     // Transmit buffer size 
        rx_data,    // Receive buffer
        length,     // Receive buffer size
        0           // Block until complete
    );

    if (rslt != CY_RSLT_SUCCESS)
    {
        return false;
    }

    return true;
}