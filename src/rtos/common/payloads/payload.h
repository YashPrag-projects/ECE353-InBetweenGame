/**
 * @file payload.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2026-06-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef PAYLOAD_H_
#define PAYLOAD_H_

#include "lesson_config.h"
#if defined(ENABLE_FREERTOS_ECE353)

#include "freertos_support.h"
#include "payload_ambient_light.h"
#include "payload_buzzer.h"
#include "payload_cap_touch.h"
#include "payload_eeprom.h"
#include "payload_imu.h"
#include "payload_io_expander.h"
#include "payload_joystick.h"
#include "payload_lcd.h"
#include "payload_temp_sensor.h"

typedef enum
{
    PAYLOAD_TYPE_NONE = 0,
    PAYLOAD_TYPE_BUZZER,
    PAYLOAD_TYPE_LCD,
    PAYLOAD_TYPE_JOYSTICK,
    PAYLOAD_TYPE_IOEXPANDER,
    PAYLOAD_TYPE_EEPROM,
    PAYLOAD_TYPE_AMBIENT_LIGHT
} payload_type_t;

typedef struct
{
    payload_type_t type; // Type of payload
    union {
        payload_buzzer_t buzzer;
        payload_lcd_t lcd;
        payload_joystick_t joystick;
        payload_io_expander_t io_expander;
        payload_eeprom_t eeprom;
        payload_ambient_light_t amb_light;
    };

    QueueHandle_t response_queue; // Queue for sending responses back to the sender

} sensor_payload_t;

#endif
#endif /* PAYLOAD_H_ */