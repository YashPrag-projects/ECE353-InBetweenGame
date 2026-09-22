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

/* ---- Helper: look up the suit bitmap for a given suit ---- */
static bool get_suit_bitmap(card_suit_t suit, card_bitmap_t *out)
{
    if (suit == CARD_SUIT_HEART)
    {
        out->bitmap = (uint8_t *)IMAGE_BITMAP_HEART;
        out->width  = IMAGE_PIXELS_WIDTH_HEART;
        out->height = IMAGE_PIXELS_HEIGHT_HEART;
    }
    else if (suit == CARD_SUIT_DIAMOND)
    {
        out->bitmap = (uint8_t *)IMAGE_BITMAP_DIAMOND;
        out->width  = IMAGE_PIXELS_WIDTH_DIAMOND;
        out->height = IMAGE_PIXELS_HEIGHT_DIAMOND;
    }
    else if (suit == CARD_SUIT_CLUB)
    {
        out->bitmap = (uint8_t *)IMAGE_BITMAP_CLUB;
        out->width  = IMAGE_PIXELS_WIDTH_CLUB;
        out->height = IMAGE_PIXELS_HEIGHT_CLUB;
    }
    else if (suit == CARD_SUIT_SPADE)
    {
        out->bitmap = (uint8_t *)IMAGE_BITMAP_SPADE;
        out->width  = IMAGE_PIXELS_WIDTH_SPADE;
        out->height = IMAGE_PIXELS_HEIGHT_SPADE;
    }
    else
    {
        return false;
    }

    return true;
}
static uint16_t get_suit_text_color(card_suit_t suit)
{
    if (suit == CARD_SUIT_HEART || suit == CARD_SUIT_DIAMOND)
    {
        return LCD_COLOR_RED;
    }
    else
    {
        return LCD_COLOR_BLACK;
    }
}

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
    if (card == NULL)
    {
        return false;
    }

    /* Outer border rectangle — stays whatever border_color the caller set (blue) */
    lcd_draw_rectangle(card->center.x, card->center.y,
                        CARD_X_OUTER_WIDTH, CARD_Y_OUTER_HEIGHT,
                        card->border_color, true);

    /* Inner face rectangle */
    lcd_draw_rectangle(card->center.x, card->center.y,
                        CARD_X_INNER_WIDTH, CARD_Y_INNER_HEIGHT,
                        card->card_bcolor, true);

    if (card->hidden)
    {
        return true;
    }

    uint16_t suit_color = get_suit_text_color(card->suit);

    card_bitmap_t suit_bmp;
    if (get_suit_bitmap(card->suit, &suit_bmp))
    {
        lcd_draw_image(card->center.x, card->center.y,
                        suit_bmp.width, suit_bmp.height, suit_bmp.bitmap,
                        suit_color, card->card_bcolor, true);
    }

    char rank_char = (char)card->rank;
    uint16_t rank_width  = lcd_font_20pt_get_width(rank_char);
    uint16_t rank_height = lcd_font_20pt_get_height(rank_char);
    const uint8_t *rank_bitmap = lcd_font_20pt_get_bitmap(rank_char);

    if (rank_bitmap != NULL)
    {
        lcd_draw_image(card->center.x - CARD_RANK_OFFSET_X,
                        card->center.y - CARD_RANK_OFFSET_Y,
                        rank_width, rank_height, rank_bitmap,
                        suit_color, card->card_bcolor, true);

        lcd_draw_image(card->center.x + CARD_RANK_OFFSET_X,
                        card->center.y + CARD_RANK_OFFSET_Y,
                        rank_width, rank_height, rank_bitmap,
                        suit_color, card->card_bcolor, true);
    }

    return true;
}
