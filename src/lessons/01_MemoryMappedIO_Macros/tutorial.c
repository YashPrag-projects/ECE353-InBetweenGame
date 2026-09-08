/**
 * @file tutorial.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Tutorial for Lesson 1 - Memory Mapped I/O and Macros
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 1) && (LESSON_TYPE == TUTORIAL)
#include "bsp.h"
#include "platform.h"

/******************************************************************************
 * Macros for bit positioning                                                           
 ******************************************************************************/
#define BIT_0    (1 << 0)
#define BIT_1    (1 << 1)
#define BIT_2    (1 << 2)
#define BIT_3    (1 << 3)
#define BIT_4    (1 << 4)
#define BIT_5    (1 << 5)
#define BIT_6    (1 << 6)
#define BIT_7    (1 << 7)

/******************************************************************************
 * Button Macros
 ******************************************************************************/
#define ADDR_PORT6_IN   (0x40310310)
#define REG_PORT6_IN    (*(volatile uint32_t*)(ADDR_PORT6_IN))
#define REG_SW1_IN      REG_PORT6_IN

/******************************************************************************
 * LED Macros
 ******************************************************************************/
#define ADDR_PORT9_OUT   (0x40310310)
#define REG_PORT9_OUT    (*(volatile uint32_t*)(ADDR_PORT9_OUT))
#define REG_RGB_RED_OUT  REG_PORT9_OUT
/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Tutorial 01 -- MemoryMappedIO Macros";

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void  application_start(void)
{
    platform_print_banner(LESSON_NAME);

    hw_init();

    while(1)
    {
        if((REG_SW1_IN & 0x8) == 0x0) {
            /* SW1 is pressed, so turn on the red LED */
            REG_RGB_RED_OUT = REG_RGB_RED_OUT | 0x01;
        }
        else {
            /* SW1 is not pressed, so turn on the red LED */
            REG_RGB_RED_OUT = REG_RGB_RED_OUT & 0xFFFFFFFE;
        }
    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/
 void hw_init(void)
 {
    /* Initialize the Button 1 */
    hw_init_buttons();

    /* Initialize the Button 1 */
    hw_init_rgb_led_gpio();
 }

#endif