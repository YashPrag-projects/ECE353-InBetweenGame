/**
 * @file joystick.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "joystick.h"
#include "bsp.h"
#include "platform_hal.h"

/*****************************************************************************/
/* Joystick Macros                                                           */
/*****************************************************************************/
#define JOYSTICK_MAX_VALUE          (0xFFFF)
#define JOYSTICK_LOWER_THRESHOLD    (0x4000) // 1/4 of the max value
#define JOYSTICK_UPPER_THRESHOLD    (0xC000) // 3/4 of the max value

/*****************************************************************************/
/* Joystick Global Variables                                                 */
/*****************************************************************************/
static cyhal_adc_t Joystick_ADC;
static cyhal_adc_channel_t Joystick_ADC_Chan_X;
static cyhal_adc_channel_t Joystick_ADC_Chan_Y;

const cyhal_adc_config_t ADC_Config = {
    .continuous_scanning = true, 
    .resolution = 12, 
    .average_count = 1, 
    .average_mode_flags = 0,
    .ext_vref_mv = 0,
    .vneg = CYHAL_ADC_VNEG_VREF,
    .vref = CYHAL_ADC_REF_VDDA_DIV_2,
    .ext_vref = NC,
    .is_bypassed = false,
    .bypass_pin = NC
};

const cyhal_adc_channel_config_t ADC_Channel_Config = { .enable_averaging = false, .min_acquisition_ns = 220, .enabled = true };

/*****************************************************************************/
/* Joystick Function Definitions                                             */
/*****************************************************************************/

/**
 * @brief Initializes the joystick by setting up the ADC channels for the X and Y axes.
 * 
 */
bool hw_init_joystick(void)
{
        cy_rslt_t rslt;

    /* Initialize ADC.*/
    rslt = cyhal_adc_init(&Joystick_ADC, BSP_PIN_JOYSTICK_X, NULL);
    if(rslt != CY_RSLT_SUCCESS)
    {
        return false; // If the initialization fails
    }

    /* Set the Reference Voltage to be VDDA */
    rslt = cyhal_adc_configure(&Joystick_ADC, &ADC_Config);
    if(rslt != CY_RSLT_SUCCESS)
    {
        return false; // If the configuration fails
    }


    /* Initialize X direction */
    rslt = cyhal_adc_channel_init_diff(
        &Joystick_ADC_Chan_X, 
        &Joystick_ADC, 
        BSP_PIN_JOYSTICK_X, 
        CYHAL_ADC_VNEG, 
        &ADC_Channel_Config
    );
    if(rslt != CY_RSLT_SUCCESS)
    {
        return false; // If the initialization fails, return the error code
    }

    /* Initialize Y direction */
    rslt = cyhal_adc_channel_init_diff(
        &Joystick_ADC_Chan_Y, 
        &Joystick_ADC, 
        BSP_PIN_JOYSTICK_Y, 
        CYHAL_ADC_VNEG, 
        &ADC_Channel_Config
    );

    if(rslt != CY_RSLT_SUCCESS)
    {
        return false; // If the initialization fails, return the error code
    }

    return true;
}


/**
 * @brief Reads the current position of the joystick and returns the x and y values. 
 * 
 * @param x Pointer to store the x-axis value
 * @param y Pointer to store the y-axis value
 * @return true if the read was successful, false otherwise
 */
bool joystick_read(uint16_t *x, uint16_t *y)
{
    if (x == NULL || y == NULL) {
        return false;
    }

    /* Read X direction */
    *x = cyhal_adc_read_u16(&Joystick_ADC_Chan_X);

    /* Read Y direction */
    *y = cyhal_adc_read_u16(&Joystick_ADC_Chan_Y);

    return true;
}


bool joystick_get_direction(joystick_direction_t *direction)
{
    uint16_t x,y;

    if (!joystick_read(&x, &y) || direction == NULL) {
        return false;
    }

    bool right = (x < JOYSTICK_LOWER_THRESHOLD);
    bool left  = (x > JOYSTICK_UPPER_THRESHOLD);
    bool down  = (y < JOYSTICK_LOWER_THRESHOLD);
    bool up    = (y > JOYSTICK_UPPER_THRESHOLD);
 
    if (up && left) {
        *direction = JOYSTICK_DIR_UP_LEFT;
    }
    else if (up && right) {
        *direction = JOYSTICK_DIR_UP_RIGHT;
    }
    else if (down && left) {
        *direction = JOYSTICK_DIR_DOWN_LEFT;
    }
    else if (down && right) {
        *direction = JOYSTICK_DIR_DOWN_RIGHT;
    }
    else if (up) {
        *direction = JOYSTICK_DIR_UP;
    }
    else if (down) {
        *direction = JOYSTICK_DIR_DOWN;
    }
    else if (left) {
        *direction = JOYSTICK_DIR_LEFT;
    }
    else if (right) {
        *direction = JOYSTICK_DIR_RIGHT;
    }
    else {
        *direction = JOYSTICK_DIR_CENTER;
    }

    return true;
}
