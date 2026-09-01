/**
 * @file between.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-08-18
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include <stdio.h>
#include "src/homework/shared/between.h"
#include "src/platform/devices/lcd/lcd.h"
#include "src/homework/shared/between_images.h"

deck_t Game_Deck;

/**
 * @brief 
 *  Initializes the game deck and clears the screen
 */
void between_game_init(void)
{
}


/**
 * @brief 
 *  Returns the next card from the deck
 * @return card_t* 
 */
card_t * between_get_card(void)
{
    card_t *next_card = NULL;

    return next_card;
}

void between_deck_shuffle(bool randomize)
{
}   

/************************************************************
* Rendering Functions
*************************************************************/
 void between_render_start_screen(void)
 {
    /* Clear the screen */
    lcd_clear_screen(LCD_COLOR_BLACK);

    /* Draw the Start Screen Image */
    lcd_draw_image(
        160, 
        120, 
        IMAGE_PIXELS_WIDTH_START_SCREEN, 
        IMAGE_PIXELS_HEIGHT_START_SCREEN, 
        IMAGE_BITMAP_START_SCREEN, 
        LCD_COLOR_WHITE, 
        LCD_COLOR_BLACK,
        true
    );    
 }

 /**
 * @brief 
 *  Renders the player's funds.  Look into using snprintf to convert the integer into a string.  
 *  Then use lcd_draw_string to render the string.
 * @param funds 
 * @param fcolor 
 * @param bcolor 
 */
 void between_render_player_funds(uint32_t funds, uint16_t fcolor, uint16_t bcolor)
 {
 }

/**
 * @brief 
 *  Renders the player's bet.  Look into using snprintf to convert the integer into a string.  
 *  Then use lcd_draw_string to render the string.
 * @param bet 
 * @param fcolor 
 * @param bcolor 
 */
void between_render_player_bet(uint32_t bet, uint16_t fcolor, uint16_t bcolor)
{
}


/**
 * @brief 
 *  Renders the bank's funds.  Look into using snprintf to convert the integer into a string.  
 *  Then use lcd_draw_string to render the string.
 * @param pot_funds 
 * @param fcolor 
 * @param bcolor 
 */
void between_render_bank_funds(uint32_t pot_funds, uint16_t fcolor, uint16_t bcolor)
{
}

/**
 * @brief 
 * Renders a card in the specified location.  The card is rendered using the card_draw function.
 * @param pot_bet 
 * @param fcolor 
 * @param bcolor 
 */
void between_render_card(card_t *card, between_card_location_t location)
{
}