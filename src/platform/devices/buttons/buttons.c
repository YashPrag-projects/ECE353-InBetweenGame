/**
 * @file buttons.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "buttons.h"
#include "bsp.h"
#include "cy_result.h"
#include "platform_hal.h"

/**
 * @brief Initialize the buttons (SW1 and SW2)
 * 
 * @return true 
 * @return false 
 */
bool hw_init_buttons(void)
{
    cy_rslt_t rslt;
    cy_rslt_t gslt;
    cy_rslt_t bslt;

    // Initialize SW1
    rslt = cyhal_gpio_init(BSP_PIN_BUTTON_1,  CYHAL_GPIO_DIR_INPUT, CYHAL_GPIO_DRIVE_NONE, true);
    if (rslt != CY_RSLT_SUCCESS) {
        return false;
    }

    // Initialize SW2
    gslt = cyhal_gpio_init(BSP_PIN_BUTTON_2,  CYHAL_GPIO_DIR_INPUT, CYHAL_GPIO_DRIVE_NONE, true);
    if (gslt != CY_RSLT_SUCCESS) {
        return false;
    }

    // Initialize SW3
    bslt = cyhal_gpio_init(BSP_PIN_BUTTON_3,  CYHAL_GPIO_DIR_INPUT, CYHAL_GPIO_DRIVE_NONE, true);
    if (bslt != CY_RSLT_SUCCESS) {
        return false;
    }

    return true;
}

/**
 * @brief Check if SW1 is pressed
 * 
 * @return true 
 * @return false 
 */
bool buttons_sw1_pressed(void)
{
    return (GPIO_PRT6->IN & (1 << 3)) == 0;
}

/**
 * @brief Check if SW2 is pressed
 * 
 * @return true 
 * @return false 
 */
bool buttons_sw2_pressed(void)
{
    return (GPIO_PRT6->IN & (1 << 4)) == 0;
}

/**
 * @brief Check if SW3 is pressed
 * 
 * @return true 
 * @return false 
 */
bool buttons_sw3_pressed(void)
{
    return (GPIO_PRT6->IN & (1 << 5)) == 0;
}
