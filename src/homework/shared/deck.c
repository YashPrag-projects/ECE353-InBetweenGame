/**
 * @file deck.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-01-16
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#include "deck.h"
#include "platform_hal.h"

extern cyhal_trng_t     trng_obj;

/**************************************************
* Functions to be implemented by the student
**************************************************/
/**
 * @brief 
 * Initializes the deck of cards
 * @param deck
 * Pointer to the deck of cards 
 * @return true 
 * @return false 
 */
bool deck_init(deck_t *deck)
{
    if (deck == NULL)
    {
        return false;
    }

    static const card_suit_t suits[4] =
    {
        CARD_SUIT_HEART, CARD_SUIT_DIAMOND, CARD_SUIT_CLUB, CARD_SUIT_SPADE
    };

    static const card_rank_t ranks[13] =
    {
        CARD_RANK_2, CARD_RANK_3, CARD_RANK_4, CARD_RANK_5, CARD_RANK_6,
        CARD_RANK_7, CARD_RANK_8, CARD_RANK_9, CARD_RANK_10, CARD_RANK_J,
        CARD_RANK_Q, CARD_RANK_K, CARD_RANK_A
    };

    int index = 0;
    for (int s = 0; s < 4; s++)
    {
        for (int r = 0; r < 13; r++)
        {
            deck->cards[index].suit         = suits[s];
            deck->cards[index].rank         = ranks[r];
            deck->cards[index].hidden       = false;
            deck->cards[index].center.x     = 0;
            deck->cards[index].center.y     = 0;
            deck->cards[index].card_bcolor  = LCD_COLOR_WHITE;
            deck->cards[index].border_color = LCD_COLOR_BLUE;
            index++;
        }
    }

    deck->card_index = 0;

    return true;
}


/**
 * @brief 
 * Get the next card from the deck.  If all of the cards have been drawn, 
 * then return NULL
 * @param deck 
 * @return card_t* 
 */
card_t * deck_next_card(deck_t *deck)
{
    if (deck == NULL)
    {
        return NULL;
    }

    if (deck->card_index >= 52)
    {
        return NULL;
    }

    card_t *next_card = &deck->cards[deck->card_index];
    deck->card_index++;

    return next_card;
}


/**************************************************
* Staff Supplied Functions
**************************************************/
 // Function to swap two items 
static void swap(card_t *a, card_t *b) 
{
    card_t temp = *a; 
    *a = *b; 
    *b = temp; 
}

/**
 * @brief 
 * Function used to randomize the card deck
 * @param arr 
 */
void deck_randomize(deck_t *deck) 
{ 
    if( deck == NULL)
    {
        return;
    }

    for (int i = 0; i < 52; i++) 
    { 
        // Generate a random index based on rand_value field 
        int randomIndex = cyhal_trng_generate(&trng_obj) % 52; 

        // Swap the current item with the item at the random index 
        swap(&deck->cards[i], &deck->cards[randomIndex]); 
    } 
}
