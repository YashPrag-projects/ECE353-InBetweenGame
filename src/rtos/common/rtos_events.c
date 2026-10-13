/**
 * @file rtos_events.c
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2026-06-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #include "rtos_events.h"
 #include <stdio.h>

 #if defined(ENABLE_FREERTOS_ECE353)

EventGroupHandle_t RTOS_EventGroup;


void rtos_events_init(void)
{
    RTOS_EventGroup = xEventGroupCreate();
    if (RTOS_EventGroup == NULL) {
        //handle error
        printf("Error: Failed to create RTOS Event Group.\n");
        CY_ASSERT(0);
    }
}

 #endif