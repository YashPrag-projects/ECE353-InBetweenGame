/**
 * @file task_joystick.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #include "task_buttons.h"
 #include "task_console.h"

 #if defined(ENABLE_FREERTOS_ECE353)

 /******************************************************************************/
/* Function Declarations                                                      */
/******************************************************************************/

/******************************************************************************/
/* Global Variables                                                           */
/******************************************************************************/

/******************************************************************************/
/* Static Function Definitions                                                */
/******************************************************************************/

/******************************************************************************/
/* Public Function Definitions                                                */
/******************************************************************************/

 void task_buttons(void *arg)
{
    bool sw1_prev_state = false;
    bool sw2_prev_state = false;
    bool sw3_prev_state = false;

    bool sw1_curr_state = false;
    bool sw2_curr_state = false;
    bool sw3_curr_state = false;


    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(10));

        sw1_curr_state = buttons_sw1_pressed();
        sw2_curr_state = buttons_sw2_pressed();
        sw3_curr_state = buttons_sw3_pressed();
        
        /* Send an Event on the falling edge of hte button press */
        if (sw1_curr_state && !sw1_prev_state) {
            xEventGroupSetBits(RTOS_EventGroup, RTOS_EVENT_SW1_PRESSED);
        }

        /* Send an Event on the falling edge of hte button press */
        if (sw2_curr_state && !sw2_prev_state) {
            xEventGroupSetBits(RTOS_EventGroup, RTOS_EVENT_SW2_PRESSED);
        }

        /* Send an Event on the falling edge of hte button press */
        if (sw3_curr_state && !sw3_prev_state) {
            xEventGroupSetBits(RTOS_EventGroup, RTOS_EVENT_SW3_PRESSED);
        }

        // Update hte previous state of hte buttons
        sw1_prev_state = sw1_curr_state;
        sw2_prev_state = sw2_curr_state;
        sw3_prev_state = sw3_curr_state;
    }
}


/**
 * @brief Initialises the Queue and register the task with the FreeRTOS scheduler.
 * 
 * @return true 
 * @return false 
 */
bool register_task_buttons(void)
{
    BaseType_t ret = xTaskCreate(
        task_buttons,
        "Buttons",
        TASK_BUTTONS_STACK_SIZE,
        NULL,
        TASK_BUTTONS_PRIORITY,
        NULL
    );

    if (ret != pdPASS) {
        return false;
    }

    return true;
}

 #endif // ENABLE_FREERTOS_ECE353