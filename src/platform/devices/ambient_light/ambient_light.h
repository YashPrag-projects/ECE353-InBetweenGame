/**
 * @file ambient_light.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef AMBIENT_LIGHT_H
#define AMBIENT_LIGHT_H

#include <stdint.h>
#include <stdbool.h>

#define AMBIENT_LIGHT_SUBORDINATE_ADDR   0x00

#define ALS_REG_CONTR           0x80
#define ALS_REG_MEAS_RATE       0x85
#define ALS_REG_PART_ID         0x86
#define ALS_REG_MANUFAC_ID      0x87
#define ALS_REG_ALS_DATA_CH1_0  0x88
#define ALS_REG_ALS_DATA_CH1_1  0x89
#define ALS_REG_ALS_DATA_CH0_0  0x8A
#define ALS_REG_ALS_DATA_CH0_1  0x8B
#define ALS_REG_ALS_STATUS      0x8C

#define ALS_REG_CONTR_SW_RESET  (1 << 1)
#define ALS_REG_CONTR_ALS_MODE  (1 << 0)

#define ALS_REG_STATUS_NEW_DATA     (1 << 2)
#define ALS_REG_STATUS_VALID_DATA   (1 << 7)

#define ALS_MANUFACTURER_ID 0x05

/* Reset the ambient light sensor */
bool ambient_light_reset(void);

/* Get the manufacturer ID of the ambient light sensor */
bool ambient_light_get_manufacturer_id(uint8_t *manufacturer_id);

/* Read the ambient light level from channel 0 */
bool ambient_light_read_ch0( uint16_t *ch0);

/* Read the ambient light level from channel 1 */
bool ambient_light_read_ch1( uint16_t *ch1);

bool hw_init_ambient_light(void);

bool ambient_light_new_data_available(void);



#endif