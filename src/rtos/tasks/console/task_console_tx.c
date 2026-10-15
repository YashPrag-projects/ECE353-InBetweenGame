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
 #include "rtos_common.h"
 #include "rtos_tasks.h"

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
static circular_buffer_t circular_buffer = {.produce_count = 0, .consume_count = 0, .data = {0}};

static SemaphoreHandle_t circular_buffer_mutex;

/* Task handle for task_console_tx */
TaskHandle_t TaskHandle_Console_Tx;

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
    xSemaphoreTake(circular_buffer_mutex, portMAX_DELAY);

    int restLength = length;
    
    for (int i = 0; i < length; i++) {
        while (circular_buffer_add(&circular_buffer, *buffer) != CB_SUCCESS) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        restLength = i;
    }

    restLength = length - restLength;

    cyhal_uart_enable_event(&cy_retarget_io_uart_obj, CYHAL_UART_IRQ_TX_EMPTY, INT_PRIORITY_CONSOLE, true);

   EventBits_t uxBits = xEventGroupWaitBits(
            RTOS_EventGroup,                                                                // EventGroup Handle
            RTOS_EVENT_CIRCULAR_FULL,    // Bits ot wait for
            pdTRUE,                                                                     // Clear bits on exit
            pdFALSE,                                                               // Wait for all bits
            portMAX_DELAY                                                              // Wait indefinitely
        );
    
    for (int i = 0; i < restLength; i++) {
        bool thing = (uxBits & RTOS_EVENT_SW1_PRESSED) == RTOS_EVENT_SW1_PRESSED;
        while (circular_buffer_add(&circular_buffer, *buffer) != CB_SUCCESS && thing) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
    }
    
    
}

/**
 * @brief  This function is the transmit portion of the console ISR. 
 * It is called when the UART Tx FIFO is empty. The function will remove characters from the circular buffer 
 * and sends them to the UART.
 * 
 */
void console_event_tx_data(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    bool buffer_was_full = circular_buffer_full(&Circular_Buffer_Tx);

    char c;

    xSemaphoreTake(circular_buffer_mutex, portMAX_DELAY);
    if (circular_buffer_remove(&circular_buffer, &c) == CB_SUCCESS) {
        cyhal_uart_putc(&cy_retarget_io_uart_obj, c);

        if (buffer_was_full) {
            xEventGroupSetBits(RTOS_EventGroup, RTOS_EVENT_CIRCULAR_FULL);

            vTaskNotifyGiveFromISR(TaskHandle_Console_Tx, &xHigherPriorityTaskWoken);

            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        }
    } else {
        cyhal_uart_enable_event(&cy_retarget_io_uart_obj, CYHAL_UART_IRQ_TX_EMPTY, INT_PRIORITY_CONSOLE, false);
    }
    xSemaphoreGive(circular_buffer_mutex);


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
    circular_buffer_mutex = xSemaphoreCreateMutex();

    if(circular_buffer_mutex == NULL)
    {
        /* The mutex was not created successfully.  Loop indefinitely */
        while(1);
    }

    /* Give the circular buffer mutex */
    xSemaphoreGive(circular_buffer_mutex);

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
    console_tx_send_data(buffer, length);

}

#endif /* ECE353_FREERTOS */
