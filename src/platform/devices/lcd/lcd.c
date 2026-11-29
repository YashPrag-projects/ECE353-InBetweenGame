/**
 * @brief 
 * 
 */
/**
 * @file lcd.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "bsp.h"
#include "platform_hal.h"
#include "lcd.h"
#include "lcd_hw.h"
#include "lcd_text.h"

/******************************************************************************
 * @brief HW04 Methods
 ******************************************************************************/
static uint8_t lcd_brightness_pct = 100;

void lcd_set_brightness(uint8_t pct)
{
    if (pct > 100) {
        pct = 100;
    }
    lcd_brightness_pct = pct;
}

uint8_t lcd_get_brightness(void)
{
    return lcd_brightness_pct;
}

/* Scales an RGB565 color by the current brightness */
static uint16_t lcd_scale_color(uint16_t color)
{
    if (lcd_brightness_pct >= 100) {
        return color;
    }

    uint32_t r = (color >> 11) & 0x1F;
    uint32_t g = (color >> 5)  & 0x3F;
    uint32_t b =  color        & 0x1F;

    r = (r * lcd_brightness_pct) / 100;
    g = (g * lcd_brightness_pct) / 100;
    b = (b * lcd_brightness_pct) / 100;

    return (uint16_t)((r << 11) | (g << 5) | b);
}

/******************************************************************************
 * @brief Initializes the LCD screen
 ******************************************************************************/
bool hw_init_lcd(void)
{
  bool result = false;

  result = lcd_config_gpio();

  if(result == true)
  {
    lcd_config_screen();
    lcd_clear_screen(LCD_COLOR_BLACK);
    return true;
  }
  else
  {
    return false;
  }

}

/******************************************************************************
 * @brief Clears the LCD screen with a specified color
 ******************************************************************************/
void lcd_clear_screen(uint16_t bColor)
{
  uint16_t i,j;
  lcd_set_pos(0,LCD_ROWS - 1, 0,LCD_COLS - 1);

  bColor = lcd_scale_color(bColor);
  for (i=0;i< LCD_COLS ;i++)
  {
        for(j= 0; j < LCD_ROWS; j++)
        {
            lcd_write_data_u16(bColor);
        }
  }
}

/******************************************************************************
 * @brief Draws a rectangle on the LCD
 * 
 * @param x_start 
 * @param y_start 
 * @param width_pixels 
 * @param height_pixels 
 * @param fColor 
 * @param centered 
 ******************************************************************************/
void lcd_draw_rectangle
  (
  uint16_t x_start,                 // X coordinate starting address
  uint16_t y_start,                 // Y coordinate starting address
  uint16_t width_pixels,            // image width
  uint16_t height_pixels,           // image height
  uint16_t fColor,                  // foreground color
  bool centered                     // Center the image on the provided coordinates
)
{
  uint16_t i;
  uint16_t j;
  uint16_t x0;
  uint16_t x1;
  uint16_t y0;
  uint16_t y1;

  lcd_get_coordinates(
    x_start, 
    y_start, 
    width_pixels, 
    height_pixels, 
    &x0, 
    &x1, 
    &y0, 
    &y1,
    centered
  ); 

  lcd_set_pos(x0,x1, y0, y1);

  fColor = lcd_scale_color(fColor);

  for (i=0;i< height_pixels ;i++)
  {
    for(j= 0; j < width_pixels; j++)
    {
      lcd_write_data_u16(fColor);
    }
  }
}


/******************************************************************************
 * @brief Draws an image on the LCD
 * 
 * @param x_start 
 * @param y_start 
 * @param width_pixels 
 * @param height_pixels 
 * @param image 
 * @param fColor 
 * @param bColor 
 * @param centered 
 ******************************************************************************/
 
void lcd_draw_image(
  uint16_t x_start,                 // X coordinate starting address
  uint16_t y_start,                 // Y coordinate starting address
  uint16_t width_pixels,            // image width
  uint16_t height_pixels,           // image height
  const uint8_t *image,             // bitmap of the image
  uint16_t fColor,                  // foreground color
  uint16_t bColor,                  // background color
  bool centered                     // Center the image on the provided coordinates
)
{
  uint16_t i,j;
  uint8_t data= 0;
  uint16_t byte_index;
  uint16_t bytes_per_row;
  uint16_t x0;
  uint16_t x1;
  uint16_t y0;
  uint16_t y1;

  lcd_get_coordinates(
    x_start, 
    y_start, 
    width_pixels, 
    height_pixels, 
    &x0, 
    &x1, 
    &y0, 
    &y1,
    centered
  ); 

  lcd_set_pos(x0, x1, y0, y1);

  bytes_per_row = width_pixels / 8;
  if( (width_pixels % 8) != 0)
  {
    bytes_per_row++;
  }

  fColor = lcd_scale_color(fColor);
  bColor = lcd_scale_color(bColor);
  for (i=0;i< height_pixels ;i++)
  {
        for(j= 0; j < width_pixels; j++)
        {
            if( (j %8) == 0)
            {
              byte_index = (i*bytes_per_row) + j/8;
              data = image[byte_index];
            }
            if ( data & 0x80)
            {
                lcd_write_data_u16(fColor);
            }
            else
            {
                lcd_write_data_u16(bColor);
            }
            data  = data << 1;
        }
  }
}