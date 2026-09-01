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

#if (LESSON_NUMBER == 1) && (LESSON_TYPE == HOMEWORK)
#include <stdio.h>
#include "bsp.h"
#include "platform.h"
#include "between.h"

#define TICKS_PERIOD_MS_050 5000000

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char     LESSON_NAME[] = "Fall 2026 - HW01 - Between Card Rendering";
cyhal_trng_t    trng_obj;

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
    /* Enable the random number generator */
    cyhal_trng_init(&trng_obj);
 }

#endif