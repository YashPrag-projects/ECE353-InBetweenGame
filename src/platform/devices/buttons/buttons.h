/**
 * @file buttons.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #ifndef BUTTONS_H_
 #define BUTTONS_H_

 #include <stdint.h>
 #include <stdbool.h>

 bool hw_init_buttons(void);

 bool buttons_sw1_pressed(void);

 bool buttons_sw2_pressed(void);
 
 bool buttons_sw3_pressed(void);

 #endif /* BUTTONS_H_ */