/**
 * @file ambient_light.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "ambient_light.h"
#include "platform_hal.h"
#include "bsp.h"
#include "i2c.h"

/* Get the manufacturer ID of the ambient light sensor */
bool ambient_light_get_manufacturer_id(uint8_t *manufacturer_id)
{
    return i2c_read_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_MANUFAC_ID, manufacturer_id);
}

/* Reset the ambient light sensor */
bool ambient_light_reset(void)
{
    uint8_t id;

    /* Validate that the sensor is present */
    if (!ambient_light_get_manufacturer_id(&id) || id != ALS_MANUFACTURER_ID) {
        return false;
    }

    /* Reset the sensor */
    if (!i2c_write_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_CONTR, ALS_REG_CONTR_SW_RESET)) {
        return false;
    }

    /* Delay 100mS for the sensor to reset */
    cyhal_system_delay_ms(100);

    /* Set the sensor to ALS mode */
    if (!i2c_write_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_CONTR, ALS_REG_CONTR_ALS_MODE)) {
        return false;
    }

    /* Delay 100mS */
    cyhal_system_delay_ms(100);

    return true;
}

/* Read the ambient light level from channel 0 */
bool ambient_light_read_ch0(uint16_t *ch0)
{
    uint8_t low, high;

    if (!i2c_read_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_ALS_DATA_CH0_0, &low) ||
        !i2c_read_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_ALS_DATA_CH0_1, &high)) {
        return false;
    }

    *ch0 = ((uint16_t)high << 8) | low;
    return true;
}

bool ambient_light_read_ch1(uint16_t *ch1)
{
    uint8_t ch1_low, ch1_high, ch0_low, ch0_high;

    if (!i2c_read_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_ALS_DATA_CH1_0, &ch1_low)  ||
        !i2c_read_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_ALS_DATA_CH1_1, &ch1_high) ||
        !i2c_read_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_ALS_DATA_CH0_0, &ch0_low)  ||
        !i2c_read_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_ALS_DATA_CH0_1, &ch0_high)) {
        return false;
    }

    (void)ch0_low;     /* read only to unlock the data registers */
    (void)ch0_high;

    *ch1 = ((uint16_t)ch1_high << 8) | ch1_low;
    return true;
}

bool ambient_light_new_data_available(void)
{
    uint8_t status;

    if (!i2c_read_u8(AMBIENT_LIGHT_SUBORDINATE_ADDR, ALS_REG_ALS_STATUS, &status)) {
        return false;
    }
    return (status & ALS_REG_STATUS_NEW_DATA) != 0;
}

bool hw_init_ambient_light(void)
{
    return ambient_light_reset();
}