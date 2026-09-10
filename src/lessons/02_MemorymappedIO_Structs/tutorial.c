/**
 * @file tutorial.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Tutorial for Lesson 2 - Memory-mapped I/O and Structs
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 2) && (LESSON_TYPE == TUTORIAL)
#include "bsp.h"
#include "platform.h"

/******************************************************************************
 * Macro definitions for task parameters                                                           
 ******************************************************************************/
 #define RECTANGLE_XPOS   (320/2) 
 #define RECTANGLE_YPOS   (240/2)

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Tutorial 02 -- MemorymappedIO Structs";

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

    /* Draw a rectangle on the LCD screen*/
    lcd_draw_rectangle(RECTANGLE_XPOS, RECTANGLE_YPOS, 50, 75, LCD_COLOR_RED, true);

    while(1)
    {

    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/
 void hw_init(void)
 {
    /* Initialize the LCD */
    hw_init_lcd();
 }

#endif