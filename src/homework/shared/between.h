/**
 * @file between.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-08-18
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #ifndef __BETWEEN_H__
 #define __BETWEEN_H__

#include <stdint.h>

#include "src/homework/shared/card.h"
#include "src/homework/shared/deck.h"
#include "src/platform/devices/devices.h"

/*****************************************************************
* Define the Game Parameters
*****************************************************************/
#define BETWEEN_PLAYER_STARTING_FUNDS   1000
#define BETWEEN_BANK_STARTING_FUNDS     5000
#define BETWEEN_MIN_BET                 100

#define BETWEEN_PLAYER_FUNDS_COLOR   LCD_COLOR_WHITE
#define BETWEEN_PLAYER_BET_COLOR     LCD_COLOR_WHITE
#define BETWEEN_BANK_FUNDS_COLOR     LCD_COLOR_YELLOW

/*****************************************************************
* Define the Game Coordinates
*****************************************************************/
#define BETWEEN_SCREEN_WIDTH             320
#define BETWEEN_SCREEN_HEIGHT            240
#define BETWEEN_SCREEN_CENTER_X         (BETWEEN_SCREEN_WIDTH/2)
#define BETWEEN_SCREEN_CENTER_Y         ((BETWEEN_SCREEN_HEIGHT/2) + (CARD_Y_OUTER_HEIGHT/2) + CARD_MARGIN)
#define BETWEEN_GAP_BETWEEN_CARDS       ((BETWEEN_SCREEN_WIDTH - (3*CARD_X_OUTER_WIDTH) - (2*CARD_MARGIN))/2)


#define BETWEEN_CARD_CENTER_COORD_X     (BETWEEN_SCREEN_CENTER_X) 
#define BETWEEN_CARD_CENTER_COORD_Y     (BETWEEN_SCREEN_CENTER_Y)

#define BETWEEN_CARD_LEFT_COORD_X       (BETWEEN_CARD_CENTER_COORD_X - CARD_X_OUTER_WIDTH - BETWEEN_GAP_BETWEEN_CARDS)
#define BETWEEN_CARD_LEFT_COORD_Y       (BETWEEN_SCREEN_CENTER_Y)

#define BETWEEN_CARD_RIGHT_COORD_X      (BETWEEN_CARD_CENTER_COORD_X + CARD_X_OUTER_WIDTH + BETWEEN_GAP_BETWEEN_CARDS)
#define BETWEEN_CARD_RIGHT_COORD_Y      (BETWEEN_SCREEN_CENTER_Y)

#define BETWEEN_PLAYER_FUNDS_STRING_COORD_X     20 
#define BETWEEN_PLAYER_FUNDS_COORD_Y            30 

#define BETWEEN_PLAYER_BET_STRING_COORD_X       20
#define BETWEEN_PLAYER_BET_COORD_Y              60 

#define BETWEEN_BANK_FUNDS_STRING_COORD_X       20 
#define BETWEEN_BANK_FUNDS_COORD_Y              90 

typedef enum 
{
    BETWEEN_CARD_LOCATION_LEFT = 0,
    BETWEEN_CARD_LOCATION_CENTER,
    BETWEEN_CARD_LOCATION_RIGHT,
} between_card_location_t;

extern deck_t Game_Deck;

/*****************************************************************
* Function used to change the game state
*****************************************************************/
void between_game_init(void);
card_t * between_get_card(void);
void between_deck_shuffle(bool randomize);

/*****************************************************************
* Functions used to render the game elements
*****************************************************************/
void between_render_start_screen(void);
void between_render_player_funds(uint32_t funds, uint16_t fcolor, uint16_t bcolor);
void between_render_player_bet(uint32_t bet, uint16_t fcolor, uint16_t bcolor);
void between_render_bank_funds(uint32_t pot_funds, uint16_t fcolor, uint16_t bcolor);
void between_render_card(card_t *card, between_card_location_t location);

#endif