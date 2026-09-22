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

#define DEBOUNCE_TIMER_PERIOD_TICKS   2500000
#define DEBOUNCE_TIMER_IRQ_PRIORITY   3

#define HW01_STARTING_PLAYER_FUNDS  BETWEEN_PLAYER_STARTING_FUNDS
#define HW01_STARTING_BANK_FUNDS    BETWEEN_BANK_STARTING_FUNDS
#define HW01_STARTING_BET           BETWEEN_MIN_BET
#define HW01_FUNDS_INCREMENT        100

#define HW01_SEQUENCE_LENGTH        52

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char     LESSON_NAME[] = "Fall 2026 - HW01 - Between Card Rendering";
cyhal_trng_t    trng_obj;

static cyhal_timer_t     debounce_timer_handle;
static cyhal_timer_cfg_t debounce_timer_config;

/* Raw (pre-debounce) samples taken inside the ISR */
static volatile bool sw1_prev_sample = false;
static volatile bool sw2_prev_sample = false;

/* Debounced "press" flags, set by the ISR, consumed by the main loop */
static volatile bool sw1_press_pending = false;
static volatile bool sw2_press_pending = false;

/* Game state */
static uint16_t sequence_index = 0;   /* 0..51, index into the fixed card sequence */
static uint32_t player_funds  = HW01_STARTING_PLAYER_FUNDS;
static between_card_location_t next_location = BETWEEN_CARD_LOCATION_LEFT;

/* Fixed, non-shuffled sequence: clubs, spades, hearts, diamonds; 2..A within each */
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

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void debounce_timer_callback(void *callback_arg, cyhal_timer_event_t event);
static void hw01_advance_card(void);
static void hw01_render_funds(void);
static void hw01_show_initial_state(void);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void  application_start(void)
{
    platform_print_banner(LESSON_NAME);

    hw_init();

    /* Show the game state immediately at boot, per spec: 2C, $1000/$100/$5000 */
    hw01_show_initial_state();

    while(1)
    {
        if (sw1_press_pending)
        {
            sw1_press_pending = false;
            hw01_advance_card();
        }

        if (sw2_press_pending)
        {
            sw2_press_pending = false;

            switch (next_location)
            {
                case BETWEEN_CARD_LOCATION_LEFT:
                    next_location = BETWEEN_CARD_LOCATION_CENTER;
                    break;
                case BETWEEN_CARD_LOCATION_CENTER:
                    next_location = BETWEEN_CARD_LOCATION_RIGHT;
                    break;
                case BETWEEN_CARD_LOCATION_RIGHT:
                default:
                    next_location = BETWEEN_CARD_LOCATION_LEFT;
                    break;
            }
        }
    };
}

/******************************************************************************
 * Function Definitions 
 ******************************************************************************/
 void hw_init(void)
 {
    hw_init_lcd();

    /* Enable the random number generator */
    cyhal_trng_init(&trng_obj);

    /* Initialize SW1/SW2/SW3 GPIOs */
    hw_init_buttons();

    /* Initialize and start the 25 mS debounce timer */
    hw_init_timer(
        &debounce_timer_handle,
        &debounce_timer_config,
        (void *)debounce_timer_callback,
        DEBOUNCE_TIMER_IRQ_PRIORITY,
        DEBOUNCE_TIMER_PERIOD_TICKS
    );

    timer_start(&debounce_timer_handle);
 }

/**
 * @brief
 *  Timer ISR, fired every 25 mS. Samples SW1/SW2, compares each sample
 *  against its previous sample, and flags a debounced press only on a
 *  falling edge (previous sample "not pressed" -> current sample "pressed").
 */
static void debounce_timer_callback(void *callback_arg, cyhal_timer_event_t event)
{
    bool sw1_current_sample = buttons_sw1_pressed();
    bool sw2_current_sample = buttons_sw2_pressed();

    /* Falling edge: previously not pressed, now pressed */
    if ((sw1_prev_sample == false) && (sw1_current_sample == true))
    {
        sw1_press_pending = true;
    }

    if ((sw2_prev_sample == false) && (sw2_current_sample == true))
    {
        sw2_press_pending = true;
    }

    sw1_prev_sample = sw1_current_sample;
    sw2_prev_sample = sw2_current_sample;
}

/**
 * @brief
 *  Handles a single debounced SW1 press: either starts the game (first
 *  press) or advances to the next card in the fixed sequence and updates
 *  the funds/card display accordingly.
 */
static void hw01_advance_card(void)
{
    player_funds += HW01_FUNDS_INCREMENT;
    sequence_index = (sequence_index + 1) % HW01_SEQUENCE_LENGTH;

    uint8_t suit_idx = sequence_index / 13;
    uint8_t rank_idx = sequence_index % 13;

    card_t card;
    card.suit = sequence_suits[suit_idx];
    card.rank = sequence_ranks[rank_idx];
    card.hidden = false;
    card.card_bcolor = LCD_COLOR_WHITE;
    card.border_color = LCD_COLOR_BLUE;

    between_render_card(&card, next_location);

    hw01_render_funds();
}

static void hw01_render_funds(void)
{
    between_render_player_funds(player_funds, BETWEEN_PLAYER_FUNDS_COLOR, LCD_COLOR_BLACK);
}

/**
 * @brief
 *  Draws the boot-time game state: black background, 2C on the left,
 *  and the starting funds/bet/bank values. Called once at startup.
 */
static void hw01_show_initial_state(void)
{
    sequence_index = 0;
    player_funds   = HW01_STARTING_PLAYER_FUNDS;
    next_location  = BETWEEN_CARD_LOCATION_LEFT;

    lcd_clear_screen(LCD_COLOR_BLACK);

    card_t card =
    {
        .suit         = sequence_suits[0],
        .rank         = sequence_ranks[0],
        .hidden       = false,
        .card_bcolor  = LCD_COLOR_WHITE,
        .border_color = LCD_COLOR_BLUE,
    };
    between_render_card(&card, next_location);

    between_render_player_funds(player_funds, BETWEEN_PLAYER_FUNDS_COLOR, LCD_COLOR_BLACK);
    between_render_bank_funds(HW01_STARTING_BANK_FUNDS, BETWEEN_BANK_FUNDS_COLOR, LCD_COLOR_BLACK);
    between_render_player_bet(HW01_STARTING_BET, BETWEEN_PLAYER_BET_COLOR, LCD_COLOR_BLACK);

}

#endif