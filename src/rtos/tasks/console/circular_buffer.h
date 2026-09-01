/**
 * @file circular_buffer.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2023-09-27
 * 
 * @copyright Copyright (c) 2023
 * 
 */
#ifndef __CIRCULAR_BUFFER_H_
#define __CIRCULAR_BUFFER_H_

#include "rtos_common.h"

#if defined(ENABLE_FREERTOS_ECE353)

#define CIRCULAR_BUFFER_SIZE 128


typedef enum {
    CB_SUCCESS = 0,           // Operation completed successfully
    CB_FULL,                  // Buffer is full (add failed)
    CB_EMPTY,                 // Buffer is empty (remove failed)
    CB_INVALID_ARG,           // Invalid input (e.g., null pointer)
} cb_status_t;

typedef struct {
    volatile uint32_t produce_count;
    volatile uint32_t consume_count;
    volatile char data[CIRCULAR_BUFFER_SIZE];
} circular_buffer_t ;


//*****************************************************************************
// Adds a character to the circular buffer.
//
// Parameters
//    buffer  :   The address of the circular buffer.
//    c       :   Character to add.
//*******************************************************************************
cb_status_t circular_buffer_add(circular_buffer_t *buffer, char c);

//*****************************************************************************
// Removes the oldest character from the circular buffer.
//
// Parameters
//    buffer  :   The address of the circular buffer.
//*****************************************************************************
cb_status_t circular_buffer_remove(circular_buffer_t *buffer, char *c);

//*****************************************************************************
// Returns the number of entries currently in the circular buffer 
//
// Parameters
//    buffer  :   The address of the circular buffer.
//*****************************************************************************
cb_status_t circular_buffer_get_count(circular_buffer_t *buffer, uint32_t *count);

//*****************************************************************************
// Returns true if the circular buffer is full, false otherwise.
//
// Parameters
//    buffer  :   The address of the circular buffer.
//*****************************************************************************
bool circular_buffer_full(circular_buffer_t *buffer);

//*****************************************************************************
// Returns true if the circular buffer is empty, false otherwise.
//
// Parameters
//    buffer  :   The address of the circular buffer.
//*****************************************************************************
bool circular_buffer_empty(circular_buffer_t *buffer);

#endif /* ENABLE_FREERTOS_ECE353 */

#endif /* __CIRCULAR_BUFFER_H_ */