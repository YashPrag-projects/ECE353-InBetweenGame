/**
 * @file bsp.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef BSP_H_
#define BSP_H_

#define MCU_FREQUENCY_HZ 100000000 // 100 MHz

/*****************************************************************************/
/* UART                                                                      */
/*****************************************************************************/
#define BSP_PIN_UART_RX        P5_0
#define BSP_PIN_UART_TX        P5_1
#define BSP_PORT_UART          SCB5

/*****************************************************************************/
/* RGB LED                                                                   */
/*****************************************************************************/
#define BSP_PIN_RGB_RED        P9_0
#define BSP_PORT_RGB_RED       GPIO_PRT9
#define BSP_MASK_RGB_RED       (1 << 0)

#define BSP_PIN_RGB_BLUE       P8_0
#define BSP_PORT_RGB_BLUE      GPIO_PRT8
#define BSP_MASK_RGB_BLUE      (1 << 0)

#define BSP_PIN_RGB_GREEN      P9_2
#define BSP_PORT_RGB_GREEN     GPIO_PRT9
#define BSP_MASK_RGB_GREEN     (1 << 0)
/*****************************************************************************/
/* Push Buttons                                                              */
/*****************************************************************************/
#define BSP_PIN_BUTTON_1       P6_3
#define BSP_PORT_BUTTON_1      GPIO_PRT6
#define BSP_MASK_BUTTON_1      (1 << 3)

#define BSP_PIN_BUTTON_2       P6_4
#define BSP_PORT_BUTTON_2      GPIO_PRT6
#define BSP_MASK_BUTTON_2      (1 << 4)

#define BSP_PIN_BUTTON_3       P6_5
#define BSP_PORT_BUTTON_3      GPIO_PRT6
#define BSP_MASK_BUTTON_3      (1 << 5)
/*****************************************************************************/
/* I2C                                                                       */
/*****************************************************************************/
#define BSP_PIN_I2C_SCL        P0_2
#define BSP_PIN_I2C_SDA        P0_3
#define BSP_I2C_FREQUENCY      100000 // 100 kHz

/*****************************************************************************/
/* BUZZER                                                                    */
/*****************************************************************************/
#define BSP_PORT_BUZZER        GPIO_PRT6
#define BSP_MASK_BUZZER        (1 << 2)
#define BSP_PIN_BUZZER         P6_2
/***************************************************************************/
/* SPI                                                                     */
/***************************************************************************/
#define BSP_PIN_SPI_MOSI       P7_0
#define BSP_PIN_SPI_MISO       P7_1
#define BSP_PIN_SPI_CLK        P7_2
#define BSP_SPI_FREQ           10000000 // 10 MHz

/*****************************************************************************/
/* EEPROM                                                                    */
/*****************************************************************************/
#define BSP_PIN_EEPROM_CS      P7_3
/*****************************************************************************/
/* IMU                                                                       */
/*****************************************************************************/
#define BSP_PIN_IMU_CS         P7_4

/*****************************************************************************/
/* LCD                                                                       */
/*****************************************************************************/
#define BSP_PIN_LCD_D0         P2_0
#define BSP_PIN_LCD_D1         P2_1
#define BSP_PIN_LCD_D2         P2_2
#define BSP_PIN_LCD_D3         P2_3
#define BSP_PIN_LCD_D4         P2_4
#define BSP_PIN_LCD_D5         P2_5
#define BSP_PIN_LCD_D6         P2_6
#define BSP_PIN_LCD_D7         P2_7
#define BSP_PIN_LCD_CSX        P1_0
#define BSP_PIN_LCD_DCX        P1_1
#define BSP_PIN_LCD_WRX        P1_2

#define BSP_PORT_LCD_DATA       GPIO_PRT2
#define BSP_PORT_LCD_CSX        GPIO_PRT1
#define BSP_PORT_LCD_DCX        GPIO_PRT1
#define BSP_PORT_LCD_WRX        GPIO_PRT1

#define BSP_MASK_LCD_CSX        (1 << 0)
#define BSP_MASK_LCD_DCX        (1 << 1)
#define BSP_MASK_LCD_WRX        (1 << 2)

/*****************************************************************************/
/* Joystick                                                                  */
/*****************************************************************************/
#define BSP_PIN_JOYSTICK_X     P10_6
#define BSP_PIN_JOYSTICK_Y     P10_7

/*****************************************************************************/
/* GPIO Pins Used as Interrupts                                              */
/*****************************************************************************/

/*****************************************************************************/
/* IPC UART                                                                  */
/*****************************************************************************/

void uw_bsp_init(void);

#endif /* BSP_H_ */