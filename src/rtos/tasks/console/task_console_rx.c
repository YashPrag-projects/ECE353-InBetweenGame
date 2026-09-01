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
#if defined (ENABLE_FREERTOS_ECE353)

#include "cli.h"
#include "bsp.h"

/**
 * @brief
 * This file contains the implementation of the console receive (Rx) task.
 * The task is responsible for processing incoming console commands and
 * controlling the state of the LEDs accordingly.
 * 
 * The task uses a double buffer to process the incoming console commands.
 * The supported commands will be "RED_ON" and "RED_OFF" to control the red LED.
 */

/* Task handle for task_console_rx */
TaskHandle_t TaskHandle_Console_Rx;

/* Allocate storage for double buffers */

/* Pointers to the buffers used for double buffering */

/**
 * @brief Console event handler for the UART. This function is called when the UART receives data.
 * It uses a single buffer to store the received data. When a newline character is received, it notifies the console task
 * 
 */
__STATIC_INLINE void console_event_rx_data_basic(void)
{
}

/**
 * @brief Console event handler for the UART. This function is called when the UART receives data.
 * It uses a double buffer to store the received data. When a newline character is received, it swaps the buffers
 * 
 */
__STATIC_INLINE void console_event_rx_data_double_buffered(void)
{
}


/**
 * @brief This function is the receive portion of the console ISR. 
 * It is called when the UART Rx FIFO is not empty. The function will read in characters from the UART and store them in a buffer. 
 * 
 */
void console_event_rx_data(void)
{
    #if defined(ENABLE_CONSOLE_RX_DOUBLE_BUFFERING)
    console_event_rx_data_double_buffered();
    #else
    console_event_rx_data_basic();
    #endif
}

/**
 * @brief
 * This function is the bottom half task for receiving console input.
 *
 * It waits for a task notification from the ISR indicating that a new 
 * command has been received. The task then processes the command and 
 * controls the state of the LEDs accordingly.
 *
 * @param param Unused parameter
 */
void task_console_rx(void *param)
{
    (void)param; // Unused parameter
    while (1)
    {
    }
}

/**
 * @brief
 * This function initializes the resources for the console Rx task.
 * @return true if resources were initialized successfully
 * @return false if resource initialization failed
 */
bool task_console_resources_init_rx(void)
{
    return true;
}
#endif /* ECE353_FREERTOS */
