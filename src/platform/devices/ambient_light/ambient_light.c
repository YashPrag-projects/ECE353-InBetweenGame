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

/* Reset the ambient light sensor */
bool ambient_light_reset(void)
{
    /* Validate that the sensor is present */

    /* Reset the sensor */

    /* Delay 100mS for the sensor to reset */

    /* Set the sensor to ALS mode */
    
    /* Delay 100mS */

    return true;
}

/* Get the manufacturer ID of the ambient light sensor */
bool ambient_light_get_manufacturer_id(uint8_t *manufacturer_id)
{
    return true;
}

/* Read the ambient light level from channel 0 */
bool ambient_light_read_ch0( uint16_t *ch0)
{
    return true;
}

/* Read the ambient light level from channel 1 */
bool ambient_light_read_ch1( uint16_t *ch1)
{
    return true;

}

bool ambient_light_new_data_available(void)
{
    return true;
}

bool hw_init_ambient_light(void)
{
    return ambient_light_reset();
}