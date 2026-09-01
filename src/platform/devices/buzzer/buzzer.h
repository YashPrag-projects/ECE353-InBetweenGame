/**
 * @file buzzer.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef BUZZER_H_
#define BUZZER_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Initializes the buzzer
 * 
 * @return true 
 * @return false 
 */
bool hw_init_buzzer(void);

/**
 * @brief Turns the buzzer on
 * 
 * @return true 
 * @return false 
 */
bool buzzer_on(void);

/**
 * @brief Turns the buzzer off
 * 
 * @return true 
 * @return false 
 */
bool buzzer_off(void);

/**
 * @brief Sets the frequency of the buzzer
 * 
 * @param frequency The frequency to set
 * @return true 
 * @return false 
 */
bool buzzer_set_frequency(uint32_t frequency);

#endif /* BUZZER_H_ */
