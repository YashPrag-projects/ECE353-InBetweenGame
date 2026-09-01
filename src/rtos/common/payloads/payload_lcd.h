/**
 * @file lcd_payload.h
 * @author Joe Krachey (joe.krachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-08
 * 
 * 
 */
#ifndef LCD_PAYLOAD_H
#define LCD_PAYLOAD_H

#include <stdint.h>
#include <stdbool.h>

 typedef enum 
 {
     LCD_CMD_NONE = 0,
     LCD_CMD_CLEAR_SCREEN,
     LCD_CMD_DRAW_RECTANGLE,
     LCD_CMD_DRAW_STRING,
 } lcd_cmd_t;

 typedef struct
 {
    lcd_cmd_t cmd;                 // Type of lcd command
    uint16_t x;                     // X coordinate
    uint16_t y;                     // Y coordinate
    uint16_t width;                 // Width (only for rectangle)
    uint16_t height;                // Height (only for rectangle)
    uint16_t fcolor;                // Foreground color
    uint16_t bcolor;                // Background color
    bool centered;                  // Centered flag
    uint8_t string[32];             // String to display (only for draw string)
 } payload_lcd_t;

 #endif /* LCD_PAYLOAD_H */