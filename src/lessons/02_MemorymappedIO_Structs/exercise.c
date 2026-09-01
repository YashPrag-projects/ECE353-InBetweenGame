/**
 * @file exercise.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Exercise for Lesson 2 - Memory-mapped I/O and Structs
 * @version 0.1
 * @date 2026-06-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 2) && (LESSON_TYPE == EXERCISE)
#include "bsp.h"
#include "platform.h"

/******************************************************************************
 * Macro definitions for task parameters                                                           
 ******************************************************************************/
 #define LCD_MSG_XPOS   100 
 #define LCD_MSG_YPOS   120

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 02 -- MemorymappedIO Structs";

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

    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/
 void hw_init(void)
 {

 }

#endif