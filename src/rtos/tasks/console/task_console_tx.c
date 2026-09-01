/**
 * @file task_console.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-08-15
 * 
 * @copyright Copyright (c) 2025
 * 
 */
 #include "task_console.h"

#if defined(ENABLE_FREERTOS_ECE353)

/**
 * @brief
 * This file contains the implementation of the console transmit (Tx) task.
 * The task is responsible for sending characters to the UART.
 * 
 * Tasks can print messages by sending the string to task_console_tx() using
 * a FreeRTOS queue.
 *
 * task_console_tx() will add the characters to a circular buffer that is
 * accessed by the UART interrupt service routine (ISR).
 *
 */

/* Global Variables */

/* Task handle for task_console_tx */

/* circular buffer used for transmission */

/**
 * @brief This function adds data to the circular buffer for transmission. In order to ensure that the entire message 
 * is transmitted without being interrupted by another task, a mutex is used to protect access to the circular buffer.
 *
 * Data added to the circular buffer will be sent to the UART by the ISR when the Tx FIFO is empty.  The Console ISR
 * is responsible for removing characters from the circular buffer and sending them to the UART.
 * 
 * @param buffer 
 * @param length 
 */
static void console_tx_send_data(char *buffer, uint32_t length)
{
    /* When sending a message to the console, we need to make sure that the entire message is transmitted 
     * without being interrupted by another task that might modify the buffer.  To do so, we will 
     * take a mutex before adding data to the buffer.
     */
}

/**
 * @brief  This function is the transmit portion of the console ISR. 
 * It is called when the UART Tx FIFO is empty. The function will remove characters from the circular buffer 
 * and sends them to the UART.
 * 
 */
void console_event_tx_data(void)
{
}


/**
 * @brief 
 * This function initializes the resources for the console Tx task. 
 * Initialization of transmit resources will include:
 *
 *  - Initializing the circular buffer for UART transmission
 *  - Create the FreeRTOS Mutex used to protect the circular buffer
 * 
 * @return true  if initialization is successful
 * @return false if initialization fails
 * @return false 
 */
bool task_console_resources_init_tx(void)
{
    return true; // Resources initialized successfully
}

/**
 * @brief
 * This function acts as a wrapper function that allows other tasks to send formatted strings to the console. 
 * It formats a message, including the name of the calling task, and sends it to the circular buffer for transmission.
 *
 * Example usage: 
 * task_console_printf("Send Message");
 * task_console_printf("Formatted number: %d", 42);
 *
 * @param str_ptr Pointer to the format string.
 * @param ...     Additional arguments for formatting.
 */
void task_console_print_info(char *str_ptr, ...)
{
    char buffer[CONSOLE_MAX_MESSAGE_LENGTH];
    uint32_t length = 0;
    va_list args;

    /* Format into local stack buffer */
    va_start(args, str_ptr);

    const char *task_name = pcTaskGetName(NULL);
    length = snprintf(buffer, sizeof(buffer), "%-16s : ", task_name);

    length += vsnprintf(buffer + length,
                        sizeof(buffer) - length,
                        str_ptr,
                        args);

    va_end(args);

    /* Clamp length */
    if (length > sizeof(buffer))
        length = sizeof(buffer);

    /* Send the formatted data for transmission */
    console_tx_send_data(buffer, length);

}

/**
 * @brief
 * This function acts as a wrapper function that allows other tasks to send formatted strings to the console. 
 * It formats a message and sends it to the circular buffer for transmission.
 */
void task_console_printf(char *str_ptr, ...)
{
    char buffer[CONSOLE_MAX_MESSAGE_LENGTH];
    va_list args;

    va_start(args, str_ptr);
    int length = vsnprintf(buffer, sizeof(buffer), str_ptr, args);
    va_end(args);

    if (length <= 0)
        return;

    if (length > (int)sizeof(buffer))
        length = sizeof(buffer);


    /* Send the formatted data for transmission */
    console_tx_send_data(buffer, length, true);

}

#endif /* ECE353_FREERTOS */
