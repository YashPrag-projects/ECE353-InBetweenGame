#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 13) && (LESSON_TYPE == EXERCISE)
#include "rtos_common.h"
#include "rtos_tasks.h"

/* Macro definitions for task parameters */
#define TASK_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY        (tskIDLE_PRIORITY + 1)

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 13 -- FreeRTOS SPI";

static cyhal_trng_t trng_obj;

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_init_event_groups(void);

static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);

static void task_system_control(void *param);

/******************************************************************************
 * Used to initialize and start the system
 ******************************************************************************/
void  application_start(void)
{
    platform_print_banner(LESSON_NAME);

    /* Initialize hardware */
    hw_init();

    rtos_init_queues();
    rtos_init_mutexes();
    rtos_init_event_groups();

    rtos_register_gatekeeper_tasks();
    rtos_register_application_tasks();

    /* Create the tasks */
    vTaskStartScheduler();

    while(1)
    {
            /* The scheduler should never return, but if it does, loop indefinitely */
    };
}

/******************************************************************************
 * The initialization of the hardware is done in this function.  
 ******************************************************************************/
static void hw_init(void)
{
    hw_init_eeprom();

    cyhal_trng_init(&trng_obj);

}

/******************************************************************************
 * Any Non-Gatekeeper RTOS Queues should be initialized in this function. 
 ******************************************************************************/
static void rtos_init_queues(void)
{
}

/******************************************************************************
 * ALL RTOS Mutexes should be initialized in this function.
 ******************************************************************************/
static void rtos_init_mutexes(void)
{
}

/******************************************************************************
 * The initialization of RTOS Event Groups is done in this function.
 ******************************************************************************/
static void rtos_init_event_groups(void)
{
    rtos_events_init();
}


/******************************************************************************
 * The registration of Gatekeeper tasks is done in this function.   
 ******************************************************************************/
static void rtos_register_gatekeeper_tasks(void)
{
    register_task_console();
}

/******************************************************************************
 * The registration Application Tasks is done in this function.
 ******************************************************************************/
static void rtos_register_application_tasks(void)
{
    xTaskCreate(
        task_system_control,
        "System Control Task",
        TASK_STACK_SIZE,
        NULL,
        TASK_PRIORITY,
        NULL
    );
}

/******************************************************************************
 * System Control Task
 ******************************************************************************/
static void task_system_control(void *param)
{
    uint8_t data[20];
    uint8_t recieveData[20];
    uint16_t address[20];
    uint16_t offset = 0x00;
    bool pass = true;

    for (int i = 0; i < 20; i++) {
        data[i] = (uint8_t)cyhal_trng_generate(&trng_obj);
        address[i] = offset + i;
        eeprom_write_u8(address[i], data[i]);
    }

    for (int i = 0; i < 20; i++) {
        eeprom_read_u8(address[i], &recieveData[i]);
    }

    for (int i = 0; i < 20; i++) {
        if (recieveData[i] != data[i]) {
            pass = false;
            break;
        }
    }

    if (pass) {
        task_console_printf("EEPROM Test ... Passed\n\r");
    } else {
        task_console_printf("EEPROM Test ... Failed\n\r");
    }

    /* Suspend this task indefinitely */
    vTaskSuspend(NULL);

    while (1)
    {
    }
}   


#endif