#include "cli.h"

 #if defined(ENABLE_FREERTOS_ECE353)

 #include "task_console.h"
 #include "between.h"
 #include "rtos_tasks.h"

 /* Adjust to your LCD's resolution */
 #define LCD_WIDTH   320
 #define LCD_HEIGHT  240
 
 // Joystick macros
 #define ADC_MAX_VALUE        (65535.0f)
 #define ADC_VREF             (3.3f)
 #define JOYSTICK_TIMEOUT_MS  200

 // EEPROM macros
 #define EEPROM_TIMEOUT_MS   200
 #define EEPROM_MAX_ADDRESS  0xFFFF
 #define EEPROM_MAX_READ     256

 // IO Expander macros
 #define IOXP_TIMEOUT_MS  200
 #define IOXP_NUM_LEDS    7

 // Ambient Light Macros
 #define ALS_TIMEOUT_MS  200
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
 SemaphoreHandle_t LCD_Mutex;
 void cli_funds(char *args);
 void cli_bet(char *args);
 void cli_bank(char *args);
 void cli_card(char *args);

 /*HW03 CMD HANDLERS*/
 QueueHandle_t cli_response_queue = NULL;
 static bool queueCreated = false;
 //extern SemaphoreHandle_t i2c_mutex;

 // Joystick
 void cli_joystick_read(char *args);
 void cli_joystick_dir(char *args);
 void cli_joystick_disable(char *args);
 void cli_joystick_enable(char *args);

 // EEPROM
 void cli_eeprom_read(char *args);
 void cli_eeprom_write(char *args);
 void cli_eeprom_disable(char *args);
 void cli_eeprom_enable(char *args);

 // IO Expander
 void cli_ioxp_led_on(char *args);
 void cli_ioxp_led_off(char *args);
 void cli_ioxp_led_all_on(char *args);
 void cli_ioxp_led_all_off(char *args);
 void cli_ioxp_button(char *args);
 void cli_ioxp_disable(char *args);
 void cli_ioxp_enable(char *args);

 //Ambient Light
 void cli_als_read(char *args);
 void cli_als_sample(char *args);
 void cli_als_disable(char *args);
 void cli_als_enable(char *args);

 SemaphoreHandle_t LCD_Mutex = 0;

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
     {"joy read", "joy read\n", cli_joystick_read},
     {"joy dir", "joy dir <count>\n", cli_joystick_dir},
     {"joy disable", "joy disable\n", cli_joystick_disable},
     {"joy enable", "joy enable\n", cli_joystick_enable},
     {"eeprom read", "eeprom read <address> <length>\n", cli_eeprom_read},
     {"eeprom write", "eeprom write <data0> [data1] [data2] [data3]\n", cli_eeprom_write},
     {"eeprom disable", "eeprom disable\n", cli_eeprom_disable},
     {"eeprom enable", "eeprom enable\n", cli_eeprom_enable},
     {"ioxp led all on", "ioxp led all on\n", cli_ioxp_led_all_on},
     {"ioxp led all off", "ioxp led all off\n", cli_ioxp_led_all_off},
     {"ioxp led on", "ioxp led on <led>\n", cli_ioxp_led_on},
     {"ioxp led off", "ioxp led off <led>\n", cli_ioxp_led_off},
     {"ioxp button", "ioxp button\n", cli_ioxp_button},
     {"ioxp disable", "ioxp disable\n", cli_ioxp_disable},
     {"ioxp enable", "ioxp enable\n", cli_ioxp_enable},
     {"als read", "als read\n", cli_als_read},
     {"als sample", "als sample <count>\n", cli_als_sample},
     {"als disable", "als disable\n", cli_als_disable},
     {"als enable", "als enable\n", cli_als_enable},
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

 // Makes queue once
 static void makeQueue() {
    if (cli_response_queue == NULL) {
      cli_response_queue = xQueueCreate(1, sizeof(sensor_payload_t));
    }
    queueCreated = (cli_response_queue != NULL);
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
 * JOYSTICK
 ****************************************************************************/

 static const char *direction_to_string(joystick_direction_t d)
{
    switch (d)
    {
        case JOYSTICK_DIR_UP:         return "UP";
        case JOYSTICK_DIR_DOWN:       return "DOWN";
        case JOYSTICK_DIR_LEFT:       return "LEFT";
        case JOYSTICK_DIR_RIGHT:      return "RIGHT";
        case JOYSTICK_DIR_UP_LEFT:    return "UP-LEFT";
        case JOYSTICK_DIR_UP_RIGHT:   return "UP-RIGHT";
        case JOYSTICK_DIR_DOWN_LEFT:  return "DOWN-LEFT";
        case JOYSTICK_DIR_DOWN_RIGHT: return "DOWN-RIGHT";
        case JOYSTICK_DIR_CENTER:     return "CENTER";
        default:                      return "UNKNOWN";
    }
}

static long get_dir_count_from_string(char *frequency) {
    if (frequency == NULL) {
        return -1; // Invalid frequency
    }

    char *endptr;
    errno = 0;

    long value = strtol(frequency, &endptr, 10);

    if (endptr == frequency ||     /* no conversion */
        *endptr != '\0' ||          /* extra characters */
        errno == ERANGE) { 
        return -1; // Invalid frequency
    }
    return value;
}

 void cli_joystick_read(char *args) {
    if (!queueCreated) {
        makeQueue();
    }

    if (args == NULL) {
        task_console_printf("Usage: joy read | joy dir <count> | joy disable | joy enable\n");
        return;
    }

    sensor_payload_t request;
    sensor_payload_t response;
 
    float x_voltage;
    float y_voltage;

    request.type = PAYLOAD_TYPE_JOYSTICK;
    request.joystick.cmd = JOYSTICK_CMD_READ_POSITION;
    request.response_queue = cli_response_queue;

    vTaskDelay(pdMS_TO_TICKS(1000));

    xQueueReset(cli_response_queue);
 
    if (xQueueSend(xQueue_Joystick, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send joystick request\n\r");
        return;
    }
 
    if (xQueueReceive(cli_response_queue, &response, JOYSTICK_TIMEOUT_MS) != pdTRUE) {
        task_console_printf("Error: joystick disabled or not responding\n\r");
        return;
    }
 
    x_voltage = ADC_VREF * ((float)response.joystick.x / ADC_MAX_VALUE);
    y_voltage = ADC_VREF * ((float)response.joystick.y / ADC_MAX_VALUE);

    int x_whole = (int)x_voltage;
    int x_frac  = (int)((x_voltage - (float)x_whole) * 100.0f);
    int y_whole = (int)y_voltage;
    int y_frac  = (int)((y_voltage - (float)y_whole) * 100.0f);
 
    task_console_printf("X-Axis Voltage: %d.%02d V\n\r", x_whole, x_frac);
    task_console_printf("Y-Axis Voltage: %d.%02d V\n\r", y_whole, y_frac);
 }

 void cli_joystick_dir(char *args) {
    if (!queueCreated) {
        makeQueue();
    }

    if (args == NULL) {
        task_console_printf("Usage: joy read | joy dir <count> | joy disable | joy enable\n");
        return;
    }

    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_JOYSTICK;
    request.joystick.cmd = JOYSTICK_CMD_READ_DIRECTION;
    request.response_queue = cli_response_queue;

    long count = get_dir_count_from_string(args);

    if (count <= 0) {
        task_console_printf("ERROR: joy dir <count must be greater than 0> \n");
    }

    for (int i = 0; i < (int)count; i ++) {

        vTaskDelay(pdMS_TO_TICKS(500));

        xQueueReset(cli_response_queue);

        if (xQueueSend(xQueue_Joystick, &request, portMAX_DELAY) != pdTRUE) {
            task_console_printf("Error: failed to send joystick request\n\r");
            return;
        }
    
        if (xQueueReceive(cli_response_queue, &response, JOYSTICK_TIMEOUT_MS) != pdTRUE) {
            task_console_printf("Error: joystick disabled or not responding\n\r");
            return;
        }

        task_console_printf("Joystick Direction: %s\n\r",direction_to_string(response.joystick.direction));

    }

 }

 void cli_joystick_disable(char *args){ 
    if (!queueCreated) {
        makeQueue();
    }

    if (args == NULL) {
        task_console_printf("Usage: joy read | joy dir <count> | joy disable | joy enable\n");
        return;
    }

    sensor_payload_t request;

    request.type = PAYLOAD_TYPE_JOYSTICK;
    request.joystick.cmd = JOYSTICK_CMD_DISABLE;
    request.response_queue = cli_response_queue;

    if (xQueueSend(xQueue_Joystick, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send joystick request\n\r");
        return;
    }

    task_console_printf("Joystick Disabled!");

 }

 void cli_joystick_enable(char *args) {
    if (!queueCreated) {
        makeQueue();
    }

    if (args == NULL) {
        task_console_printf("Usage: joy read | joy dir <count> | joy disable | joy enable\n");
        return;
    }

    sensor_payload_t request;

    request.type = PAYLOAD_TYPE_JOYSTICK;
    request.joystick.cmd = JOYSTICK_CMD_ENABLE;
    request.response_queue = cli_response_queue;

    if (xQueueSend(xQueue_Joystick, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send joystick request\n\r");
        return;
    }

    task_console_printf("Joystick Enabled!");

 }

 /****************************************************************************
 * EEPROM
 ****************************************************************************/
 
 static bool parse_hex(char **p, unsigned long *val) {
    char *s = *p + strspn(*p, " ");

    if (s[0] != '0' || (s[1] != 'x' && s[1] != 'X')) {
        return false;
    }

    *val = strtoul(s, p, 16);
    return *p > s + 2;
 }

 static bool parse_eeprom_read_args(char *args, uint16_t *address, uint16_t *length) {
    unsigned long addr, len;

    if (args == NULL || !parse_hex(&args, &addr) || !parse_hex(&args, &len)) {
        return false;
    }

    if (args[strspn(args, " \r\n")] != '\0') {
        return false;
    }

    if (len == 0 || len > EEPROM_MAX_READ || addr + len - 1 > EEPROM_MAX_ADDRESS) {
        return false;
    }

    *address = (uint16_t)addr;
    *length  = (uint16_t)len;
    return true;
 }
 
 static bool parse_eeprom_write_args(char *args, uint16_t *address, uint8_t data[4], uint8_t *count) {
    unsigned long addr, byte;
    uint8_t n = 0;

    if (args == NULL || !parse_hex(&args, &addr) || addr > EEPROM_MAX_ADDRESS) {
        return false;
    }

    while (args[strspn(args, " \r\n")] != '\0') {
        if (n == 4 || !parse_hex(&args, &byte) || byte > 0xFF) {
            return false;
        }
        data[n++] = (uint8_t)byte;
    }

    if (n == 0 || addr + n - 1 > EEPROM_MAX_ADDRESS) {
        return false;
    }

    *address = (uint16_t)addr;
    *count   = n;
    return true;
 }


 void cli_eeprom_read(char *args) {
    if (!queueCreated) {
        makeQueue();
    }

    if (args == NULL) {
        task_console_printf("Usage:\n eeprom read <address> <length>\n");
        task_console_printf("eeprom write <address> <data0>\n");
        task_console_printf("eeprom write <address> <data0> <data1>\n");
        task_console_printf("eeprom write <address> <data0> <data1> <data2>\n");
        task_console_printf("eeprom write <address> <data0> <data1> <data2> <data3>\n");
        task_console_printf("eeprom disable\n");
        task_console_printf("eeprom enable\n");
        return;
    }

    uint16_t address, length;
    if (!parse_eeprom_read_args(args, &address, &length)) {
        task_console_printf("ERROR: EEPROM is either disabled or usage is wrong!\n");
        task_console_printf("Usage: eeprom read <address> <length>\n");
        return;
    }

    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_EEPROM;
    request.eeprom.cmd = EEPROM_CMD_READ_BYTE;
    request.response_queue = cli_response_queue;

    for (int i = 0; i < (int)length; i++) {
        vTaskDelay(pdMS_TO_TICKS(1000));

        request.eeprom.address = address;

        if (xQueueSend(xQueue_EEPROM, &request, portMAX_DELAY) != pdTRUE) {
            task_console_printf("Error: failed to send EEPROM request\n\r");
            return;
        }
    
        if (xQueueReceive(cli_response_queue, &response, portMAX_DELAY) != pdTRUE) {
            task_console_printf("Error: no valid EEPROM response received\n\r");
            return;
        }

        task_console_printf("Data Read at Address %x: %x\n", address, response.eeprom.value);

        address += 1;
    }
 
 }

 void cli_eeprom_write(char *args) {
    if (!queueCreated) {
        makeQueue();
    }

    if (args == NULL) {
        task_console_printf("Usage:\n eeprom read <address> <length>\n");
        task_console_printf("eeprom write <address> <data0>\n");
        task_console_printf("eeprom write <address> <data0> <data1>\n");
        task_console_printf("eeprom write <address> <data0> <data1> <data2>\n");
        task_console_printf("eeprom write <address> <data0> <data1> <data2> <data3>\n");
        task_console_printf("eeprom disable\n");
        task_console_printf("eeprom enable\n");
        return;
    }

    uint16_t address;
    uint8_t  data[4], count;

    if (!parse_eeprom_write_args(args, &address, data, &count)) {
        task_console_printf("ERROR: EEPROM is either disabled or usage is wrong!\n");
        task_console_printf("Usage: eeprom write <address> <data0> [data1] [data2] [data3]\n");
        return;
    }


    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_EEPROM;
    request.eeprom.cmd = EEPROM_CMD_WRITE_BYTE;
    request.response_queue = cli_response_queue;


    for (int i = 0; i < (int)count; i++) {
        vTaskDelay(pdMS_TO_TICKS(1000));

        request.eeprom.address = address;
        request.eeprom.value = data[i];

        if (xQueueSend(xQueue_EEPROM, &request, portMAX_DELAY) != pdTRUE) {
            task_console_printf("Error: failed to send EEPROM request\n\r");
            return;
        }
    
        if (xQueueReceive(cli_response_queue, &response, portMAX_DELAY) != pdTRUE) {
            task_console_printf("Error: no valid EEPROM response received\n\r");
            return;
        }

        task_console_printf("Data (%X) at address %X written!\n", data[i], address);

        address += 1;
    }

 }

 void cli_eeprom_disable(char *args){ 
    if (!queueCreated) {
        makeQueue();
    }

    if (args == NULL) {
        task_console_printf("Usage:\n eeprom read <address> <length>\n");
        task_console_printf("eeprom write <address> <data0>\n");
        task_console_printf("eeprom write <address> <data0> <data1>\n");
        task_console_printf("eeprom write <address> <data0> <data1> <data2>\n");
        task_console_printf("eeprom write <address> <data0> <data1> <data2> <data3>\n");
        task_console_printf("eeprom disable\n");
        task_console_printf("eeprom enable\n");
        return;
    }

    sensor_payload_t request;

    request.type = PAYLOAD_TYPE_EEPROM;
    request.eeprom.cmd = EEPROM_CMD_DISABLE;
    request.response_queue = cli_response_queue;

    if (xQueueSend(xQueue_EEPROM, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send EEPROM request\n\r");
        return;
    }

    task_console_printf("EEPROM Disabled!");

 }

 void cli_eeprom_enable(char *args) {
    if (!queueCreated) {
        makeQueue();
    }

    if (args == NULL) {
        task_console_printf("Usage:\n eeprom read <address> <length>\n");
        task_console_printf("eeprom write <address> <data0>\n");
        task_console_printf("eeprom write <address> <data0> <data1>\n");
        task_console_printf("eeprom write <address> <data0> <data1> <data2>\n");
        task_console_printf("eeprom write <address> <data0> <data1> <data2> <data3>\n");
        task_console_printf("eeprom disable\n");
        task_console_printf("eeprom enable\n");
        return;
    }

    sensor_payload_t request;

    request.type = PAYLOAD_TYPE_EEPROM;
    request.eeprom.cmd = EEPROM_CMD_ENABLE;
    request.response_queue = cli_response_queue;

    if (xQueueSend(xQueue_EEPROM, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send EEPROM request\n\r");
        return;
    }

    task_console_printf("EEPROM Enabled!");

 }

 /****************************************************************************
 * IO EXPANDER
 ****************************************************************************/
 void cli_ioxp_led_on(char *args) {
    if (!queueCreated) {
        makeQueue();
    }

    uint32_t led;

    if (!parse_amount(args, &led) || led >= IOXP_NUM_LEDS) {
        task_console_printf("Usage: ioxp led on <0-6>\n");
        return;
    }

    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_IOEXPANDER;
    request.io_expander.cmd = IO_EXPANDER_CMD_LED_ON;
    request.io_expander.value = (uint8_t)led;
    request.response_queue = cli_response_queue;

    xQueueReset(cli_response_queue);

    if (xQueueSend(xQueue_IO_Expander, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send IO Expander request\n\r");
        return;
    }

    if (xQueueReceive(cli_response_queue, &response, pdMS_TO_TICKS(IOXP_TIMEOUT_MS)) != pdTRUE) {
        task_console_printf("Error: IO Expander disabled or not responding\n\r");
        return;
    }

    task_console_printf("LED %u on\n", (unsigned int)led);
 }

 void cli_ioxp_led_off(char *args) {
    if (!queueCreated) {
        makeQueue();
    }

    uint32_t led;

    if (!parse_amount(args, &led) || led >= IOXP_NUM_LEDS) {
        task_console_printf("Usage: ioxp led off <0-6>\n");
        return;
    }

    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_IOEXPANDER;
    request.io_expander.cmd = IO_EXPANDER_CMD_LED_OFF;
    request.io_expander.value = (uint8_t)led;
    request.response_queue = cli_response_queue;

    xQueueReset(cli_response_queue);

    if (xQueueSend(xQueue_IO_Expander, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send IO Expander request\n\r");
        return;
    }

    if (xQueueReceive(cli_response_queue, &response, pdMS_TO_TICKS(IOXP_TIMEOUT_MS)) != pdTRUE) {
        task_console_printf("Error: IO Expander disabled or not responding\n\r");
        return;
    }

    task_console_printf("LED %u off\n", (unsigned int)led);
 }

 void cli_ioxp_led_all_on(char *args) {
    (void)args;

    if (!queueCreated) {
        makeQueue();
    }

    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_IOEXPANDER;
    request.io_expander.cmd = IO_EXPANDER_CMD_LED_ALL_ON;
    request.response_queue = cli_response_queue;

    xQueueReset(cli_response_queue);

    if (xQueueSend(xQueue_IO_Expander, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send IO Expander request\n\r");
        return;
    }

    if (xQueueReceive(cli_response_queue, &response, pdMS_TO_TICKS(IOXP_TIMEOUT_MS)) != pdTRUE) {
        task_console_printf("Error: IO Expander disabled or not responding\n\r");
        return;
    }

    task_console_printf("All LEDs on\n");
 }

 void cli_ioxp_led_all_off(char *args) {
    (void)args;

    if (!queueCreated) {
        makeQueue();
    }

    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_IOEXPANDER;
    request.io_expander.cmd = IO_EXPANDER_CMD_LED_ALL_OFF;
    request.response_queue = cli_response_queue;

    xQueueReset(cli_response_queue);

    if (xQueueSend(xQueue_IO_Expander, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send IO Expander request\n\r");
        return;
    }

    if (xQueueReceive(cli_response_queue, &response, pdMS_TO_TICKS(IOXP_TIMEOUT_MS)) != pdTRUE) {
        task_console_printf("Error: IO Expander disabled or not responding\n\r");
        return;
    }

    task_console_printf("All LEDs off\n");
 }

 void cli_ioxp_button(char *args) {
    (void)args;

    if (!queueCreated) {
        makeQueue();
    }

    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_IOEXPANDER;
    request.io_expander.cmd = IO_EXPANDER_CMD_BUTTON_STATUS;
    request.response_queue = cli_response_queue;

    xQueueReset(cli_response_queue);

    if (xQueueSend(xQueue_IO_Expander, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send IO Expander request\n\r");
        return;
    }

    if (xQueueReceive(cli_response_queue, &response, pdMS_TO_TICKS(IOXP_TIMEOUT_MS)) != pdTRUE) {
        task_console_printf("Error: IO Expander disabled or not responding\n\r");
        return;
    }

    if (response.io_expander.value) {
        task_console_printf("Button is PRESSED\n");
    } else {
        task_console_printf("Button is NOT pressed\n");
    }
 }

 void cli_ioxp_disable(char *args) {
    (void)args;

    if (!queueCreated) {
        makeQueue();
    }

    sensor_payload_t request;

    request.type = PAYLOAD_TYPE_IOEXPANDER;
    request.io_expander.cmd = IO_EXPANDER_CMD_DISABLE;
    request.response_queue = cli_response_queue;

    if (xQueueSend(xQueue_IO_Expander, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send IO Expander request\n\r");
        return;
    }

    task_console_printf("IO Expander Disabled!\n");
 }

 void cli_ioxp_enable(char *args) {
    (void)args;

    if (!queueCreated) {
        makeQueue();
    }

    sensor_payload_t request;

    request.type = PAYLOAD_TYPE_IOEXPANDER;
    request.io_expander.cmd = IO_EXPANDER_CMD_ENABLE;
    request.response_queue = cli_response_queue;

    if (xQueueSend(xQueue_IO_Expander, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send IO Expander request\n\r");
        return;
    }

    task_console_printf("IO Expander Enabled!\n");
 }
 
 /****************************************************************************
 * AMBIENT LIGHT
 ****************************************************************************/
 void cli_als_read(char *args) {
    (void)args;

    if (!queueCreated) {
        makeQueue();
    }

    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_AMBIENT_LIGHT;
    request.amb_light.cmd = AMBIENT_LIGHT_CMD_READ;
    request.response_queue = cli_response_queue;

    xQueueReset(cli_response_queue);

    if (xQueueSend(xQueue_Ambient_Light, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send ambient light request\n\r");
        return;
    }

    if (xQueueReceive(cli_response_queue, &response, pdMS_TO_TICKS(ALS_TIMEOUT_MS)) != pdTRUE) {
        task_console_printf("Error: ambient light sensor disabled or not responding\n\r");
        return;
    }

    if (response.type != PAYLOAD_TYPE_AMBIENT_LIGHT) {
        task_console_printf("Error: ambient light read failed\n\r");
        return;
    }

    task_console_printf("Channel 1: %u\n\r", (unsigned int)response.amb_light.value);
 }

 void cli_als_sample(char *args) {
    if (!queueCreated) {
        makeQueue();
    }

    uint32_t count;

    if (!parse_amount(args, &count) || count == 0) {
        task_console_printf("Usage: als sample <count>\n");
        return;
    }

    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_AMBIENT_LIGHT;
    request.amb_light.cmd = AMBIENT_LIGHT_CMD_SAMPLE;
    request.response_queue = cli_response_queue;

    for (uint32_t i = 0; i < count; i++) {
        vTaskDelay(pdMS_TO_TICKS(500));

        xQueueReset(cli_response_queue);

        if (xQueueSend(xQueue_Ambient_Light, &request, portMAX_DELAY) != pdTRUE) {
            task_console_printf("Error: failed to send ambient light request\n\r");
            return;
        }

        if (xQueueReceive(cli_response_queue, &response, pdMS_TO_TICKS(ALS_TIMEOUT_MS)) != pdTRUE) {
            task_console_printf("Error: ambient light sensor disabled or not responding\n\r");
            return;
        }

        if (response.type != PAYLOAD_TYPE_AMBIENT_LIGHT) {
            task_console_printf("Error: ambient light read failed\n\r");
            return;
        }

        task_console_printf("Sample %u: %u\n\r", (unsigned int)(i + 1), (unsigned int)response.amb_light.value);
    }
 }

 void cli_als_disable(char *args) {
    (void)args;

    if (!queueCreated) {
        makeQueue();
    }

    sensor_payload_t request;

    request.type = PAYLOAD_TYPE_AMBIENT_LIGHT;
    request.amb_light.cmd = AMBIENT_LIGHT_CMD_DISABLE;
    request.response_queue = cli_response_queue;

    if (xQueueSend(xQueue_Ambient_Light, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send ambient light request\n\r");
        return;
    }

    task_console_printf("Ambient Light Disabled!\n");
 }

 void cli_als_enable(char *args) {
    (void)args;

    if (!queueCreated) {
        makeQueue();
    }

    sensor_payload_t request;

    request.type = PAYLOAD_TYPE_AMBIENT_LIGHT;
    request.amb_light.cmd = AMBIENT_LIGHT_CMD_ENABLE;
    request.response_queue = cli_response_queue;

    if (xQueueSend(xQueue_Ambient_Light, &request, portMAX_DELAY) != pdTRUE) {
        task_console_printf("Error: failed to send ambient light request\n\r");
        return;
    }

    task_console_printf("Ambient Light Enabled!\n");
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