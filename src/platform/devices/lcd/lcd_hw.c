/**
 * @file lcd_hw.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "lcd_hw.h"
#include "bsp.h"
#include "platform_hal.h"

#undef SPLIT_8080_BUS

/****************************************************************************** 
 * LCD Hardware Interface
 *
 * These functions provide low-level access to the LCD hardware, including
 * initialization and basic drawing operations. Higher-level drawing functions
 * (e.g. for text) should be implemented in lcd_text.c using these primitives.
 *
 * This file is intended for use by lcd_text.c and related modules.
 ******************************************************************************/

/******************************************************************************
  * @brief
  * Writes a single byte to the LCD screen. The byte is sent over the 8-bit
  * parallel interface to the LCD controller. The function handles the necessary
  * GPIO operations to set the data lines and control signals for the write
 *****************************************************************************/
__STATIC_INLINE void lcd_write_byte(uint8_t byte)
{
  /* Write all 8 bits to the data port */
  BSP_PORT_LCD_DATA->OUT = byte;
}

/******************************************************************************
 * @brief 
 * Writes an 8-bit command to the LCD screen. The command is specified by the value of DL. 
 * @param DL 
 * @return __STATIC_INLINE 
 *****************************************************************************/
void lcd_write_cmd_u8(uint8_t DL)
{
  
  // Start a transaction to the LCD by setting LCD_CSX low
  BSP_PORT_LCD_CSX->OUT_CLR = BSP_MASK_LCD_CSX;
  // Indicate this is an instruction by setting the value on the LCD_DCX GPIO Pin
  BSP_PORT_LCD_DCX->OUT_CLR = BSP_MASK_LCD_DCX;
  // Send the 8 bits of the command 
  lcd_write_byte(DL);
  // Set the write signal LCD_WRX low
  BSP_PORT_LCD_WRX->OUT_CLR = BSP_MASK_LCD_WRX;
  // Set the write signal LCD_WRX high
  BSP_PORT_LCD_WRX->OUT_SET = BSP_MASK_LCD_WRX;
  // Default back to sending a data packet by LCD_DCX GPIO Pin
  BSP_PORT_LCD_DCX->OUT_SET = BSP_MASK_LCD_DCX;
  // End the transaction to the LCD by setting LCD_CSX high
  BSP_PORT_LCD_CSX->OUT_SET = BSP_MASK_LCD_CSX;
}

/*******************************************************************************
* Function Name: lcd_write_data_u8
********************************************************************************
* Summary: Writes 8-bits of data to the specified LCD characteristic
* Return:
*  Nothing
*******************************************************************************/
void  lcd_write_data_u8 (uint8_t x)
{
  // Start a transaction to the LCD by setting LCD_CSX low
  BSP_PORT_LCD_CSX->OUT_CLR = BSP_MASK_LCD_CSX;
  // Write the data byte
  lcd_write_byte(x);
  // Set the write signal LCD_WRX low
  BSP_PORT_LCD_WRX->OUT_CLR = BSP_MASK_LCD_WRX;
  // Set the write signal LCD_WRX high
  BSP_PORT_LCD_WRX->OUT_SET = BSP_MASK_LCD_WRX;
  // End the transaction to the LCD by setting LCD_CSX high
  BSP_PORT_LCD_CSX->OUT_SET = BSP_MASK_LCD_CSX;
}

/*******************************************************************************
* Function Name: lcd_write_data_u16
********************************************************************************
* Summary:
* Return:
*  Nothing
*******************************************************************************/
//write  data word
void  lcd_write_data_u16(uint16_t y)
{
  uint8_t DH = y>>8;
  uint8_t DL = y;
  // Start a transaction to the LCD by setting LCD_CSX low
  BSP_PORT_LCD_CSX->OUT_CLR = BSP_MASK_LCD_CSX;
  // Send the upper 8 bits of the current pixel's color
  lcd_write_byte(DH);
  // Set the write signal LCD_WRX low
  BSP_PORT_LCD_WRX->OUT_CLR = BSP_MASK_LCD_WRX;
  // Set the write signal LCD_WRX high
  BSP_PORT_LCD_WRX->OUT_SET = BSP_MASK_LCD_WRX;
  // Send the lower 8 bits of the current pixel's color
  lcd_write_byte(DL);
  // Set the write signal LCD_WRX low
  BSP_PORT_LCD_WRX->OUT_CLR = BSP_MASK_LCD_WRX;
  // Set the write signal LCD_WRX high
  BSP_PORT_LCD_WRX->OUT_SET = BSP_MASK_LCD_WRX;
  // End the transaction to the LCD by setting LCD_CSX high
  BSP_PORT_LCD_CSX->OUT_SET = BSP_MASK_LCD_CSX;
}

/******************************************************************************
 * @brief 
 *  Used to set the column and page address of the LCD screen for subsequent pixel data writes.
 * @param x0 
 * @param x1 
 * @param y0 
 * @param y1 
 ******************************************************************************/
void lcd_set_pos(uint16_t x0,uint16_t x1,uint16_t y0,uint16_t y1)
{
   lcd_write_cmd_u8(LCD_CMD_SET_COLUMN_ADDR);
  lcd_write_data_u16(x0);
  lcd_write_data_u16(x1);
  lcd_write_cmd_u8(LCD_CMD_SET_PAGE_ADDR);
  lcd_write_data_u16(y0);
  lcd_write_data_u16(y1);
  lcd_write_cmd_u8(LCD_CMD_MEMORY_WRITE);//LCD_WriteCMD(GRAMWR);
}

/******************************************************************************
 * @brief 
 * Used to determine coordinates of the bounding box of an image/shape
 * @param x_start 
 * @param x_len 
 * @param y_start 
 * @param y_len 
 * @param x0 
 * @param x1 
 * @param y0 
 * @param y1 
 * @param centered 
 ******************************************************************************/
void lcd_get_coordinates(
  uint16_t  x_start,
  uint16_t  y_start,
  uint16_t  x_len,
  uint16_t  y_len,
  uint16_t  *x0, 
  uint16_t  *x1, 
  uint16_t  *y0, 
  uint16_t  *y1,
  bool      centered)
{
  if(centered)
  {
    // Set the left Col to be the center point minus half the width
    *x0 = x_start - (x_len/2);

    // Set the Right Col to be the center point plus half the width
    *x1 = x_start + (x_len/2);

    // Account for a width that is an even number
    if( (x_len & 0x01) == 0x00)
    {
        *x1 = *x1 - 1;
    }

    // Set the upper Row to be the center point minus half the height
    *y0 = y_start  - (y_len/2);

    // Set the upper Row to be the center point minus half the height
    *y1 = y_start  + (y_len/2) ;

    // Account for a height that is an  number
    if( (y_len & 0x01) == 0x00)
    {
        *y1 = *y1 - 1;
    }

  }
  else 
  {
    *x0 = x_start;
    *x1 = x_start + x_len -1;
    *y0 = y_start;
    *y1 = y_start + y_len -1;
  }
 
}

/******************************************************************************
 * @brief 
 * Configures the LCD screen by sending the necessary commands and data to initialize it for use. 
 * This includes setting up the pixel format, frame rate, gamma correction, and other settings. 
 * The specific commands and data values are based on the requirements of the LCD screen being used.
 * The screen is also rotated 180 degrees in this function to match the orientation of the display on the board.
 ******************************************************************************/
void lcd_config_screen(void)

{
  lcd_write_cmd_u8(LCD_CMD_SOFTWARE_RESET); //software reset
  Cy_SysLib_Delay(50);

  lcd_write_cmd_u8(LCD_CMD_SLEEP_OUT);
  Cy_SysLib_Delay(120);
  lcd_write_cmd_u8(0xCF);
  lcd_write_data_u8(0x00);
  lcd_write_data_u8(0x83);
  lcd_write_data_u8(0X30);

  lcd_write_cmd_u8(0xED);
  lcd_write_data_u8(0x64);
  lcd_write_data_u8(0x03);
  lcd_write_data_u8(0X12);
  lcd_write_data_u8(0X81);

  lcd_write_cmd_u8(0xE8);
  lcd_write_data_u8(0x85);
  lcd_write_data_u8(0x01);
  lcd_write_data_u8(0x79);

  lcd_write_cmd_u8(0xCB);
  lcd_write_data_u8(0x39);
  lcd_write_data_u8(0x2C);
  lcd_write_data_u8(0x00);
  lcd_write_data_u8(0x34);
  lcd_write_data_u8(0x02);

  lcd_write_cmd_u8(0xF7);
  lcd_write_data_u8(0x20);

  lcd_write_cmd_u8(0xEA);
  lcd_write_data_u8(0x00);
  lcd_write_data_u8(0x00);

  lcd_write_cmd_u8(LCD_CMD_POWER_CONTROL_2);    //Power control
  lcd_write_data_u8(0x11);   //SAP[2:0];BT[3:0]

  lcd_write_cmd_u8(LCD_CMD_VCOMM_CONTROL_1);    //VCM control 1
  lcd_write_data_u8(0x34);
  lcd_write_data_u8(0x3D);

  lcd_write_cmd_u8(LCD_CMD_VCOMM_CONTROL_2);    //VCM control 2
  lcd_write_data_u8(0xC0);

  lcd_write_cmd_u8(LCD_CMD_MEMORY_ACCESS_CONTROL);    // Memory Access Control
  lcd_write_data_u8(0x68);

  lcd_write_cmd_u8(LCD_CMD_PIXEL_FORMAT_SET);      // Pixel format
  lcd_write_data_u8(0x55);  //16bit

  lcd_write_cmd_u8(LCD_CMD_FRAME_CONTROL_NORMAL_MODE);        // Frame rate
  lcd_write_data_u8(0x00);
  lcd_write_data_u8(0x1D);  //61Hz

  lcd_write_cmd_u8(0xB6);    // Display Function Control
  lcd_write_data_u8(0x0A);
  lcd_write_data_u8(0xA2);
  lcd_write_data_u8(0x27);
  lcd_write_data_u8(0x00);

  lcd_write_cmd_u8(LCD_CMD_ENTRY_MODE_SET); //Entry mode
  lcd_write_data_u8(0x07);

  lcd_write_cmd_u8(LCD_CMD_DISPLAY_FUNCTION_CONTROL);    // 3Gamma Function Disable
  lcd_write_data_u8(0x08);

  lcd_write_cmd_u8(LCD_CMD_GAMMA_SET);    //Gamma curve selected
  lcd_write_data_u8(0x01);

  lcd_write_cmd_u8(LCD_CMD_POSITIVE_GAMMA_CORRECTION); //positive gamma correction
  lcd_write_data_u8(0x1f);
  lcd_write_data_u8(0x1a);
  lcd_write_data_u8(0x18);
  lcd_write_data_u8(0x0a);
  lcd_write_data_u8(0x0f);
  lcd_write_data_u8(0x06);
  lcd_write_data_u8(0x45);
  lcd_write_data_u8(0x87);
  lcd_write_data_u8(0x32);
  lcd_write_data_u8(0x0a);
  lcd_write_data_u8(0x07);
  lcd_write_data_u8(0x02);
  lcd_write_data_u8(0x07);
  lcd_write_data_u8(0x05);
  lcd_write_data_u8(0x00);

  lcd_write_cmd_u8(LCD_CMD_NEGATIVE_GAMMA_CORRECTION); //Negative gamma correction
  lcd_write_data_u8(0x00);
  lcd_write_data_u8(0x25);
  lcd_write_data_u8(0x27);
  lcd_write_data_u8(0x05);
  lcd_write_data_u8(0x10);
  lcd_write_data_u8(0x09);
  lcd_write_data_u8(0x3a);
  lcd_write_data_u8(0x78);
  lcd_write_data_u8(0x4d);
  lcd_write_data_u8(0x05);
  lcd_write_data_u8(0x18);
  lcd_write_data_u8(0x0d);
  lcd_write_data_u8(0x38);
  lcd_write_data_u8(0x3a);
  lcd_write_data_u8(0x1f);

  /* Rotate the screen if needed */
  //lcd_write_cmd_u8(LCD_CMD_MEMORY_ACCESS_CONTROL);    // Memory Access Control
  //lcd_write_data_u8(0xA8); // Set the MADCTL register to rotate the screen 180 degrees

   lcd_write_cmd_u8(LCD_CMD_SLEEP_OUT);    //Exit Sleep
   Cy_SysLib_Delay(120);
   lcd_write_cmd_u8(LCD_CMD_DISPLAY_ON);    //Display on
   Cy_SysLib_Delay(50);
}

/******************************************************************************
 * @brief Configures the GPIO pins for the LCD
 * 
 * @return cy_rslt_t 
 *****************************************************************************/
bool lcd_config_gpio(void)
{
  cy_rslt_t rslt = CY_RSLT_SUCCESS;

  cyhal_gpio_t output_pins[] = {
    BSP_PIN_LCD_CSX,
    BSP_PIN_LCD_DCX,
    BSP_PIN_LCD_WRX,
    BSP_PIN_LCD_D0,
    BSP_PIN_LCD_D1,
    BSP_PIN_LCD_D2,
    BSP_PIN_LCD_D3,
    BSP_PIN_LCD_D4,
    BSP_PIN_LCD_D5,
    BSP_PIN_LCD_D6,
    BSP_PIN_LCD_D7,
  };

  // Initalize all GPIO pins used for LCD
  // to be outputs with a strong drive mode and set them high
  for (int i = 0; i < sizeof(output_pins)/sizeof(output_pins[0]); i++) {
    rslt = cyhal_gpio_init(output_pins[i], CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, true);
    if (rslt != CY_RSLT_SUCCESS) {
      return false;
    }
  }

  return true;
}
