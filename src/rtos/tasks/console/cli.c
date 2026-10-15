/**
 * @file cli.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-21
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #include "cli.h"

 #if defined(ENABLE_FREERTOS_ECE353)

 #include "task_console.h"

 /****************************************************************************
  * Define the command handlers for each CLI command 
  ****************************************************************************/
 void cli_red(char *duty_cycle);
 void cli_green(char *duty_cycle);
 void cli_blue(char *duty_cycle);
void cli_buzzer(char *frequency);
 void cli_sw1(void);
 void cli_sw2(void);
 void cli_sw3(void);
 void cli_lcd(uint16_t x_pos, uint16_t y_pos, char *msg);

 /****************************************************************************
  * Array of CLI commands
  ****************************************************************************/
 static cli_command_t cli_commands[] = {
     {"RED", "RED <0-100>\n", cli_red},
     {NULL, NULL, NULL} // Null terminate the array
 };

 /* Define the number of CLI commands*/
 #define NUM_CLI_COMMANDS (sizeof(cli_commands) / sizeof(cli_command_t) - 1)

 /****************************************************************************
  * String to float and string to long conversion functions
  ****************************************************************************/
 /* This function converts a string to a float.  It ensures that
  * the string is a valid float and that it is between 0.0 and 100.0.  
  * If the string is not a valid float or is out of range, it returns -1.0.
  */
 static float get_duty_cycle_from_string(char *duty_cycle)
 {
    if (duty_cycle == NULL)
    {
        return -1.0; // Invalid duty cycle
    }

    char *endptr;
    errno = 0;

    float value = strtof(duty_cycle, &endptr);

    if (endptr == duty_cycle ||     /* no conversion */
        *endptr != '\0' ||          /* extra characters */
        errno == ERANGE ||          /* overflow/underflow */
        !isfinite(value) ||         /* inf, -inf, nan */
        value < 0.0f ||
        value > 100.0f)
    {
        return -1.0; // Invalid duty cycle
    }
    return value;
 }

 /**
  * This function converts a string to a long.  It ensures that
  * the string is a valid long and that it is between 0 and 5000.
  * If the string is not a valid long or is out of range, it returns -1.
  */
 static long get_frequency_from_string(char *frequency)
 {
    if (frequency == NULL)
    {
        return -1; // Invalid frequency
    }

    char *endptr;
    errno = 0;

    long value = strtol(frequency, &endptr, 10);

    if (endptr == frequency ||     /* no conversion */
        *endptr != '\0' ||          /* extra characters */
        errno == ERANGE ||          /* overflow/underflow */
        value < 0 ||                /* negative frequency */
        value > 5000)               /* frequency too high */
    {
        return -1; // Invalid frequency
    }
    return value;
 }

 /****************************************************************************
  * Command Handlers 
  ****************************************************************************/
 void cli_red(char *duty_cycle)
 {
    float value = get_duty_cycle_from_string(duty_cycle);

    if (value < 0.0f) {
        task_console_printf("Invalid duty cycle value: %s\n", duty_cycle);
        return;
    }

     rgb_set_color(RGB_LED_RED, value);
 }

 void cli_green(char *duty_cycle)
 {
    float value = get_duty_cycle_from_string(duty_cycle);

    if (value < 0.0f) {
        task_console_printf("Invalid duty cycle value: %s\n", duty_cycle);
        return;
    }

     rgb_set_color(RGB_LED_GREEN, value);
 }

 void cli_blue(char *duty_cycle)
 {
    float value = get_duty_cycle_from_string(duty_cycle);

    if (value < 0.0f) {
        task_console_printf("Invalid duty cycle value: %s\n", duty_cycle);
        return;
    }

     rgb_set_color(RGB_LED_BLUE, value);
 }

 void cli_buzzer(char *frequency)
 {
    float value = get_duty_cycle_from_string(frequency);

    if (value < 0.0f) {
        task_console_printf("Invalid frequency value: %s\n", frequency);
        return;
    }

    buzzer_set_frequency(value);
 }

 void cli_sw1(void)
 {
    if (buttons_sw1_pressed()) {
        printf("SW1 is Pressed!");
    } else {
        printf("SW1 is NOT Pressed!");
    }
    
 }

 void cli_sw2(void)
 {
    if (buttons_sw2_pressed()) {
        printf("SW2 is Pressed!");
    } else {
        printf("SW2 is NOT Pressed!");
    }
 }

 void cli_sw3(void)
 {
    if (buttons_sw3_pressed()) {
        printf("SW3 is Pressed!");
    } else {
        printf("SW3 is NOT Pressed!");
    }
 }

 void cli_lcd(uint16_t x_pos, uint16_t y_pos, char* msg)
 {

    if (x_pos < 0) {
        task_console_printf("Invalid X position value: %s\n", x_pos);
        return;
    }

    if (y_pos < 0) {
        task_console_printf("Invalid Y position value: %s\n", y_pos);
        return;
    } 

    if (msg == NULL) {
        task_console_printf("Invalid message as it is null");
        return;
    } 

    lcd_draw_string(msg, x_pos, y_pos, 0xFFF0, 0x0000);

    
 }

 /****************************************************************************
 * Function to process a command string and call the appropriate handler
 ****************************************************************************/
bool cli_process_command(char *command)
{
    for (size_t i = 0; i < NUM_CLI_COMMANDS; i++)
    {
        size_t command_length = strlen(cli_commands[i].command);
        if (strncmp(command, cli_commands[i].command, command_length) == 0)
        {
            // Call the command handler with the arguments
            cli_commands[i].handler((char *)(command + command_length));
            return true;
        }
    }
    return false;
}


/****************************************************************************
 * Function to print the help message
 ****************************************************************************/
void cli_print_help(void)
{
    task_console_printf("Available commands:\n");
    for (size_t i = 0; i < NUM_CLI_COMMANDS; i++)
    {
        task_console_printf("\t%s", cli_commands[i].help);
    }
}
#endif /* ENABLE_FREERTOS_ECE353 */