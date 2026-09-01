/**
 * @file platform.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "platform.h"
#include "cy_retarget_io.h"

extern char NAME[];

void platform_init(void)
{

    /* Initialize the serial busses used in class.  These are used for communication with various peripherals */
    uart_init();
    i2c_init();
    spi_init();
}

void platform_print_banner(char *lesson_name)
{
    printf("\x1b[2J\x1b[;H");
    printf("**************************************************\n\r");
    printf("* ECE353 - Embedded Systems Design\n\r");
    printf("* Student Name: %s\n\r", NAME);
    printf("* %s\n\r", lesson_name);    
    printf("* Date: %s\n\r", __DATE__);
    printf("* Time: %s\n\r", __TIME__);
    printf("**************************************************\n\r");
}