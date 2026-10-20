#include "cli.h"

 #if defined(ENABLE_FREERTOS_ECE353)

 #include "task_console.h"
 #include "between.h"

 /* Adjust to your LCD's resolution */
 #define LCD_WIDTH   320
 #define LCD_HEIGHT  240

 /****************************************************************************
  * Define the command handlers for each CLI command 
  ****************************************************************************/
 void cli_red(char *duty_cycle);
 void cli_green(char *duty_cycle);
 void cli_blue(char *duty_cycle);
 void cli_buzzer(char *frequency);
 void cli_sw1(char *arg);
 void cli_sw2(char *arg);
 void cli_sw3(char *arg);
 void cli_lcd(uint16_t x_pos, uint16_t y_pos, char *msg);
 void cli_lcd_command(char *args);

 // HW02 command handlers
 void cli_funds(char *args);
 void cli_bet(char *args);
 void cli_bank(char *args);
 void cli_card(char *args);

 extern SemaphoreHandle_t LCD_Mutex;

 /****************************************************************************
  * Array of CLI commands
  ****************************************************************************/
 static cli_command_t cli_commands[] = {
     {"RED", "RED <0-100>\n", cli_red},
     {"GREEN", "GREEN <0-100>\n", cli_green},
     {"BLUE", "BLUE <0-100>\n", cli_blue},
     {"BUZZER", "BUZZER <0-5000>\n", cli_buzzer},
     {"SW1", "SW1\n", cli_sw1},
     {"SW2", "SW2\n", cli_sw2},
     {"SW3", "SW3\n", cli_sw3},
     {"LCD", "LCD <x> <y> <message>\n", cli_lcd_command},
     {"FUNDS", "FUNDS <amount>\n", cli_funds},
     {"BET", "BET <amount>\n", cli_bet},
     {"BANK", "BANK <amount>\n", cli_bank},
     {"CARD", "CARD <rank> <suit> <position>\n", cli_card},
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
    if (duty_cycle == NULL) {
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
        value > 100.0f) {
        return -1.0; // Invalid duty cycle
    }
    return value;
 }

 /**
  * This function converts a string to a long.  It ensures that
  * the string is a valid long and that it is between 0 and 5000.
  * If the string is not a valid long or is out of range, it returns -1.
  */
 static long get_frequency_from_string(char *frequency) {
    if (frequency == NULL) {
        return -1; // Invalid frequency
    }

    char *endptr;
    errno = 0;

    long value = strtol(frequency, &endptr, 10);

    if (endptr == frequency ||     /* no conversion */
        *endptr != '\0' ||          /* extra characters */
        errno == ERANGE ||          /* overflow/underflow */
        value < 0 ||                /* negative frequency */
        value > 5000) {             /* frequency too high */
        return -1; // Invalid frequency
    }
    return value;
 }

 /* Helper method that parses a non-negative integer from <amount> in the
    command line. Returns false if invalid. */
 static bool parse_amount(char *args, uint32_t *amount) {
    if (args == NULL) {
        return false;
    }

    while (*args == ' ') {
        args++;
    }

    if (*args == '\0' || *args == '-') {
        return false;
    }

    char *endptr;
    errno = 0;
    unsigned long value = strtoul(args, &endptr, 10);

    if (endptr == args || *endptr != '\0' || errno == ERANGE || value > UINT32_MAX) {
        return false;
    }

    *amount = (uint32_t)value;
    return true;
 }

 /****************************************************************************
  * Command Handlers 
  ****************************************************************************/
 void cli_red(char *duty_cycle) {
    float value = get_duty_cycle_from_string(duty_cycle);

    if (value < 0.0f) {
        task_console_printf("Invalid duty cycle value: %s\n", duty_cycle);
        return;
    }

     rgb_set_color(RGB_LED_RED, value);
 }

 void cli_green(char *duty_cycle) {
    float value = get_duty_cycle_from_string(duty_cycle);

    if (value < 0.0f) {
        task_console_printf("Invalid duty cycle value: %s\n", duty_cycle);
        return;
    }

     rgb_set_color(RGB_LED_GREEN, value);
 }

 void cli_blue(char *duty_cycle) {
    float value = get_duty_cycle_from_string(duty_cycle);

    if (value < 0.0f) {
        task_console_printf("Invalid duty cycle value: %s\n", duty_cycle);
        return;
    }

     rgb_set_color(RGB_LED_BLUE, value);
 }

 void cli_buzzer(char *frequency) {
    long value = get_frequency_from_string(frequency);

    if (value < 0) {
        task_console_printf("Invalid frequency value: %s\n", frequency);
        return;
    }

    if (value == 0) {
        buzzer_off();
        return;
    }

    if (!buzzer_set_frequency(value)) {
        task_console_printf("Failed to set buzzer frequency\n");
        return;
    }

    buzzer_on();
 }

 void cli_sw1(char *arg) {
    (void)arg;

    if (buttons_sw1_pressed()) {
        task_console_printf("SW1 is Pressed!\n");
    } else {
        task_console_printf("SW1 is NOT Pressed!\n");
    }
 }

 void cli_sw2(char *arg) {
    (void)arg;

    if (buttons_sw2_pressed()) {
        task_console_printf("SW2 is Pressed!\n");
    } else {
        task_console_printf("SW2 is NOT Pressed!\n");
    }
 }

 void cli_sw3(char *arg) {
    (void)arg;

    if (buttons_sw3_pressed()) {
        task_console_printf("SW3 is Pressed!\n");
    } else {
        task_console_printf("SW3 is NOT Pressed!\n");
    }
 }
 

 void cli_lcd(uint16_t x_pos, uint16_t y_pos, char *msg) {
    
    if (x_pos >= LCD_WIDTH) {
        task_console_printf("Invalid X position value: %u\n", (unsigned int)x_pos);
        return;
    }

    if (y_pos >= LCD_HEIGHT) {
        task_console_printf("Invalid Y position value: %u\n", (unsigned int)y_pos);
        return;
    }

    if (msg == NULL || *msg == '\0') {
        task_console_printf("Invalid message as it is empty\n");
        return;
    }

    xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
    lcd_draw_string(msg, x_pos, y_pos, 0xFFF0, 0x0000);
    xSemaphoreGive(LCD_Mutex);
 }

 /* Adapter used by the command table: parses " <x> <y> <message>" and
  * calls cli_lcd() with the three separate parameters.
  */
 void cli_lcd_command(char *args)
 {
    if (args == NULL) {
        task_console_printf("Usage: LCD <x> <y> <message>\n");
        return;
    }

    char *endptr;

    long x = strtol(args, &endptr, 10);
    if (endptr == args || x < 0 || x > UINT16_MAX) {
        task_console_printf("Invalid X position\n");
        return;
    }

    char *y_start = endptr;
    long y = strtol(y_start, &endptr, 10);
    if (endptr == y_start || y < 0 || y > UINT16_MAX) {
        task_console_printf("Invalid Y position\n");
        return;
    }

    char *msg = endptr;
    while (*msg == ' ') {
        msg++;
    }

    cli_lcd((uint16_t)x, (uint16_t)y, msg);
 }

 void cli_funds(char *args) {
    uint32_t amount;

    if (!parse_amount(args, &amount)) {
        task_console_printf("Usage: FUNDS <amount>\n");
        return;
    }

    xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
    between_render_player_funds(amount, LCD_COLOR_WHITE, LCD_COLOR_BLACK);
    xSemaphoreGive(LCD_Mutex);
 }

 void cli_bet(char *args) {
    uint32_t amount;

    if (!parse_amount(args, &amount)) {
        task_console_printf("Usage: BET <amount>\n");
        return;
    }

    xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
    between_render_player_bet(amount, LCD_COLOR_WHITE, LCD_COLOR_BLACK);
    xSemaphoreGive(LCD_Mutex);
 }

 void cli_bank(char *args) {
    uint32_t amount;

    if (!parse_amount(args, &amount)) {
        task_console_printf("Usage: BANK <amount>\n");
        return;
    }

    xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
    between_render_bank_funds(amount, LCD_COLOR_YELLOW, LCD_COLOR_BLACK);
    xSemaphoreGive(LCD_Mutex);
 }

 void cli_card(char *args) {
    if (args == NULL) {
        task_console_printf("Usage: CARD <rank> <suit> <position>\n");
        return;
    }

    char *p = args;
    card_t card;
    between_card_location_t location;

    /* Rank */
    while (*p == ' ') {
        p++;
    }

    if (p[0] == '1' && p[1] == '0') {
        card.rank = CARD_RANK_10;
        p += 2;
    } else if (p[0] == '2') {
        card.rank = CARD_RANK_2;
        p++;
    } else if (p[0] == '3') {
        card.rank = CARD_RANK_3;
        p++;
    } else if (p[0] == '4') {
        card.rank = CARD_RANK_4;
        p++;
    } else if (p[0] == '5') {
        card.rank = CARD_RANK_5;
        p++;
    } else if (p[0] == '6') {
        card.rank = CARD_RANK_6;
        p++;
    } else if (p[0] == '7') {
        card.rank = CARD_RANK_7;
        p++;
    } else if (p[0] == '8') {
        card.rank = CARD_RANK_8;
        p++;
    } else if (p[0] == '9') {
        card.rank = CARD_RANK_9;
        p++;
    } else if (p[0] == 'J') {
        card.rank = CARD_RANK_J;
        p++;
    } else if (p[0] == 'Q') {
        card.rank = CARD_RANK_Q;
        p++;
    } else if (p[0] == 'K') {
        card.rank = CARD_RANK_K;
        p++;
    } else if (p[0] == 'A') {
        card.rank = CARD_RANK_A;
        p++;
    } else {
        task_console_printf("Invalid rank\n");
        return;
    }

    /* Suit */
    while (*p == ' ') {
        p++;
    }

    if (*p == 'H') {
        card.suit = CARD_SUIT_HEART;
    } else if (*p == 'D') {
        card.suit = CARD_SUIT_DIAMOND;
    } else if (*p == 'C') {
        card.suit = CARD_SUIT_CLUB;
    } else if (*p == 'S') {
        card.suit = CARD_SUIT_SPADE;
    } else {
        task_console_printf("Invalid suit\n");
        return;
    }
    p++;

    /* Position */
    while (*p == ' ') {
        p++;
    }

    if (*p == 'L') {
        location = BETWEEN_CARD_LOCATION_LEFT;
    } else if (*p == 'C') {
        location = BETWEEN_CARD_LOCATION_CENTER;
    } else if (*p == 'R') {
        location = BETWEEN_CARD_LOCATION_RIGHT;
    } else {
        task_console_printf("Invalid position\n");
        return;
    }

    card.hidden = false;
    card.card_bcolor = LCD_COLOR_WHITE;
    card.border_color = LCD_COLOR_BLUE;

    xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
    between_render_card(&card, location);
    xSemaphoreGive(LCD_Mutex);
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
#endif