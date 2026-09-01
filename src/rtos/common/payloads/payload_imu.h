 /**
 * @file payload_imu.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #ifndef PAYLOAD_IMU_H_
 #define PAYLOAD_IMU_H_

 #include <stdint.h>
 #include <stdbool.h>
 #include "joystick.h"

 typedef enum 
 {
     IMU_CMD_NONE = 0,
     IMU_CMD_READ_ACCELERATION,
     IMU_CMD_READ_GYROSCOPE,
 } imu_cmd_t;

 typedef struct
 {
    imu_cmd_t cmd;  // Type of imu command
    float x_dir;    // Acceleration in the X direction
    float y_dir;    // Acceleration in the Y direction
    float z_dir;    // Acceleration in the Z direction
 } payload_imu_t;
 #endif