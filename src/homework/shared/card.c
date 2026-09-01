/**
 * @file card.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-01-13
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "src/homework/shared/card.h"
#include <stdio.h>

/**
 * @brief 
 *  Draws the specified card.  
 *  The card is drawn using the lcd_draw_image function.  
 *
 *  The card's rank and suit are used to determine which image to draw.
 *  When determining where to draw the rank, make use of the rank offsets 
 *  defined in card.h.
 *
 * @param card 
 */
bool card_draw(card_t *card)
{
    if( card == NULL)
    {
        return false;
    }

    return true;
}