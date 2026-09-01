/**
 * @file imu.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "imu.h"
#include "spi.h"
#include "bsp.h"
#include "platform_hal.h"

/**
 * @brief Write a value to an IMU register
 * 
 * @param reg 
 * @param value 
 */
static void imu_write_reg(uint8_t reg, uint8_t value)
{
}

/**
 * @brief Read a value from an IMU register
 * 
 * @param reg 
 * @return uint8_t 
 */
static uint8_t imu_read_reg(uint8_t reg)
{
    return 0;
}


/**
 * @brief Read multiple values from IMU registers
 * 
 * @param start_reg 
 * @param buffer 
 * @param length 
 */
static void MAYBE_UNUSED imu_read_multi(uint8_t start_reg, uint8_t *buffer, size_t length)
{
    if(length == 0) return;

    for(size_t i = 0; i < length; i++)
    {
        buffer[i] = imu_read_reg(start_reg + i);
    }
}

/**
 * @brief Initialize the IMU
 * This function assumes that the SPI interface has already been initialized. 
 * @return true 
 * @return false 
 */
bool hw_init_imu(void)
{
    /* Initialize the IMU CS Pin*/
    cyhal_gpio_init(BSP_PIN_IMU_CS, CYHAL_GPIO_DIR_OUTPUT, CYHAL_GPIO_DRIVE_STRONG, 1);

    cyhal_system_delay_ms(15); // Wait for IMU to power up

    /* Check WHO_AM_I register */
    uint8_t who_am_i = imu_read_reg(IMU_REG_WHO_AM_I);
    if(who_am_i != IMU_WHO_AM_I_ID) // Expected device ID
    {
        return false; // Initialization failed
    }

    // Reset the IMU
    //platform_imu_write_reg(spi_obj, cs_pin, IMU_REG_CTRL3_C, 0x01); // CTRL3_C register
    imu_write_reg(IMU_REG_CTRL3_C, 0x44); // CTRL3_C register

    // Wait for the reset to complete
    do
    {
        cyhal_system_delay_ms(1);
    } while (imu_read_reg(IMU_REG_CTRL3_C) & 0x01);

    imu_write_reg( IMU_REG_CTRL1_XL, ODR_104HZ | FS_XL_2G); // CTRL1_XL: ODR = 104 Hz, FS = ±2g
    imu_write_reg( IMU_REG_CTRL2_G, ODR_104HZ | FS_G_250DPS); // CTRL2_G: ODR = 104 Hz, FS = ±250 dps
    imu_write_reg( IMU_REG_CTRL3_C, 0x44); // CTRL3_C: IF_INC = 1 (auto-increment register address) 

    return true; // Initialization successful
}

/**
 * @brief Read accelerometer data
 * 
 * @param ax 
 * @param ay 
 * @param az 
 */
void imu_read_accel(float *ax, float *ay, float *az)
{
}

/**
 * @brief Read gyroscope data
 * 
 * @param gx 
 * @param gy 
 * @param gz 
 */
void imu_read_gyro(float *gx, float *gy, float *gz)
{
}
