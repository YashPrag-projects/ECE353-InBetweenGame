/**
 * @file task_console_rx.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-08-21
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "task_console.h"

#if defined(ENABLE_FREERTOS_ECE353)

#include "bsp.h"
#include "circular_buffer.h"
#include "rtos_common.h"

/**
 * @brief 
 * This function is the event handler for the console UART.
 *
 * The ISR will receive characters from the UART and store them in a console buffer
 * until the user presses the ENTER key.  At that point, the ISR will send a task
 * notification to the console task to process the received string.
 *
 * The ISR will also echo the received character back to the console.
 *
 * @param handler_arg 
 * @param event 
 */
void console_event_handler(void *handler_arg, cyhal_uart_event_t event)
{
    (void)handler_arg;

    if ((event & CYHAL_UART_IRQ_RX_NOT_EMPTY) == CYHAL_UART_IRQ_RX_NOT_EMPTY)
    {
        /* Call the function that will read in the character and store it in a buffer */
        console_event_rx_data();
    }

    if ((event & CYHAL_UART_IRQ_TX_EMPTY) == CYHAL_UART_IRQ_TX_EMPTY)
    {
        /* Call the function that will send the next character from the circular buffer */
        console_event_tx_data();
    }
    else
    {
        /* Do Nothing*/
    }
}

/**
 * @brief
 * This function initializes the console tasks and resources.
 * @return true
 * @return false
 */
bool register_task_console(void)
{
    //UART object handle, callback function, user data
    cyhal_uart_register_callback(&cy_retarget_io_uart_obj, console_event_handler, NULL); 

    // create the RX console task
    if(!task_console_resources_init_rx()) {
        return false;
    }

    /* Enable the UART interrupt */
    cyhal_uart_enable_event(
        &cy_retarget_io_uart_obj,       // uart object handle
        CYHAL_UART_IRQ_RX_NOT_EMPTY,    // event to enable
        INT_PRIORITY_CONSOLE,           // Interrupt priority
        true                            // enable/disable the interrupt
    );
   
   
    return true; // Initialization successful
}

#endif /* ECE353_FREERTOS */        