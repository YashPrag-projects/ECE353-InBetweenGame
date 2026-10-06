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
volatile console_buffer_t Console_Buffer_A = { .index = 0 };
volatile console_buffer_t Console_Buffer_B = { .index = 0 };

/* Pointers to the buffers used for double buffering */
volatile console_buffer_t *Console_Buffer_Produce = &Console_Buffer_A;
volatile console_buffer_t *Console_Buffer_Consume = &Console_Buffer_B;

/**
 * @brief Console event handler for the UART. This function is called when the UART receives data.
 * It uses a single buffer to store the received data. When a newline character is received, it notifies the console task
 * 
 */
__STATIC_INLINE void console_event_rx_data_basic(void)
{
    uint8_t data;

    // Read in char from uart and store it in buffer
    cyhal_uart_getc(&cy_retarget_io_uart_obj, &data, 0);

    //Echo the char back to console
    cyhal_uart_putc(&cy_retarget_io_uart_obj, data);

    // Check fofr non-newline chars
    if (data != '\n' && data != '\r') {
        //Store hte char in buffer
        Console_Buffer_A.data[Console_Buffer_A.index] = data;

        // Increment index
        Console_Buffer_A.index++;
    } else {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        // Null terminate the string
        Console_Buffer_A.data[Console_Buffer_A.index] = '\0';

        // Notify hte console task
        vTaskNotifyGiveFromISR(TaskHandle_Console_Rx, &xHigherPriorityTaskWoken);

        // If xHigherPrioirty task woken was set to true we shoudl yield to the 
        // scheduler ot ensure hte ocnsole task runs immediately after the ISR
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

/**
 * @brief Console event handler for the UART. This function is called when the UART receives data.
 * It uses a double buffer to store the received data. When a newline character is received, it swaps the buffers
 * 
 */
__STATIC_INLINE void console_event_rx_data_double_buffered(void)
{
    uint8_t data;

    // Read in the char from the UART and store it in hte buffer
    cyhal_uart_getc(&cy_retarget_io_uart_obj, &data, 0);

    // Echo the char back to the console
    cyhal_uart_putc(&cy_retarget_io_uart_obj, data);

    // Check for non-newline chars
    if (data != '\n' && data != '\r') {
        //Store hte char in buffer
        Console_Buffer_Produce->data[Console_Buffer_Produce->index] = data;

        // Increment index
        Console_Buffer_Produce->index++;
    } else {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        // Null terminate the string
        Console_Buffer_Produce->data[Console_Buffer_Produce->index] = '\0';

        // Swap the buffers
        volatile console_buffer_t *temp = Console_Buffer_Produce;
        Console_Buffer_Produce = Console_Buffer_Consume;
        Console_Buffer_Consume = temp;

        // Set hte index of the new producer buffer to 0
        Console_Buffer_Produce->index = 0;

        // Notify hte console task
        vTaskNotifyGiveFromISR(TaskHandle_Console_Rx, &xHigherPriorityTaskWoken);

        // If xHigherPrioirty task woken was set to true we shoudl yield to the 
        // scheduler ot ensure hte ocnsole task runs immediately after the ISR
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}


/**
 * @brief This function is the receive portion of the console ISR. 
 * It is called when the UART Rx FIFO is not empty. The function will read in characters from the UART and store them in a buffer. 
 * 
 */
void console_event_rx_data(void)
{
    //console_event_rx_data_basic();
    console_event_rx_data_double_buffered();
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
        /* Wait for a task notif from the ISR */
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        /* Print out hte received command */
        //printf("\n\r\t *** Received command: %s\r\n", Console_Buffer_A.data);

        if (strcmp(Console_Buffer_Consume->data, "RED_ON") == 0) {
            cyhal_gpio_write(BSP_PIN_RGB_RED, true);
            printf("Red LED turned ON\n");
        } else if (strcmp(Console_Buffer_Consume->data, "RED_OFF") == 0) {
            cyhal_gpio_write(BSP_PIN_RGB_RED, false);
            printf("Red LED turned ON\n");
        } else if (strcmp("BLUE_ON", Console_Buffer_Consume->data) == 0) {
            cyhal_gpio_write(BSP_PIN_RGB_BLUE, true);
            printf("Blue LED turned ON\n");
        } else if (strcmp("BLUE_OFF", Console_Buffer_Consume->data) == 0) {
            cyhal_gpio_write(BSP_PIN_RGB_BLUE, false);
            printf("Blue LED turned OFF\n");
        } else if (strcmp("GREEN_ON", Console_Buffer_Consume->data) == 0) {
            cyhal_gpio_write(BSP_PIN_RGB_GREEN, true);
            printf("Green LED turned ON\n");
        } else if (strcmp("GREEN_OFF", Console_Buffer_Consume->data) == 0) {
            cyhal_gpio_write(BSP_PIN_RGB_GREEN, false);
            printf("Green LED turned OFF\n");
        } else if (strcmp(Console_Buffer_Consume->data, "BUZZER_ON") == 0) {
            buzzer_on();
            printf("Buzzer turned ON\n");
        } else if (strcmp(Console_Buffer_Consume->data, "BUZZER_OFF") == 0) {
            buzzer_off();
            printf("Buzzer turned OFF\n");
        } else if (strcmp(Console_Buffer_Consume->data, "SW1") == 0) {
            if (buttons_sw1_pressed()) {
                printf("SW1 State: ON\n");
            } else {
                printf("SW1 State: OFF\n");
            }
        } else if (strcmp(Console_Buffer_Consume->data, "SW2") == 0) {
            if (buttons_sw2_pressed()) {
                printf("SW2 State: ON\n");
            } else {
                printf("SW2 State: OFF\n");
            }
        } else if (strcmp(Console_Buffer_Consume->data, "SW3") == 0) {
            if (buttons_sw3_pressed()) {
                printf("SW3 State: ON\n");
            } else {
                printf("SW3 State: OFF\n");
            }
        } else {
            printf("\n\r\t *** Unknown Command: %s *** \r\n", Console_Buffer_Consume->data);
        }

        /*Reset the index to 0 */
        Console_Buffer_A.index = 0;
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
    BaseType_t status = pdPASS;

    /* Create the RX Console Task */
    status = xTaskCreate(
        task_console_rx,
        "Console_Rx",
        TASK_CONSOLE_STACK_SIZE,
        NULL,
        TASK_CONSOLE_PRIORITY,
        &TaskHandle_Console_Rx
    );

    if (status != pdPASS) {
        return false;
    }

    return true;
}
#endif /* ECE353_FREERTOS */
