/**
 * @file Homework 04
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-10-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 4) && (LESSON_TYPE == HOMEWORK)
#include <stdio.h>
#include <string.h>
#include "bsp.h"
#include "platform.h"
#include "freertos_support.h"
#include "rtos_events.h"
#include "between.h"

#include "rtos_common.h"
#include "rtos_tasks.h"

#define TASK_STACK_SIZE             (5*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY               (tskIDLE_PRIORITY + 1)

#define HW01_STARTING_PLAYER_FUNDS  BETWEEN_PLAYER_STARTING_FUNDS
#define HW01_STARTING_BANK_FUNDS    BETWEEN_BANK_STARTING_FUNDS
#define HW01_STARTING_BET           BETWEEN_MIN_BET

#define BET_STEP                    50

/* Where the round result text is drawn (right side, above the cards). Tune if needed. */
#define RESULT_COORD_X              200
#define RESULT_COORD_Y              60
#define PROMPT_COORD_X              200
#define PROMPT_COORD_Y              90

/* Ambient light brightness mode */
#define ALS_COVERED_MAX             50      /* reading below this = sensor covered (tune) */
#define ALS_FAR_MIN                 2000    /* reading at/above this = full brightness (tune) */
#define ALS_COVER_TIME_MS           2000
#define ALS_POLL_MS                 100
#define BRIGHTNESS_MIN_PCT          10

/* EEPROM save data */
#define EEPROM_TIMEOUT_MS           200
#define SAVE_SIGNATURE              0xA5C3  /* marks the EEPROM contents as a valid save */

/**
 * @brief State machine for the system control task.
 */
typedef enum {
    STATE_INIT = 0,
    STATE_STARTUP_MENU,
    STATE_LOAD_EEPROM_DATA,
    STATE_DEAL_CARDS,
    STATE_WAIT_FOR_BET,
    STATE_DEAL_USER_CARD,
    STATE_SHOW_RESULT,
    STATE_GAME_OVER
} system_control_state_t;

/*
 * Example structure used to store persistent game data.
 * You will need to add additional fields to this structure
 * to store the data that you need to persist between power cycles.
 */
typedef struct
{
    uint32_t signature;
} game_save_data_t;

/******************************************************************************
 * Global variables
 ******************************************************************************/
static char     LESSON_NAME[] = "Fall 2026 - HW04 - Between - The Whole Shabang!";
cyhal_trng_t    trng_obj;

/* MUTEXES */
extern SemaphoreHandle_t LCD_Mutex;     /* created here, used by the LCD gatekeeper and the CLI */
SemaphoreHandle_t i2c_mutex = NULL;
SemaphoreHandle_t spi_mutex = NULL;

/* Queue the system control task uses to get replies from the gatekeepers */
static QueueHandle_t response_queue = NULL;

/* Game state */
static uint32_t player_funds = HW01_STARTING_PLAYER_FUNDS;
static uint32_t player_bet   = HW01_STARTING_BET;
static uint32_t bank_funds   = HW01_STARTING_BANK_FUNDS;

/* Indexes into sequence_suits / sequence_ranks. rank1 < rank2 always. */
static int suit1 = 0;
static int suit2 = 0;
static int rank1 = 0;
static int rank2 = 0;
static int suit3 = 0;
static int rank3 = 0;

static const card_suit_t sequence_suits[4] =
{
    CARD_SUIT_CLUB, CARD_SUIT_SPADE, CARD_SUIT_HEART, CARD_SUIT_DIAMOND
};

static const card_rank_t sequence_ranks[13] =
{
    CARD_RANK_2, CARD_RANK_3, CARD_RANK_4, CARD_RANK_5, CARD_RANK_6,
    CARD_RANK_7, CARD_RANK_8, CARD_RANK_9, CARD_RANK_10, CARD_RANK_J,
    CARD_RANK_Q, CARD_RANK_K, CARD_RANK_A
};

/*
 * Values that get saved to the EEPROM. Each value is stored as 2 bytes
 * (low byte first) right after a 2 byte signature.
 *
 *  [0] game_state   (0 = dealing, 1 = waiting for bet, 2 = result shown, 3 = game over)
 *  [1] player_bet
 *  [2] player_funds
 *  [3] bank_funds
 *  [4] suit1   [5] rank1   [6] suit2   [7] rank2
 *  [8] suit3   [9] rank3
 */
int eeprom_storage[10] = {};
int game_state = 0;

/******************************************************************************
 * Function prototypes
 ******************************************************************************/
static void hw_init(void);
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_init_event_groups(void);

static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);

static void system_control_task(void *arg);

/* LCD gatekeeper requests */
static void gk_lcd_send(sensor_payload_t *request);
static void gk_lcd_clear(void);
static void gk_lcd_text(const char *text, uint16_t x, uint16_t y, uint16_t fcolor, uint16_t bcolor);
static void gk_lcd_card(card_suit_t suit, card_rank_t rank, between_card_location_t location);
static void gk_lcd_start_screen(void);
static void gk_lcd_brightness(uint8_t pct);
static void gk_draw_funds(void);
static void gk_draw_bet(void);
static void gk_draw_bank(void);

static void deal_two_cards(void);
static void redraw_game_screen(void);
static bool player_won(void);
static void show_result(void);
static bool als_read(uint16_t *value);
static void brightness_adjust(void);

static bool save_write_byte(uint16_t address, uint8_t value);
static bool save_read_byte(uint16_t address, uint8_t *value);
static void store_data(void);
static void write_data(int count);
static bool read_data(int count);
static bool saved_cards_valid(bool include_third);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void  application_start(void)
{
    platform_print_banner(LESSON_NAME);

    /* Initialize hardware */
    hw_init();

    rtos_init_queues();
    rtos_init_mutexes();
    rtos_init_event_groups();

    rtos_register_gatekeeper_tasks();
    rtos_register_application_tasks();

    /* Create the tasks */
    vTaskStartScheduler();

    while(1)
    {
            /* The scheduler should never return, but if it does, loop indefinitely */
    };
}

/******************************************************************************
 * The initialization of the hardware is done in this function.
 ******************************************************************************/
static void hw_init(void)
{
    /* Enable the random number generator */
    cyhal_trng_init(&trng_obj);

    hw_init_buttons();
    hw_init_lcd();
}

/******************************************************************************
 * Any Non-Gatekeeper RTOS Queues should be initialized in this function.
 ******************************************************************************/
static void rtos_init_queues(void)
{
    response_queue = xQueueCreate(1, sizeof(sensor_payload_t));
    if (response_queue == NULL) {
        while (1);
    }
}

/******************************************************************************
 * ALL RTOS Mutexes should be initialized in this function.
 ******************************************************************************/
static void rtos_init_mutexes(void)
{
    LCD_Mutex = xSemaphoreCreateMutex();
    if (LCD_Mutex == NULL) {
        while (1);
    }

    i2c_mutex = xSemaphoreCreateMutex();
    if (i2c_mutex == NULL)
    {
        /* The mutex was not created successfully.  Loop indefinitely */
        while (1);
    }

    spi_mutex = xSemaphoreCreateMutex();
    if (spi_mutex == NULL)
    {
        /* The mutex was not created successfully.  Loop indefinitely */
        while (1);
    }
}

/******************************************************************************
 * The initialization of RTOS Event Groups is done in this function.
 ******************************************************************************/
static void rtos_init_event_groups(void)
{
    rtos_events_init();
}

/******************************************************************************
 * The registration of Gatekeeper tasks is done in this function.
 ******************************************************************************/
static void rtos_register_gatekeeper_tasks(void)
{
    register_task_console();
    register_task_buttons();
    register_task_lcd();
    register_task_ambient_light(i2c_mutex);
    register_task_joystick();
    register_task_eeprom(spi_mutex);
}

/******************************************************************************
 * The registration Application Tasks is done in this function.
 ******************************************************************************/
static void rtos_register_application_tasks(void)
{
    xTaskCreate(
        system_control_task,
        "System Control Task",
        TASK_STACK_SIZE,
        NULL,
        TASK_PRIORITY,
        NULL
    );
}

#define SYSTEM_EVENT_MASK (RTOS_EVENT_SW1_PRESSED | RTOS_EVENT_SW2_PRESSED | RTOS_EVENT_SW3_PRESSED | RTOS_EVENT_AMBIENT_LIGHT_STATUS)

/******************************************************************************
 * System control task: state machine for the game.
 *
 * Each state waits for input only where it needs it, so a state change never
 * needs an extra button press and no state spins without blocking.
 * This task never touches the LCD, EEPROM or ambient light sensor directly.
 * It only sends requests to their gatekeeper tasks.
 ******************************************************************************/
static void system_control_task(void *arg)
{
    (void)arg;

    system_control_state_t state = STATE_INIT;
    EventBits_t event_bits;

    while(1)
    {
        switch(state)
        {
            case STATE_INIT:
                gk_lcd_start_screen();

                vTaskDelay(pdMS_TO_TICKS(1000));

                gk_lcd_clear();
                gk_lcd_text("SW1: New Game",
                     BETWEEN_PLAYER_FUNDS_STRING_COORD_X,
                     BETWEEN_PLAYER_FUNDS_COORD_Y + 50,
                     LCD_COLOR_WHITE, LCD_COLOR_BLACK);
                gk_lcd_text("SW2: Continue Game",
                     BETWEEN_PLAYER_FUNDS_STRING_COORD_X,
                     BETWEEN_PLAYER_FUNDS_COORD_Y + 90,
                     LCD_COLOR_WHITE, LCD_COLOR_BLACK);

                /* Drop any presses that happened during the splash screen */
                xEventGroupClearBits(RTOS_EventGroup, SYSTEM_EVENT_MASK);

                /* Block until SW1 or SW2 is pressed (no spinning) */
                event_bits = xEventGroupWaitBits(RTOS_EventGroup,
                                                 RTOS_EVENT_SW1_PRESSED | RTOS_EVENT_SW2_PRESSED,
                                                 pdTRUE,
                                                 pdFALSE,
                                                 portMAX_DELAY);

                if (event_bits & RTOS_EVENT_SW1_PRESSED) {
                    state = STATE_STARTUP_MENU;
                } else {
                    state = STATE_LOAD_EEPROM_DATA;
                }
                break;

            case STATE_STARTUP_MENU:
                /* New game: reset the game data */
                player_funds = HW01_STARTING_PLAYER_FUNDS;
                bank_funds   = HW01_STARTING_BANK_FUNDS;
                player_bet   = HW01_STARTING_BET;

                state = STATE_DEAL_CARDS;
                break;

            case STATE_LOAD_EEPROM_DATA: {
                int count;

                /* If anything below fails, there is no usable save, so start a new game */
                state = STATE_STARTUP_MENU;

                if (!read_data(1) || eeprom_storage[0] < 0 || eeprom_storage[0] > 3) {
                    break;
                }

                game_state = eeprom_storage[0];

                if (game_state == 3) {
                    state = STATE_GAME_OVER;
                    break;
                }

                if (game_state == 0) {
                    count = 4;
                } else if (game_state == 1) {
                    count = 8;
                } else {
                    count = 10;
                }

                if (!read_data(count)) {
                    break;
                }

                player_bet   = (uint32_t)eeprom_storage[1];
                player_funds = (uint32_t)eeprom_storage[2];
                bank_funds   = (uint32_t)eeprom_storage[3];

                if (game_state >= 1) {
                    suit1 = eeprom_storage[4];
                    rank1 = eeprom_storage[5];
                    suit2 = eeprom_storage[6];
                    rank2 = eeprom_storage[7];
                }

                if (game_state == 2) {
                    suit3 = eeprom_storage[8];
                    rank3 = eeprom_storage[9];
                }

                if (game_state >= 1 && !saved_cards_valid(game_state == 2)) {
                    break;
                }

                if (game_state == 0) {
                    /* Round hadn't started: deal a fresh one with the saved funds */
                    state = STATE_DEAL_CARDS;
                } else if (game_state == 1) {
                    /* Same two cards, back to betting */
                    redraw_game_screen();
                    state = STATE_WAIT_FOR_BET;
                } else {
                    /* Show the saved round and its result again */
                    redraw_game_screen();
                    show_result();
                    state = STATE_SHOW_RESULT;
                }
                break;
            }

            case STATE_DEAL_CARDS:
                /* Keep the bet legal for the current funds */
                game_state = 0;
                if (player_bet > player_funds) {
                    player_bet = player_funds;
                }
                if (player_bet > bank_funds) {
                    player_bet = bank_funds;
                }
                if (player_bet < BET_STEP) {
                    player_bet = BET_STEP;
                }

                store_data();

                deal_two_cards();
                redraw_game_screen();

                state = STATE_WAIT_FOR_BET;
                break;

            case STATE_WAIT_FOR_BET: {
                bool done = false;
                bool covering = false;
                TickType_t covered_since = 0;
                uint16_t light;

                game_state = 1;
                store_data();

                xEventGroupClearBits(RTOS_EventGroup, SYSTEM_EVENT_MASK);

                while (!done) {
                    EventBits_t bet_bits = xEventGroupWaitBits(RTOS_EventGroup,
                                                RTOS_EVENT_SW1_PRESSED | RTOS_EVENT_SW2_PRESSED | RTOS_EVENT_SW3_PRESSED,
                                                pdTRUE,
                                                pdFALSE,
                                                pdMS_TO_TICKS(ALS_POLL_MS));

                    /* Timeout with no button press: check the light sensor */
                    if (bet_bits == 0) {
                        if (als_read(&light) && light < ALS_COVERED_MAX) {
                            if (!covering) {
                                covering = true;
                                covered_since = xTaskGetTickCount();
                            } else if ((xTaskGetTickCount() - covered_since) >= pdMS_TO_TICKS(ALS_COVER_TIME_MS)) {
                                covering = false;
                                brightness_adjust();
                                xEventGroupClearBits(RTOS_EventGroup, SYSTEM_EVENT_MASK);
                            }
                        } else {
                            covering = false;
                        }
                        continue;
                    }

                    if (bet_bits & RTOS_EVENT_SW1_PRESSED) {
                        if ((player_bet + BET_STEP <= player_funds) &&
                            (player_bet + BET_STEP <= bank_funds)) {
                            player_bet += BET_STEP;
                        }
                    }

                    if (bet_bits & RTOS_EVENT_SW2_PRESSED) {
                        if (player_bet > BET_STEP) {
                            player_bet -= BET_STEP;
                        }
                    }

                    if (bet_bits & (RTOS_EVENT_SW1_PRESSED | RTOS_EVENT_SW2_PRESSED)) {
                        gk_draw_bet();
                    }

                    if (bet_bits & RTOS_EVENT_SW3_PRESSED) {
                        done = true;
                    }
                }

                state = STATE_DEAL_USER_CARD;
                break;
            }

            case STATE_DEAL_USER_CARD:
                suit3 = cyhal_trng_generate(&trng_obj) % 4;
                rank3 = cyhal_trng_generate(&trng_obj) % 13;

                /* Apply the bet to the funds, then draw the third card and the result */
                if (player_won()) {
                    player_funds += player_bet;
                    bank_funds   -= player_bet;
                } else {
                    player_funds -= player_bet;
                    bank_funds   += player_bet;
                }

                show_result();

                state = STATE_SHOW_RESULT;
                break;

            case STATE_SHOW_RESULT:
                xEventGroupClearBits(RTOS_EventGroup, SYSTEM_EVENT_MASK);

                game_state = 2;
                store_data();

                xEventGroupWaitBits(RTOS_EventGroup,
                                    RTOS_EVENT_SW1_PRESSED,
                                    pdTRUE,
                                    pdFALSE,
                                    portMAX_DELAY);

                if ((player_funds < BET_STEP) || (bank_funds < BET_STEP)) {
                    state = STATE_GAME_OVER;
                } else {
                    state = STATE_DEAL_CARDS;
                }
                break;

            case STATE_GAME_OVER:
                game_state = 3;
                store_data();

                gk_lcd_clear();
                gk_lcd_text("GAME OVER",
                     BETWEEN_PLAYER_FUNDS_STRING_COORD_X,
                     BETWEEN_PLAYER_FUNDS_COORD_Y + 50,
                     LCD_COLOR_RED, LCD_COLOR_BLACK);

                vTaskDelay(pdMS_TO_TICKS(2000));

                gk_lcd_clear();
                gk_lcd_text("SW1: New Game?",
                     BETWEEN_PLAYER_FUNDS_STRING_COORD_X,
                     BETWEEN_PLAYER_FUNDS_COORD_Y + 50,
                     LCD_COLOR_WHITE, LCD_COLOR_BLACK);

                xEventGroupClearBits(RTOS_EventGroup, SYSTEM_EVENT_MASK);

                xEventGroupWaitBits(RTOS_EventGroup,
                                    RTOS_EVENT_SW1_PRESSED,
                                    pdTRUE,
                                    pdFALSE,
                                    portMAX_DELAY);

                state = STATE_STARTUP_MENU;
                break;

            default:
                /* This should never happen */
                configASSERT(0);
        }
    }
}

/******************************************************************************
 * LCD gatekeeper requests. Each one fills in a payload and sends it to the
 * LCD gatekeeper queue. Drawing happens in task_lcd, in the order requested.
 ******************************************************************************/
static void gk_lcd_send(sensor_payload_t *request)
{
    request->type = PAYLOAD_TYPE_LCD;
    request->response_queue = NULL;

    xQueueSend(xQueue_LCD, request, portMAX_DELAY);
}

static void gk_lcd_clear(void)
{
    sensor_payload_t request;

    request.lcd.cmd = LCD_CMD_CLEAR_SCREEN;
    request.lcd.bcolor = LCD_COLOR_BLACK;

    gk_lcd_send(&request);
}

static void gk_lcd_text(const char *text, uint16_t x, uint16_t y, uint16_t fcolor, uint16_t bcolor)
{
    sensor_payload_t request;

    request.lcd.cmd = LCD_CMD_DRAW_STRING;
    request.lcd.x = x;
    request.lcd.y = y;
    request.lcd.fcolor = fcolor;
    request.lcd.bcolor = bcolor;

    strncpy((char *)request.lcd.string, text, sizeof(request.lcd.string) - 1);
    request.lcd.string[sizeof(request.lcd.string) - 1] = '\0';

    gk_lcd_send(&request);
}

static void gk_lcd_card(card_suit_t suit, card_rank_t rank, between_card_location_t location)
{
    sensor_payload_t request;

    request.lcd.cmd = LCD_CMD_DRAW_CARD;
    request.lcd.card_suit = (uint8_t)suit;
    request.lcd.card_rank = (uint8_t)rank;
    request.lcd.card_location = (uint8_t)location;

    gk_lcd_send(&request);
}

static void gk_lcd_start_screen(void)
{
    sensor_payload_t request;

    request.lcd.cmd = LCD_CMD_DRAW_START_SCREEN;

    gk_lcd_send(&request);
}

static void gk_lcd_brightness(uint8_t pct)
{
    sensor_payload_t request;

    request.lcd.cmd = LCD_CMD_SET_BRIGHTNESS;
    request.lcd.brightness = pct;

    gk_lcd_send(&request);
}

static void gk_draw_funds(void)
{
    char buffer[16];

    snprintf(buffer, sizeof(buffer), "Funds: %lu", (unsigned long)player_funds);
    gk_lcd_text(buffer,
                BETWEEN_PLAYER_FUNDS_STRING_COORD_X, BETWEEN_PLAYER_FUNDS_COORD_Y,
                BETWEEN_PLAYER_FUNDS_COLOR, LCD_COLOR_BLACK);
}

static void gk_draw_bet(void)
{
    char buffer[16];

    snprintf(buffer, sizeof(buffer), "Bet: %lu", (unsigned long)player_bet);
    gk_lcd_text(buffer,
                BETWEEN_PLAYER_BET_STRING_COORD_X, BETWEEN_PLAYER_BET_COORD_Y,
                BETWEEN_PLAYER_BET_COLOR, LCD_COLOR_BLACK);
}

static void gk_draw_bank(void)
{
    char buffer[16];

    snprintf(buffer, sizeof(buffer), "Bank: %lu", (unsigned long)bank_funds);
    gk_lcd_text(buffer,
                BETWEEN_BANK_FUNDS_STRING_COORD_X, BETWEEN_BANK_FUNDS_COORD_Y,
                BETWEEN_BANK_FUNDS_COLOR, LCD_COLOR_BLACK);
}

/******************************************************************************
 * Deals 2 cards. The 2nd card must always be higher than the first, so if
 * it is not they swap places.
 ******************************************************************************/
static void deal_two_cards(void)
{
    suit1 = cyhal_trng_generate(&trng_obj) % 4;
    rank1 = cyhal_trng_generate(&trng_obj) % 13;

    suit2 = cyhal_trng_generate(&trng_obj) % 4;
    rank2 = cyhal_trng_generate(&trng_obj) % 13;
    while (rank2 == rank1) {
        rank2 = cyhal_trng_generate(&trng_obj) % 13;
    }

    if (rank1 > rank2) {
        int temp;

        temp = rank1;
        rank1 = rank2;
        rank2 = temp;
        temp = suit1;
        suit1 = suit2;
        suit2 = temp;
    }
}

/******************************************************************************
 * Clears the screen and draws funds, bank, bet and the first two cards.
 ******************************************************************************/
static void redraw_game_screen(void)
{
    gk_lcd_clear();
    gk_draw_funds();
    gk_draw_bank();
    gk_draw_bet();
    gk_lcd_card(sequence_suits[suit1], sequence_ranks[rank1], BETWEEN_CARD_LOCATION_LEFT);
    gk_lcd_card(sequence_suits[suit2], sequence_ranks[rank2], BETWEEN_CARD_LOCATION_RIGHT);
}

/******************************************************************************
 * The player wins only if the third card is strictly between the first two.
 ******************************************************************************/
static bool player_won(void)
{
    return (rank1 < rank3) && (rank3 < rank2);
}

/******************************************************************************
 * Draws the third card, the updated funds and bank, and the WIN/LOSE text.
 * The result is worked out from the cards and the bet, so it can be drawn
 * again after loading a saved game. Funds must already include the result.
 ******************************************************************************/
static void show_result(void)
{
    char result_text[24];
    bool win = player_won();

    if (win) {
        snprintf(result_text, sizeof(result_text), "WIN +%lu", (unsigned long)player_bet);
    } else {
        snprintf(result_text, sizeof(result_text), "LOSE -%lu", (unsigned long)player_bet);
    }

    gk_lcd_card(sequence_suits[suit3], sequence_ranks[rank3], BETWEEN_CARD_LOCATION_CENTER);
    gk_draw_funds();
    gk_draw_bank();
    gk_lcd_text(result_text,
                RESULT_COORD_X, RESULT_COORD_Y,
                win ? LCD_COLOR_GREEN : LCD_COLOR_RED, LCD_COLOR_BLACK);
    gk_lcd_text("SW1: Next",
                PROMPT_COORD_X, PROMPT_COORD_Y,
                LCD_COLOR_WHITE, LCD_COLOR_BLACK);
}

/******************************************************************************
 * Asks the ambient light gatekeeper for one Channel 1 reading.
 ******************************************************************************/
static bool als_read(uint16_t *value)
{
    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_AMBIENT_LIGHT;
    request.amb_light.cmd = AMBIENT_LIGHT_CMD_READ;
    request.response_queue = response_queue;

    xQueueReset(response_queue);

    if (xQueueSend(xQueue_Ambient_Light, &request, pdMS_TO_TICKS(50)) != pdTRUE) {
        return false;
    }

    if (xQueueReceive(response_queue, &response, pdMS_TO_TICKS(200)) != pdTRUE) {
        return false;
    }

    if (response.type != PAYLOAD_TYPE_AMBIENT_LIGHT) {
        return false;
    }

    *value = response.amb_light.value;
    return true;
}

/******************************************************************************
 * Brightness methods that use the ambient light sensor
 ******************************************************************************/
static void brightness_adjust(void)
{
    char buffer[24];
    uint16_t reading;

    xEventGroupClearBits(RTOS_EventGroup, RTOS_EVENT_SW3_PRESSED);

    gk_lcd_clear();
    gk_lcd_text("Move finger away to",
                BETWEEN_PLAYER_FUNDS_STRING_COORD_X, BETWEEN_PLAYER_FUNDS_COORD_Y,
                LCD_COLOR_WHITE, LCD_COLOR_BLACK);
    gk_lcd_text("brighten. SW3 to set.",
                BETWEEN_PLAYER_FUNDS_STRING_COORD_X, BETWEEN_PLAYER_FUNDS_COORD_Y + 30,
                LCD_COLOR_WHITE, LCD_COLOR_BLACK);

    while (1) {
        EventBits_t bits = xEventGroupWaitBits(RTOS_EventGroup,
                                               RTOS_EVENT_SW3_PRESSED,
                                               pdTRUE,
                                               pdFALSE,
                                               pdMS_TO_TICKS(ALS_POLL_MS));

        if (bits & RTOS_EVENT_SW3_PRESSED) {
            break;
        }

        if (als_read(&reading)) {
            uint32_t r = reading;

            if (r < ALS_COVERED_MAX) {
                r = ALS_COVERED_MAX;
            }
            if (r > ALS_FAR_MIN) {
                r = ALS_FAR_MIN;
            }

            uint32_t pct = BRIGHTNESS_MIN_PCT +
                ((r - ALS_COVERED_MAX) * (100 - BRIGHTNESS_MIN_PCT)) / (ALS_FAR_MIN - ALS_COVERED_MAX);

            /* Set the brightness first so the preview text is drawn at it */
            gk_lcd_brightness((uint8_t)pct);

            snprintf(buffer, sizeof(buffer), "Brightness: %3u%%", (unsigned int)pct);

            gk_lcd_text(buffer,
                        BETWEEN_PLAYER_FUNDS_STRING_COORD_X, BETWEEN_PLAYER_FUNDS_COORD_Y + 80,
                        LCD_COLOR_WHITE, LCD_COLOR_BLACK);
        }
    }

    redraw_game_screen();
}

/******************************************************************************
 * EEPROM save / load
 ******************************************************************************/
static bool save_write_byte(uint16_t address, uint8_t value)
{
    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_EEPROM;
    request.eeprom.cmd = EEPROM_CMD_WRITE_BYTE;
    request.eeprom.address = address;
    request.eeprom.value = value;
    request.response_queue = response_queue;

    xQueueReset(response_queue);

    if (xQueueSend(xQueue_EEPROM, &request, pdMS_TO_TICKS(EEPROM_TIMEOUT_MS)) != pdTRUE) {
        return false;
    }

    if (xQueueReceive(response_queue, &response, pdMS_TO_TICKS(EEPROM_TIMEOUT_MS)) != pdTRUE) {
        return false;
    }

    return true;
}

static bool save_read_byte(uint16_t address, uint8_t *value)
{
    sensor_payload_t request;
    sensor_payload_t response;

    request.type = PAYLOAD_TYPE_EEPROM;
    request.eeprom.cmd = EEPROM_CMD_READ_BYTE;
    request.eeprom.address = address;
    request.response_queue = response_queue;

    xQueueReset(response_queue);

    if (xQueueSend(xQueue_EEPROM, &request, pdMS_TO_TICKS(EEPROM_TIMEOUT_MS)) != pdTRUE) {
        return false;
    }

    if (xQueueReceive(response_queue, &response, pdMS_TO_TICKS(EEPROM_TIMEOUT_MS)) != pdTRUE) {
        return false;
    }

    *value = response.eeprom.value;
    return true;
}

static void store_data(void)
{
    int count;

    eeprom_storage[0] = game_state;
    eeprom_storage[1] = (int)player_bet;
    eeprom_storage[2] = (int)player_funds;
    eeprom_storage[3] = (int)bank_funds;
    eeprom_storage[4] = suit1;
    eeprom_storage[5] = rank1;
    eeprom_storage[6] = suit2;
    eeprom_storage[7] = rank2;
    eeprom_storage[8] = suit3;
    eeprom_storage[9] = rank3;

    if (game_state == 0) {
        count = 4;
    } else if (game_state == 1) {
        count = 8;
    } else if (game_state == 2) {
        count = 10;
    } else {
        count = 1;
    }

    write_data(count);
}

static void write_data(int count) {
    if (!save_write_byte(0, (uint8_t)(SAVE_SIGNATURE & 0xFF)) ||
        !save_write_byte(1, (uint8_t)(SAVE_SIGNATURE >> 8))) {
        task_console_printf("Error: failed to save game\n\r");
        return;
    }

    for (int i = 0; i < count; i++) {
        uint16_t address = 2 + (2 * i);
        uint16_t value = (uint16_t)eeprom_storage[i];

        if (!save_write_byte(address, (uint8_t)(value & 0xFF)) ||
            !save_write_byte(address + 1, (uint8_t)(value >> 8))) {
            task_console_printf("Error: failed to save game\n\r");
            return;
        }
    }
}

static bool read_data(int count) {
    uint8_t low;
    uint8_t high;

    if (!save_read_byte(0, &low) || !save_read_byte(1, &high)) {
        return false;
    }

    if ((uint16_t)(low | (high << 8)) != SAVE_SIGNATURE) {
        return false;
    }

    for (int i = 0; i < count; i++) {
        uint16_t address = 2 + (2 * i);

        if (!save_read_byte(address, &low) || !save_read_byte(address + 1, &high)) {
            return false;
        }

        eeprom_storage[i] = (int)(low | (high << 8));
    }

    return true;
}

static bool saved_cards_valid(bool include_third)
{
    if (suit1 < 0 || suit1 > 3 || suit2 < 0 || suit2 > 3) {
        return false;
    }

    if (rank1 < 0 || rank1 > 12 || rank2 < 0 || rank2 > 12) {
        return false;
    }

    if (include_third) {
        if (suit3 < 0 || suit3 > 3 || rank3 < 0 || rank3 > 12) {
            return false;
        }
    }

    return true;
}
#endif