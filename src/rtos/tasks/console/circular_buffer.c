/**
 * @file circular_buffer.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief
 * @version 0.1
 * @date 2023-09-27
 *
 * @copyright Copyright (c) 2023
 *
 */
#include "circular_buffer.h"

#if defined (ENABLE_FREERTOS_ECE353)
#include "freertos_support.h"

//*****************************************************************************
// Returns true if the circular buffer is empty.  Returns false if it is not.
//
// Parameters
//    buffer  :   The address of the circular buffer.
//*****************************************************************************
bool circular_buffer_empty(circular_buffer_t *buffer)
{
  return true;

}

//*****************************************************************************
// Returns true if the circular buffer is full.  Returns false if it is not.
//
// Parameters
//    buffer  :   The address of the circular buffer.
//*****************************************************************************
bool circular_buffer_full(circular_buffer_t *buffer)
{
  return true;
}

//*****************************************************************************
// Returns the number of bytes currently in the circular buffer 
//
// Parameters
//    buffer  :   The address of the circular buffer.
//*****************************************************************************
cb_status_t circular_buffer_get_count(circular_buffer_t *buffer, uint32_t *count)
{
  return CB_SUCCESS;
}


//*****************************************************************************
// Adds a character to the circular buffer.
//
// Parameters
//    buffer  :   The address of the circular buffer.
//    c       :   Character to add.
//*******************************************************************************
cb_status_t circular_buffer_add(circular_buffer_t *buffer, char c)
{
  return CB_SUCCESS;
}

//*****************************************************************************
// Removes the oldest character from the circular buffer.
//
// Parameters
//    buffer  :   The address of the circular buffer.
//
// Returns
//    The character removed from the circular buffer.  If the circular buffer
//    is empty, the value of the character returned is set to 0.
//*****************************************************************************
cb_status_t circular_buffer_remove(circular_buffer_t *buffer, char *c)
{
  return CB_SUCCESS;
}
#endif // ECE353_FREERTOS 