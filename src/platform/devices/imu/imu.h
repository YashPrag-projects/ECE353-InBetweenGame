/**
 * @file imu.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef IMU_H_
#define IMU_H_

#include <stdbool.h>
#include <stdint.h>

// IMU register addresses
#define IMU_REG_CTRL1_XL     0x10  // Accelerometer control
#define IMU_REG_CTRL2_G      0x11  // Gyroscope control
#define IMU_REG_OUTX_L_G     0x22  // Gyro output start
#define IMU_REG_OUTX_H_G     0x23
#define IMU_REG_OUTY_L_G     0x24
#define IMU_REG_OUTY_H_G     0x25
#define IMU_REG_OUTZ_L_G     0x26
#define IMU_REG_OUTZ_H_G     0x27
#define IMU_REG_OUTX_L_XL    0x28  // Accel X output low byte
#define IMU_REG_OUTX_H_XL    0x29  // Accel X output high byte
#define IMU_REG_OUTY_L_XL    0x2A  // Accel Y output low byte
#define IMU_REG_OUTY_H_XL    0x2B  // Accel Y output high byte
#define IMU_REG_OUTZ_L_XL    0x2C  // Accel Z output low byte
#define IMU_REG_OUTZ_H_XL    0x2D  // Accel Z output high byte
#define IMU_REG_WHO_AM_I     0x0F  // Device ID
#define IMU_REG_CTRL3_C      0x12  // Control register 3

#if 0
#define IMU_WHO_AM_I_ID     0x6C  // Expected device ID
#else
#define IMU_WHO_AM_I_ID     0x6A  // Expected device ID
#endif

#define ODR_104HZ    0x40  // Output data rate = 104 Hz
#define FS_XL_2G     0x00  // ±2g
#define FS_G_250DPS  0x00  // ±250 dps

// Conversion factors
#define ACCEL_SENS_2G   (2.0f / 32768.0f)   // g/LSB
#define GYRO_SENS_250DPS (250.0f / 32768.0f) // dps/LSB

bool hw_init_imu(void);
void imu_read_accel(float *ax, float *ay, float *az);
void imu_read_gyro(float *gx, float *gy, float *gz);

#endif
