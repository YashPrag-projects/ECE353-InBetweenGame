#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 14 || LESSON_NUMBER == 15) && (LESSON_TYPE == EXERCISE)
#include "rtos_common.h"
#include "rtos_tasks.h"

/* Macro definitions for task parameters */
#define TASK_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_PRIORITY        (tskIDLE_PRIORITY + 1)

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Exercise 14 -- FreeRTOS I2C";

static SemaphoreHandle_t i2c_mutex;
QueueHandle_t xQueue_SystemControl_Response = NULL;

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
}

/******************************************************************************
 * Any Non-Gatekeeper RTOS Queues should be initialized in this function. 
 ******************************************************************************/
static void rtos_init_queues(void)
{
    xQueue_SystemControl_Response = xQueueCreate(1, sizeof(sensor_payload_t));
}

/******************************************************************************
 * ALL RTOS Mutexes should be initialized in this function.
 ******************************************************************************/
static void rtos_init_mutexes(void)
{
    i2c_mutex = xSemaphoreCreateMutex();

    if(i2c_mutex == NULL)
    {
        /* The mutex was not created successfully.  Loop indefinitely */
        while(1);
    }

    xSemaphoreGive(i2c_mutex);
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
    register_task_io_expander(i2c_mutex);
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
    uint8_t led_bit_mask  = 0x01;

    sensor_payload_t request;

    //hw_init_io_expander();
    (void)param; // Unused parameter

    request.type = PAYLOAD_TYPE_IOEXPANDER;
    request.io_expander.cmd = IO_EXPANDER_CMD_WRITE;
    request.response_queue = xQueue_SystemControl_Response;

    request.io_expander.value = led_bit_mask;

    while (1)
    {

        if (xQueueSend(xQueue_IO_Expander, &request, portMAX_DELAY) != pdTRUE)
        {
            task_console_printf("Error: failed to send IO Expander request\n\r");
            continue;
        }


        //io_expander_write(led_bit_mask);

        vTaskDelay(pdMS_TO_TICKS(500));

        request.io_expander.value = (request.io_expander.value << 1);

        if (request.io_expander.value > 0x40) {
            request.io_expander.value = 0x01;
        }
    }
}   


#endif