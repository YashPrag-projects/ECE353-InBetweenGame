/**
 * @file lesson_config.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef LESSON_CONFIG_H_
#define LESSON_CONFIG_H_

#define TUTORIAL 0
#define EXERCISE 1
#define HOMEWORK 2

#define LESSON_NUMBER     14
#define LESSON_TYPE       EXERCISE 

#if (LESSON_NUMBER >= 5) || ((LESSON_TYPE == HOMEWORK) && (LESSON_NUMBER >= 2))
#define ENABLE_FREERTOS_ECE353
#else
#undef ENABLE_FREERTOS_ECE353
#endif

/* Function prototype */
void application_start(void);

#endif /* LESSON_CONFIG_H_ */