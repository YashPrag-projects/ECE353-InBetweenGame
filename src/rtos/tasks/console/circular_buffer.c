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
  if (buffer == NULL) {
    return true;
  }

  /*Use the buffer-> produce_count and buffer->consume count
   *to determine if the ciruclar buffer is empty
   */
  if (buffer -> produce_count == buffer->consume_count) {
    return true;
  } else {
    return false;
  }

}

//*****************************************************************************
// Returns true if the circular buffer is full.  Returns false if it is not.
//
// Parameters
//    buffer  :   The address of the circular buffer.
//*****************************************************************************
bool circular_buffer_full(circular_buffer_t *buffer)
{
  if(buffer == NULL) {
    return false;
  }

  // we need to know how many characters there are
  if ((buffer->produce_count - buffer->consume_count) == CIRCULAR_BUFFER_SIZE) {
    return true;
  } else {
    return false;
  }
}

//*****************************************************************************
// Returns the number of bytes currently in the circular buffer 
//
// Parameters
//    buffer  :   The address of the circular buffer.
//*****************************************************************************
cb_status_t circular_buffer_get_count(circular_buffer_t *buffer, uint32_t *count)
{
  cb_status_t status = CB_SUCCESS;

  if (buffer == NULL || count == NULL) {
    status = CB_INVALID_ARG;
  } else {
    *count = buffer->produce_count - buffer->consume_count;
  }

  return status;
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
  if (buffer == NULL) {
    return CB_INVALID_ARG;
  }

  /* Using function to determine if ciruclar buffer is full*/
  if (circular_buffer_full(buffer)) {
    return CB_FULL;
  }

  // add data
  buffer-> data[buffer->produce_count % CIRCULAR_BUFFER_SIZE] = c;
  buffer->produce_count++;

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
  if (buffer == NULL || c == NULL) {
    return CB_INVALID_ARG;
  }

  if (circular_buffer_empty(buffer)) {
    return CB_EMPTY;
  }

  *c = buffer->data[buffer->consume_count % CIRCULAR_BUFFER_SIZE];
  buffer->consume_count++;

  return CB_SUCCESS;
}
#endif // ECE353_FREERTOS 