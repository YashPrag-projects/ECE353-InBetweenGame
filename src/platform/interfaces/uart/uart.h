/**
 * @file uart.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef UART_H_
#define UART_H_
#include <stdbool.h>
#include <stdint.h>

#define UART_BAUD_RATE 115200

void uart_init(void);

#endif