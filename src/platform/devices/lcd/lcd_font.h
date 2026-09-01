#pragma once

#include <stdint.h>
#include <stddef.h>


/******************************************************************************
 * LCD Font Access Utilities
 *
 * These inline functions provide safe access to font metadata and bitmap data.
 * All bitmap data is read-only and should not be modified.
 *
 * This file is intended for use by lcd_text.c and related modules.
 ******************************************************************************/

/*******************************************************************************
 * LARGE NUMBER FONT
 ******************************************************************************/

/**
 * @brief Get height of a large number digit
 *
 * @param digit Value 0–9
 * @return Height in pixels (0 if invalid)
 */
uint16_t lcd_large_numbers_get_height(uint8_t digit);

/**
 * @brief Get width of a large number digit
 *
 * @param digit Value 0–9
 * @return Width in pixels (0 if invalid)
 */
uint16_t lcd_large_numbers_get_width(uint8_t digit);

/**
 * @brief Get bitmap pointer for a large number digit
 *
 * @param digit Value 0–9
 * @return Pointer to bitmap (NULL if invalid)
 */
const uint8_t *lcd_large_numbers_get_bitmap(uint8_t digit);

/**
 * @brief Get bitmap pointer for a large number digit
 *
 * @param digit Value 0–9
 * @return Pointer to bitmap (NULL if invalid)
 */
const uint8_t * lcd_large_numbers_get_bitmap(uint8_t digit);


/*******************************************************************************
 *20PT FONT
 ******************************************************************************/

/**
 * @brief Convert ASCII character to font index
 *
 * @param c ASCII character
 * @return Index into descriptor table, or -1 if invalid
 */
int lcd_font_20pt_get_index(char c);

/**
 * @brief Get height of a character in 20pt font
 *
 * @param c ASCII character
 * @return Height in pixels (0 if invalid)
 */
uint16_t lcd_font_20pt_get_height(char c);

/**
 * @brief Get width of a character in 20pt font
 *
 * @param c ASCII character
 * @return Width in pixels (0 if invalid)
 */
uint16_t lcd_font_20pt_get_width(char c);

/**
 * @brief Get bitmap pointer for a character in 20pt font
 *
 * @param c ASCII character
 * @return Pointer to bitmap (NULL if invalid)
 */
const uint8_t * lcd_font_20pt_get_bitmap(char c);