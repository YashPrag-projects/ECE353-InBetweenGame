/**
 * @file cli.h
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-21
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #ifndef CLI_H_
 #define CLI_H_

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include <stdint.h>
 #include <math.h>
 #include <stdbool.h>
 #include <errno.h>
 #include "rtos_common.h"

 extern QueueHandle_t cli_response_queue;

 /* Define the CLI command handler type */
 typedef void (*cli_command_handler_t)(char *args);

 /* Define the CLI command structure */
 typedef struct cli_command
 {
     const char *command;
     const char *help;
     cli_command_handler_t handler;
 } cli_command_t;

 bool cli_process_command(char *command);

 void cli_print_help(void);


 #endif