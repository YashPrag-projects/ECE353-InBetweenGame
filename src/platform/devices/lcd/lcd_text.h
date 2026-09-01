/**
 * @file lcd_text.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef LCD_TEXT_H_
#define LCD_TEXT_H_

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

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
 bool lcd_draw_string(
    char * str, 
    uint16_t x_offset, 
    uint16_t y, 
    uint16_t fg_color, 
    uint16_t bg_color
);

#endif /* LCD_TEXT_H_ */