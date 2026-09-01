/**
 * @file card.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2025-01-13
 * 
 * @copyright Copyright (c) 2025
 * 
 */
 #ifndef __CARD_H__
 #define __CARD_H__

#include <stdint.h>
#include "src/platform/devices/lcd/lcd.h"
#include "src/platform/devices/lcd/lcd_font.h"
#include "src/platform/devices/lcd/lcd_hw.h"
#include "src/homework/shared/between_images.h"

/***************************************
 * Margins
 ***************************************/
 #define CARD_MARGIN        4 

/***************************************
 * Define the CARD dimensions 
 ***************************************/
#define CARD_Y_OUTER_HEIGHT 110
#define CARD_X_OUTER_WIDTH  100 

#define CARD_Y_INNER_HEIGHT (CARD_Y_OUTER_HEIGHT - (2*CARD_MARGIN)) 
#define CARD_X_INNER_WIDTH  (CARD_X_OUTER_WIDTH  - (2*CARD_MARGIN))

#define CARD_RANK_WIDTH       16 
#define CARD_RANK_HEIGHT      28 
#define CARD_RANK_OFFSET_X  (CARD_X_INNER_WIDTH/2 - CARD_RANK_WIDTH/2 - 1)
#define CARD_RANK_OFFSET_Y  (CARD_Y_INNER_HEIGHT/2 - CARD_RANK_HEIGHT/2 - 1)

/*****************************************************************
* Define the CARD Types
*****************************************************************/
/* Card Suits */
typedef enum 
{
    CARD_SUIT_HEART = 0,
    CARD_SUIT_DIAMOND,
    CARD_SUIT_CLUB,
    CARD_SUIT_SPADE,
} card_suit_t;

/* Card Ranks (values)*/
typedef enum 
{
    CARD_RANK_2 = '2',
    CARD_RANK_3 = '3',
    CARD_RANK_4 = '4',
    CARD_RANK_5 = '5',
    CARD_RANK_6 = '6',
    CARD_RANK_7 = '7',
    CARD_RANK_8 = '8',
    CARD_RANK_9 = '9',
    CARD_RANK_10 = 'T',
    CARD_RANK_J = 'J',
    CARD_RANK_Q = 'Q',
    CARD_RANK_K = 'K',
    CARD_RANK_A = 'A',
} card_rank_t;

/*****************************************************************
* Defines a coordinate on the LCD screen
*****************************************************************/
typedef struct
{
    uint16_t x;
    uint16_t y;
} coordinate_t;

/*****************************************************************
* A card needs to display both the suit and the rank.  
* The card_bitmap_t structure is used to store the information 
* needed to display either the suit or the rank of a card.
*****************************************************************/
typedef struct 
{
    uint8_t         *bitmap;
    uint16_t        width;
    uint16_t        height;
    uint16_t        fcolor;
    uint16_t        bcolor;
} card_bitmap_t;

/*****************************************************************
* Defines a card
*****************************************************************/
typedef struct 
{
   card_suit_t      suit;           /* Defines what suit the card is*/
   card_rank_t      rank;           /* Used to identify the value of the card */
   bool             hidden;         /* Should the value and suit be displayed or is it hidden */
   coordinate_t     center;         /* The center of the card */
   uint16_t         card_bcolor;    /* Added to HW03 to allow light sensor to determine card color*/
   uint16_t         border_color;   /* The color of the cards border */
} card_t;

/**
 * @brief 
 *  Draws the specified card 
 * @param card 
 */
bool card_draw(card_t *card);

 #endif