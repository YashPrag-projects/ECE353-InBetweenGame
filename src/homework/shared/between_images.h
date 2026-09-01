/**
 * @file between_images.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-08-17
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #ifndef _BETWEEN_IMAGES_H__
 #define _BETWEEN_IMAGES_H__

#include <stdint.h>

#define IMAGE_PIXELS_WIDTH_CLUB             73 
#define IMAGE_PIXELS_HEIGHT_CLUB            67 
#define IMAGE_PIXELS_WIDTH_SPADE            63 
#define IMAGE_PIXELS_HEIGHT_SPADE           77
#define IMAGE_PIXELS_WIDTH_HEART            65 
#define IMAGE_PIXELS_HEIGHT_HEART           68 
#define IMAGE_PIXELS_WIDTH_DIAMOND          61 
#define IMAGE_PIXELS_HEIGHT_DIAMOND         77
#define IMAGE_PIXELS_WIDTH_START_SCREEN     205
#define IMAGE_PIXELS_HEIGHT_START_SCREEN    234

extern const uint8_t IMAGE_BITMAP_CLUB[];
extern const uint8_t IMAGE_BITMAP_SPADE[];
extern const uint8_t IMAGE_BITMAP_HEART[];
extern const uint8_t IMAGE_BITMAP_DIAMOND[];
extern const uint8_t IMAGE_BITMAP_START_SCREEN[];

 #endif