#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 2) && (LESSON_TYPE == HOMEWORK)
#include <stdio.h>
#include "bsp.h"
#include "platform.h"
#include "between.h"

#include "rtos_common.h"
#include "rtos_tasks.h"

#define DEBOUNCE_TIMER_PERIOD_TICKS   2500000   /* 25 mS at 100 MHz */
#define DEBOUNCE_TIMER_IRQ_PRIORITY   3

#define HW01_STARTING_PLAYER_FUNDS  BETWEEN_PLAYER_STARTING_FUNDS
#define HW01_STARTING_BANK_FUNDS    BETWEEN_BANK_STARTING_FUNDS
#define HW01_STARTING_BET           BETWEEN_MIN_BET
#define HW01_FUNDS_INCREMENT        100
#define HW01_SEQUENCE_LENGTH        52

#define TASK_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY        (tskIDLE_PRIORITY + 1)

/******************************************************************************
 * Global variables
 ******************************************************************************/
static char     LESSON_NAME[] = "Fall 2026 - HW02 - Between CLI";
cyhal_trng_t    trng_obj;

/* Protects the LCD. Shared with cli.c, so it is NOT static. */
extern SemaphoreHandle_t LCD_Mutex;

static cyhal_timer_t     debounce_timer_handle;
static cyhal_timer_cfg_t debounce_timer_config;

/* Previous samples, used only inside the ISR */
static volatile bool sw1_prev_sample = false;
static volatile bool sw2_prev_sample = false;

/* Debounced press flags: set by the ISR, cleared by the game task */
static volatile bool sw1_press_pending = false;
static volatile bool sw2_press_pending = false;

/* Game state */
static uint16_t sequence_index = 0;
static uint32_t player_funds   = HW01_STARTING_PLAYER_FUNDS;
static between_card_location_t next_location = BETWEEN_CARD_LOCATION_LEFT;

/* Fixed sequence: clubs, spades, hearts, diamonds; 2..A within each */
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
static void rtos_init_event_groups(void);
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);

static void task_system_control(void *param);
static void debounce_timer_callback(void *callback_arg, cyhal_timer_event_t event);

static void hw01_show_initial_state(void);
static void hw01_advance_card(void);
static void hw01_cycle_location(void);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void application_start(void)
{
    platform_print_banner(LESSON_NAME);

    hw_init();

    rtos_init_queues();
    rtos_init_mutexes();
    rtos_init_event_groups();

    rtos_register_gatekeeper_tasks();
    rtos_register_application_tasks();

    vTaskStartScheduler();

    while (1);   /* never reached */
}

/******************************************************************************
 * RTOS
 ******************************************************************************/
static void rtos_init_event_groups(void)
{
    rtos_events_init();
}

static void rtos_register_gatekeeper_tasks(void)
{
    if (!register_task_console()) {
        while (1);
    }
}

static void rtos_register_application_tasks(void)
{
    xTaskCreate(
        task_system_control,
        "System Control Task",
        TASK_STACK_SIZE,
        NULL,
        TASK_PRIORITY,
        NULL
    );
}

static void rtos_init_queues(void)
{
}

static void rtos_init_mutexes(void)
{
    LCD_Mutex = xSemaphoreCreateMutex();

    if (LCD_Mutex == NULL) {
        while (1);
    }
}

/******************************************************************************
 * Game task: this is what used to be the HW01 main loop
 ******************************************************************************/
static void task_system_control(void *param)
{
    (void)param;

    /* Title screen */
    xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
    between_render_start_screen();
    xSemaphoreGive(LCD_Mutex);

    /* Wait for the first SW1 press, yielding so the CLI keeps running */
    while (!sw1_press_pending)
    {
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    sw1_press_pending = false;

    /* 2 of clubs, $1000 / $100 / $5000 */
    xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
    hw01_show_initial_state();
    xSemaphoreGive(LCD_Mutex);

    while (1)
    {
        if (sw1_press_pending)
        {
            sw1_press_pending = false;

            xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
            hw01_advance_card();
            xSemaphoreGive(LCD_Mutex);
        }

        if (sw2_press_pending)
        {
            sw2_press_pending = false;
            hw01_cycle_location();   /* no drawing, so no mutex needed */
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

/******************************************************************************
 * Hardware
 ******************************************************************************/
void hw_init(void)
{
    hw_init_lcd();

    cyhal_trng_init(&trng_obj);

    hw_init_buttons();

    hw_init_timer(
        &debounce_timer_handle,
        &debounce_timer_config,
        (void *)debounce_timer_callback,
        DEBOUNCE_TIMER_IRQ_PRIORITY,
        DEBOUNCE_TIMER_PERIOD_TICKS
    );

    timer_start(&debounce_timer_handle);
}

/* 25 mS timer ISR: only sets flags, never calls FreeRTOS or draws */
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

/******************************************************************************
 * Game logic (caller must hold LCD_Mutex)
 ******************************************************************************/
static void hw01_show_initial_state(void)
{
    sequence_index = 0;
    player_funds   = HW01_STARTING_PLAYER_FUNDS;
    next_location  = BETWEEN_CARD_LOCATION_LEFT;

    lcd_clear_screen(LCD_COLOR_BLACK);

    card_t card;
    card.suit         = sequence_suits[0];
    card.rank         = sequence_ranks[0];
    card.hidden       = false;
    card.card_bcolor  = LCD_COLOR_WHITE;
    card.border_color = LCD_COLOR_BLUE;

    between_render_card(&card, next_location);

    between_render_player_funds(player_funds, BETWEEN_PLAYER_FUNDS_COLOR, LCD_COLOR_BLACK);
    between_render_bank_funds(HW01_STARTING_BANK_FUNDS, BETWEEN_BANK_FUNDS_COLOR, LCD_COLOR_BLACK);
    between_render_player_bet(HW01_STARTING_BET, BETWEEN_PLAYER_BET_COLOR, LCD_COLOR_BLACK);
}

static void hw01_advance_card(void)
{
    player_funds += HW01_FUNDS_INCREMENT;
    sequence_index = (sequence_index + 1) % HW01_SEQUENCE_LENGTH;

    uint8_t suit_idx = sequence_index / 13;
    uint8_t rank_idx = sequence_index % 13;

    card_t card;
    card.suit         = sequence_suits[suit_idx];
    card.rank         = sequence_ranks[rank_idx];
    card.hidden       = false;
    card.card_bcolor  = LCD_COLOR_WHITE;
    card.border_color = LCD_COLOR_BLUE;

    between_render_card(&card, next_location);

    between_render_player_funds(player_funds, BETWEEN_PLAYER_FUNDS_COLOR, LCD_COLOR_BLACK);
}

static void hw01_cycle_location(void)
{
    if (next_location == BETWEEN_CARD_LOCATION_LEFT)
    {
        next_location = BETWEEN_CARD_LOCATION_CENTER;
    }
    else if (next_location == BETWEEN_CARD_LOCATION_CENTER)
    {
        next_location = BETWEEN_CARD_LOCATION_RIGHT;
    }
    else
    {
        next_location = BETWEEN_CARD_LOCATION_LEFT;
    }
}

#endif