/**
 * @file uart.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "uart.h"
#include "bsp.h"
#include "platform_hal.h"
#include "cy_retarget_io.h"

#undef UART_MUX_ENABLED

void uart_init(void)
{
    /* Initialize the UART interface */
    cy_retarget_io_init(
        BSP_PIN_UART_TX, 
        BSP_PIN_UART_RX, 
        UART_BAUD_RATE
    );
}