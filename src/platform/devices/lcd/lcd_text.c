/**
 * @file lcd_text.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "lcd_text.h"
#include  "lcd_hw.h"
#include "lcd_font.h"
#include "lcd.h"
#include "../../platform_hal.h"

#define LCD_STRING_HEIGHT_20PT 32

/****************************************************************************** 
 * LCD Text Drawing Functions
 *
 * These functions provide higher-level drawing operations for text on the LCD.
 * They are built on top of the lower-level hardware interface functions defined 
 * in lcd_hw.c.
 *
 * This file is intended for use by application code that needs to draw text 
 * on the LCD.
 ******************************************************************************/

 /**
  * @brief Erases a line from the LCD console
  * 
  * @param x_offset 
  */
 static void lcd_console_erase_line(uint8_t x_offset, uint16_t y)
{
    lcd_draw_rectangle(
        x_offset, 
        y, 
        320 - x_offset, 
        LCD_STRING_HEIGHT_20PT, 
        LCD_COLOR_BLACK, 
        false); // Fill the rectangle with black color
}

/****************************************************************************** 
 * @brief Draw a character to the LCD.  The character will only be displayed if it will be 
 * fully rendered on the screen.
 * 
 * @param x 
 * @param y 
 * @param c 
 * @param color_fg 
 * @param color_bg 
 * @return true 
 * @return false 
 ******************************************************************************/
 static bool MAYBE_UNUSED lcd_draw_char(uint16_t *x, uint16_t y, char c, uint16_t color_fg, uint16_t color_bg)
{
    // Verify that the x pointer is not NULL
    if (x == NULL) {
        return false;
    }
    // Check to see if the width of the charater bitmap plus the offset is greater than 320
    if ((*x + lcd_font_20pt_get_width(c)) > 320) { 
        return false;
    }
    // Draw the image
    lcd_draw_image(*x, y, lcd_font_20pt_get_width(c), lcd_font_20pt_get_height(c), lcd_font_20pt_get_bitmap(c), color_fg, color_bg, false);
    // Move the x offset for the next character
    *x += lcd_font_20pt_get_width(c);

    return true;
}

/******************************************************************************
 * @brief Draws a string of characters to the LCD screen at the specified coordinates.
 * 
 * @param str       Null-terminated string to draw 
 * @param x_offset  X coordinate of the starting position for the string 
 *                  (top-left corner of the first character)
 * @param y         Y coordinate of the starting position for the string 
 *                  (top-left corner of the first character)    
 * @param fg_color  Foreground color to use for the text 
 *                  (color of the characters) 
 * @param bg_color  Background color to use for the text 
 *                  (color of the pixels not in the characters) 
 * @return true 
 * @return false 
 ******************************************************************************/
 bool lcd_draw_string(
    char * str, 
    uint16_t x_offset, 
    uint16_t y, 
    uint16_t fg_color, 
    uint16_t bg_color
 )
{
        if (str == NULL)
    {
        return false; 
    }


    lcd_console_erase_line(x_offset, y);

	/* Determine the length of the string */
    int length = strlen(str);

    /* Draw each character in the string */
    for (int i = 0; i < length; i++) {
        lcd_draw_char(&x_offset, y, str[i], fg_color, bg_color);
    }
    
    return true;
}