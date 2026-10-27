/**
 * @file payload_buzzer.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-21
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #ifndef PAYLOAD_BUZZER_H_
 #define PAYLOAD_BUZZER_H_

 #include <stdint.h>
 #include <stdbool.h>
 #include "buzzer.h"

 typedef enum 
 {
     BUZZER_CMD_NONE = 0,
     BUZZER_CMD_SET_FREQUENCY,
     BUZZER_CMD_START,
     BUZZER_CMD_STOP
 } buzzer_cmd_t;

 typedef struct
 {
    buzzer_cmd_t cmd;                 // Type of joystick command
    uint32_t frequency;               // Frequency of the buzzer
 } payload_buzzer_t;
 #endif