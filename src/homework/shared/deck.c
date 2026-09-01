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
    return false;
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
    card_t *next_card = NULL;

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
