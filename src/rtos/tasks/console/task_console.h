/**
 * @file task_console.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-08-15
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#ifndef TASK_CONSOLE_H
#define TASK_CONSOLE_H

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#include "circular_buffer.h"

#undef ENABLE_CONSOLE_RX_DOUBLE_BUFFERING
#undef ENABLE_CONSOLE_TX_CIRCULAR_BUFFERING

#define INT_PRIORITY_CONSOLE        5 
#define CONSOLE_MAX_MESSAGE_LENGTH  64 
#define TASK_CONSOLE_STACK_SIZE     (2*configMINIMAL_STACK_SIZE)
#define TASK_CONSOLE_PRIORITY       (tskIDLE_PRIORITY + 1)

// Data structure to hold console message data when using 
// FreeRTOS and double buffering
typedef struct {
    char data[CONSOLE_MAX_MESSAGE_LENGTH]; // Buffer to hold the input string
    uint8_t index;    // Current index in the buffer
} console_buffer_t;

// Global variables used for receiving data
extern volatile console_buffer_t Console_Buffer_A;
extern volatile console_buffer_t Console_Buffer_B;
extern volatile console_buffer_t *Console_Buffer_Produce;
extern volatile console_buffer_t *Console_Buffer_Consume;
extern TaskHandle_t TaskHandle_Console_Rx;

// Global variable for transmitting data
extern circular_buffer_t Circular_Buffer_Tx;
extern QueueHandle_t xQueue_Console_Tx;
extern TaskHandle_t TaskHandle_Console_Tx;

// Handle for the Console UART
extern cyhal_uart_t cy_retarget_io_uart_obj;

bool task_console_resources_init_rx(void);
void console_event_rx_data(void);

bool task_console_resources_init_tx(void);
void console_event_tx_data(void);


bool register_task_console(void);
void task_console_printf(char *str_ptr, ...);
void task_console_print_info(char *str_ptr, ...);

#endif /* ENABLE_FREERTOS_ECE353 */

#endif /* TASK_CONSOLE_H */
