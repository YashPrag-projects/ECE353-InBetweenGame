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
#define HW01_FUNDS_INCREMENT        100

#define HW01_SEQUENCE_LENGTH        52

/**
 * @brief I would strongly recommend that you use a state machine to 
 * implement the system control task.  The following states are provided as
 * an example. You are free to implement your own state machine and add/remove
 * any additional states if you would like.
 */
typedef enum {
    STATE_INIT = 0,
    STATE_STARTUP_MENU,
    STATE_LOAD_EEPROM_DATA,
    STATE_DEAL_CARDS,
    STATE_WAIT_FOR_BET,
    STATE_DEAL_USER_CARD,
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

bool gameStart = true;

/* MUTEXES */
extern SemaphoreHandle_t LCD_Mutex;
SemaphoreHandle_t i2c_mutex = NULL;

static volatile bool sw1_press_pending = false;

/* Game state */
static uint16_t sequence_index = 0;
static uint32_t player_funds   = HW01_STARTING_PLAYER_FUNDS;
static uint32_t player_bet   = HW01_STARTING_BET;
static uint32_t bank_funds   = HW01_STARTING_BANK_FUNDS;
static between_card_location_t next_location = BETWEEN_CARD_LOCATION_LEFT;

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
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_init_event_groups(void);

static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);

static void system_control_task(void *arg);


static void hw04_show_state(void);
static int determine_player_direction(void);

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
    if(i2c_mutex == NULL)
    {
        // The mutex was not created successfully.  Loop indefinitely 
        while(1);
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

/* This is an example of a system control task that implements a simple state machine 
    * to control the flow of the game. You will transition between states when you detect events
    * or receive requests from the gatekeeper tasks. 
    *
    * You are free to implement your system control task in any way you would like, but I would strongly 
    * recommend that you use a state machine to implement the system control task.
    */
static void system_control_task(void *arg)
{
    system_control_state_t state = STATE_INIT;
    EventBits_t event_bits;

    while(1)
    {
        event_bits = xEventGroupWaitBits(RTOS_EventGroup,
                                        SYSTEM_EVENT_MASK,   /* Just an Example.  Modify as needed */
                                        pdTRUE, 
                                        pdFALSE, 
                                        portMAX_DELAY);

        switch(state)
        {
            case STATE_INIT:
                /* Evaluate the event bits and determine the next state */
                xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
                between_render_start_screen();
                xSemaphoreGive(LCD_Mutex);

                vTaskDelay(pdMS_TO_TICKS(1000));

                lcd_clear_screen(LCD_COLOR_BLACK);

                lcd_draw_string("SW1: New Game",
                     BETWEEN_PLAYER_FUNDS_STRING_COORD_X,
                     BETWEEN_PLAYER_FUNDS_COORD_Y + 50,
                     LCD_COLOR_WHITE, LCD_COLOR_BLACK);
            
                lcd_draw_string("SW2: Continue Game",
                     BETWEEN_PLAYER_FUNDS_STRING_COORD_X,
                     BETWEEN_PLAYER_FUNDS_COORD_Y + 90,
                     LCD_COLOR_WHITE, LCD_COLOR_BLACK);

                while (!((RTOS_EVENT_SW1_PRESSED & event_bits) == RTOS_EVENT_SW1_PRESSED) || !((RTOS_EVENT_SW2_PRESSED & event_bits) == RTOS_EVENT_SW2_PRESSED)) {
                    if ((event_bits & RTOS_EVENT_SW1_PRESSED) == RTOS_EVENT_SW1_PRESSED) {
                        state = STATE_STARTUP_MENU;
                        break;
                    } else if ((event_bits & RTOS_EVENT_SW2_PRESSED) == RTOS_EVENT_SW2_PRESSED) {
                        state = STATE_LOAD_EEPROM_DATA;
                        break;
                    }
                }

                break;

            case STATE_STARTUP_MENU:
                bool coolMaybe = true;
                for (int i = 0; i < 10; i ++) {
                    vTaskDelay(pdMS_TO_TICKS(500));
                    if (coolMaybe) {
                        lcd_draw_string("SW1: New Game",
                     BETWEEN_PLAYER_FUNDS_STRING_COORD_X,
                     BETWEEN_PLAYER_FUNDS_COORD_Y + 50,
                     LCD_COLOR_WHITE, LCD_COLOR_BLACK);
                    } else {
                        lcd_draw_string("SW1: New Game",
                     BETWEEN_PLAYER_FUNDS_STRING_COORD_X,
                     BETWEEN_PLAYER_FUNDS_COORD_Y + 50,
                     LCD_COLOR_CYAN, LCD_COLOR_BLACK);
                    }
                }

                lcd_clear_screen(LCD_COLOR_BLACK);
                
                between_render_player_funds(player_funds, BETWEEN_PLAYER_FUNDS_COLOR, LCD_COLOR_BLACK);
                between_render_bank_funds(bank_funds, BETWEEN_BANK_FUNDS_COLOR, LCD_COLOR_BLACK);
                between_render_player_bet(player_bet, BETWEEN_PLAYER_BET_COLOR, LCD_COLOR_BLACK);

                state = STATE_DEAL_CARDS;
                
                break;

            case STATE_LOAD_EEPROM_DATA:
                /* Evaluate the event bits and determine the next state */

                state = STATE_DEAL_CARDS;
                break;

            case STATE_DEAL_CARDS:
                /* Evaluate the event bits and determine the next state */
                xSemaphoreTake(LCD_Mutex, portMAX_DELAY);
                hw04_show_state();
                xSemaphoreGive(LCD_Mutex);

                state = STATE_WAIT_FOR_BET;
                break;

            case STATE_WAIT_FOR_BET:
                /* Evaluate the event bits and determine the next state */
                while (!((RTOS_EVENT_SW3_PRESSED & event_bits) == RTOS_EVENT_SW3_PRESSED)) {
                    if ((RTOS_EVENT_SW1_PRESSED & event_bits) == RTOS_EVENT_SW1_PRESSED) {
                        player_bet += 50;
                        between_render_player_bet(player_bet, BETWEEN_PLAYER_BET_COLOR, LCD_COLOR_BLACK);
                    } else if ((RTOS_EVENT_SW2_PRESSED & event_bits) == RTOS_EVENT_SW2_PRESSED) {
                        player_bet -= 50;
                        between_render_player_bet(player_bet, BETWEEN_PLAYER_BET_COLOR, LCD_COLOR_BLACK);
                    }
                }


                state = STATE_DEAL_USER_CARD;
                break;
            case STATE_DEAL_USER_CARD:
                /* Evaluate the event bits and determine the next state */

                state = STATE_GAME_OVER;
                break;
            default:
                /* This should never happen */
                configASSERT(0);
        }
    }
}

/**
 * @brief
 *  Deals cards
 */
static void hw04_show_state(void)
{
    sequence_index = 0;
    player_funds   = HW01_STARTING_PLAYER_FUNDS;
    next_location  = BETWEEN_CARD_LOCATION_LEFT;

    lcd_clear_screen(LCD_COLOR_BLACK);

    int suit1 = (int)cyhal_trng_generate(&trng_obj) % 4;
    int rank1 = (int)cyhal_trng_generate(&trng_obj) % 13;

    card_t card1 =
    {
        .suit         = sequence_suits[suit1],
        .rank         = sequence_ranks[rank1],
        .hidden       = false,
        .card_bcolor  = LCD_COLOR_WHITE,
        .border_color = LCD_COLOR_BLUE,
    };
    between_render_card(&card1, next_location);

    int suit2 = (int)cyhal_trng_generate(&trng_obj) % 4;
    int rank2 = (int)cyhal_trng_generate(&trng_obj) % 13;
    while (rank2 == rank1) {
        rank2 = (int)cyhal_trng_generate(&trng_obj) % 13;
    }
    next_location  = BETWEEN_CARD_LOCATION_RIGHT;

    card_t card2 =
    {
        .suit         = sequence_suits[suit2],
        .rank         = sequence_ranks[rank2],
        .hidden       = false,
        .card_bcolor  = LCD_COLOR_WHITE,
        .border_color = LCD_COLOR_BLUE,
    };

    between_render_card(&card2, next_location);

}

#endif