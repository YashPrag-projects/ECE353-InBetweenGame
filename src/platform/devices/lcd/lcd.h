/**
 * @file lcd.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef LCD_H_
#define LCD_H_

#include <stdint.h>
#include <stdbool.h>

// HW04 Methods
void lcd_set_brightness(uint8_t pct);
uint8_t lcd_get_brightness(void);

/**
 * @brief Clears the entire screen with the provided color
 * @param bColor Color to paint the entire screen with
 */
void lcd_clear_screen(
  uint16_t bColor   //  Color to paint the entire screen with
);

/**
 * @brief 
 * Draws a bitmap image to the LCD screen at the specified coordinates.  
 * The image is provided as a pointer to an array of pixel data.
 * The function will draw the image with the specified foreground and 
 * background colors, and can optionally center the image on the provided 
 * coordinates.
 * 
 * @param x_start 
 *    X coordinate of the top-left corner of the image (or center if centered=true)
 * @param y_start
 *    Y coordinate of the top-left corner of the image (or center if centered=true) 
 * @param width_pixels
 *   Width of the image in pixels 
 * @param height_pixels
 *   Height of the image in pixels 
 * @param image
 *   Pointer to the image data (array of pixel values) 
 * @param fColor
 * Foreground color to use for the image (color of the pixels in the image) 
 * @param bColor
 * Background color to use for the image (color of the pixels not in the image) 
 * @param centered
 * If true, the image will be centered on the provided coordinates. 
 * If false, the top-left corner of the image will be at the provided coordinates. 
 */
void lcd_draw_image(
  uint16_t x_start,                 // X coordinate starting address
  uint16_t y_start,                 // Y coordinate starting address
  uint16_t width_pixels,            // image width
  uint16_t height_pixels,           // image height
  const uint8_t *image,             // bitmap of the image
  uint16_t fColor,                  // foreground color
  uint16_t bColor,                  // background color
  bool centered                     // Center the image on the provided coordinates
);


/**
 * @brief 
 * Draws a filled rectangle to the LCD screen at the specified coordinates.
 * @param x_start
 * X coordinate of the top-left corner of the rectangle (or center if centered=true) 
 * @param y_start
 * Y coordinate of the top-left corner of the rectangle (or center if centered=true) 
 * @param width_pixels 
 * Width of the rectangle in pixels
 * @param height_pixels 
 * Height of the rectangle in pixels
 * @param fColor
 * Color to use for the rectangle 
 * @param centered
 * If true, the rectangle will be centered on the provided coordinates. 
 * If false, the top-left corner of the rectangle will be at the provided coordinates.  
 */
void lcd_draw_rectangle
  (
  uint16_t x_start,                 // X coordinate starting address
  uint16_t y_start,                 // Y coordinate starting address
  uint16_t width_pixels,            // image width
  uint16_t height_pixels,           // image height
  uint16_t fColor,                  // foreground color
  bool centered                     // Center the image on the provided coordinates
);

/**
 * @brief Initializes the LCD screen
 * Initializes the GPI pins used to control the LCD, and sends the 
 * necessary commands to initialize the LCD screen for use. 
 */
bool hw_init_lcd(void);

#endif