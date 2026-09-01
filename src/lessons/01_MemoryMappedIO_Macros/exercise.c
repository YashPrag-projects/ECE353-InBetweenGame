/**
 * @file exercise.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Exercise for Lesson 1 - Memory Mapped I/O and Macros
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 1) && (LESSON_TYPE == EXERCISE)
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

/******************************************************************************
 * LED Macros
 ******************************************************************************/

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 01 -- MemoryMappedIO Macros";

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
        /* Add your code here */
    }
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/
 void hw_init(void)
 {
    /* Initialize the Buttons */
    cyhal_gpio_init(BSP_PIN_BUTTON_1, CYHAL_GPIO_DIR_INPUT, CYHAL_GPIO_DRIVE_NONE, false);
    cyhal_gpio_init(BSP_PIN_BUTTON_2, CYHAL_GPIO_DIR_INPUT, CYHAL_GPIO_DRIVE_NONE, false);
    cyhal_gpio_init(BSP_PIN_BUTTON_3, CYHAL_GPIO_DIR_INPUT, CYHAL_GPIO_DRIVE_NONE, false);

    /* Initialize the RGB LED */
    cyhal_gpio_init(BSP_PIN_RGB_RED, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, false);
    cyhal_gpio_init(BSP_PIN_RGB_GREEN, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, false);
    cyhal_gpio_init(BSP_PIN_RGB_BLUE, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, false);    

 }

#endif