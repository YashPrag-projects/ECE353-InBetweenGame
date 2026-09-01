/******************************************************************************
 * platform_hal.h
 *
 * Internal HAL include file for platform drivers.
 *
 * This file centralizes all cyhal and BSP includes so that individual
 * interface drivers (spi, i2c, adc, etc.) do not need to include them
 * directly.
 *
 * NOTE:
 *  - This file is intended ONLY for use inside platform/interface .c files
 *  - Do NOT include this file in application code
 ******************************************************************************/
#ifndef PLATFORM_HAL_H_
#define PLATFORM_HAL_H_

/* Core HAL + BSP */
#include "cyhal.h"
#include "cybsp.h"

/* Specific peripheral headers (explicit for clarity) */
#include "cyhal_gpio.h"
#include "cyhal_spi.h"
#include "cyhal_i2c.h"
#include "cyhal_uart.h"
#include "cyhal_pwm.h"
#include "cyhal_adc.h"
#include "cyhal_timer.h"

/* Common utilities */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

/* Optional: assert/debug */
#include <assert.h>

/******************************************************************************
 * Optional helper macros (keep simple for teaching)
 ******************************************************************************/

#if defined(__GNUC__) || defined(__clang__)
#define MAYBE_UNUSED __attribute__((unused))
#else
#define MAYBE_UNUSED
#endif

/* Basic error check (can expand later) */
#define HAL_CHECK(status)  assert((status) == CY_RSLT_SUCCESS)

#endif /* PLATFORM_HAL_H_ */