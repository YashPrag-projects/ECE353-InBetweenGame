/**
 * @file tutorial.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief Tutorial for the FreeRTOS Mutual Exclusion 
 * @version 0.1
 * @date 2026-07-21
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "main.h"
#include "lesson_config.h"

#if (LESSON_NUMBER == 8) && (LESSON_TYPE == TUTORIAL)
#include "rtos_common.h"
#include "rtos_tasks.h"

/* Macro definitions for task parameters */

#define TASK_CB_TEST_STACK_SIZE      (5*configMINIMAL_STACK_SIZE)
#define TASK_CB_TEST_PRIORITY        (tskIDLE_PRIORITY + 2)

/******************************************************************************
 * Global variables                                                           
 ******************************************************************************/
static char LESSON_NAME[] = "Tutorial 08 -- FreeRTOS Circular Buffers";

static circular_buffer_t circular_buffer;

/* Handle for Tutorial Random Number Generator */
static cyhal_trng_t trng_obj;

/*Array to hold the random values */
static uint8_t random_values[CIRCULAR_BUFFER_SIZE];
static uint8_t values_removed[CIRCULAR_BUFFER_SIZE];

/******************************************************************************
 * Function prototypes 
 ******************************************************************************/
static void hw_init(void);
static void rtos_init_queues(void);
static void rtos_init_mutexes(void);
static void rtos_init_event_groups(void);

static void rtos_register_gatekeeper_tasks(void);
static void rtos_register_application_tasks(void);

static void task_application_cb_test(void *pvParameters);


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
    /* Console UART, SPI, and I2C Interfaces have already been initialized as part of the UW BSP initialization */

    /* Initialize the Random Number Generator */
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
}


/******************************************************************************
 * The registration of Gatekeeper tasks is done in this function.   
 ******************************************************************************/
static void rtos_register_gatekeeper_tasks(void)
{
    /* Create the Console Tasks */
    if(!register_task_console()) {
        // Handle error
        printf("Failed to register console task\n");
        while(1);
    }
}

/******************************************************************************
 * The registration Application Tasks is done in this function.
 ******************************************************************************/
static void rtos_register_application_tasks(void)
{
    /* Create the Application Tasks */
    xTaskCreate(
        task_application_cb_test,
        "CBTest",
        TASK_CB_TEST_STACK_SIZE,
        NULL,
        TASK_CB_TEST_PRIORITY,
        NULL
    );
}



/******************************************************************************
 * A a random number of values to the circular buffer.
 * If the circular buffer does not have enough space to add the values, the function
 * will return false.  
 ******************************************************************************/
static bool add_random_values(circular_buffer_t *buffer, uint8_t values[], uint32_t num_values)
{
    cb_status_t status;
    bool success = true;

    if(num_values > CIRCULAR_BUFFER_SIZE)
    {
        return false;
    }

    /* create the random values */
    for(uint32_t i = 0; i < num_values; i++)
    {
        values[i] = (uint8_t)(cyhal_trng_generate(&trng_obj) % 256);
    }


    /* Add the random values to the circular buffer */
    for(uint32_t i = 0; i < num_values; i++)
    {
        uint8_t write_value = values[i];
        status = circular_buffer_add(buffer, write_value);
        if(status != CB_SUCCESS)
        {
            success = false;
            break;
        }
    }

    return success;
}

/******************************************************************************
 * Remove a number of values from the circular buffer.  If the requested number 
 * of values cannot be removed, the function will return false.
 *******************************************************************************/
static bool remove_values(circular_buffer_t *buffer, uint8_t values[], uint32_t num_values)
{
    cb_status_t status;
    bool success = true;

    if(num_values > CIRCULAR_BUFFER_SIZE)
    {
        return false;
    }

    /* Remove the values from the circular buffer */
    for(uint32_t i = 0; i < num_values; i++)
    {
        uint8_t read_value = 0;

        status = circular_buffer_remove(buffer, (char *)&read_value);
        values[i] = read_value;
        if(status != CB_SUCCESS)
        {
            success = false;
            break;
        }
    }

    return success;
}

/**
 * @brief Application task for testing the circular buffer.
 * 
 * @param pvParameters 
 * @return Application 
 */
static void task_application_cb_test(void *pvParameters)
{
    int8_t data_block_size = 20;
    int16_t total_bytes_written = 0;
    int8_t loop_count = 0;
    while(1)
    {

        printf("Starting Circular Buffer Test\r\n");

        while(total_bytes_written < 1000)
        {
            printf("\tStarting Loop %d\r\n", loop_count);

            /* Randomly generate a data_block_size from 1 to 64*/
            data_block_size = (int8_t)(cyhal_trng_generate(&trng_obj) % 64) + 1;

            printf("\tData Block Size: %d\n", data_block_size);

            /* Add values to the circular buffer*/
            if(!add_random_values(&circular_buffer, random_values, data_block_size))
            {
                printf("\tError adding values to circular buffer\r\n");
                vTaskSuspend(NULL);
            }

            total_bytes_written += data_block_size;

            /* Remove values from the circular buffer */
            if(!remove_values(&circular_buffer, values_removed, data_block_size))
            {
                printf("\tError removing values from circular buffer\r\n");
                vTaskSuspend(NULL);
            }

            /* Compare the values added to the values removed */
            for(uint32_t i = 0; i < data_block_size; i++)
            {
                if(random_values[i] != values_removed[i])
                {
                    printf("\tError: Values added to circular buffer do not match values removed from circular buffer\r\n");
                    vTaskSuspend(NULL);
                }
            }   

            loop_count++;
        }

        printf("Testing Circular Buffer Full and Empty Conditions\r\n");
        /* Fill Up the circular buffer */
        if(add_random_values(&circular_buffer, random_values, CIRCULAR_BUFFER_SIZE) != true)
        {
            printf("\tError: Error filling up circular buffer\r\n");
            vTaskSuspend(NULL);
        }
        printf("\tCircular buffer is full\r\n");

        /* Test to see that adding additional data fails*/
        if(circular_buffer_add(&circular_buffer, 'A') != CB_FULL)
        {
            printf("\tError: Adding data to a full circular buffer did not fail\r\n");
            vTaskSuspend(NULL);
        }
        else
        {
            printf("\tAdding data to a full circular buffer failed as expected\r\n");
        }

        printf("\tRemoving all data from circular buffer\r\n");
        /* Remove all the data from the circular buffer */
        if(!remove_values(&circular_buffer, values_removed, CIRCULAR_BUFFER_SIZE))
        {
            printf("\tError: Error removing values from circular buffer\r\n");
            vTaskSuspend(NULL);
        }
        printf("\tAll data removed from circular buffer\r\n");

        /* Test to see that the circular buffer is now empty */
        if(circular_buffer_empty(&circular_buffer) != true)
        {
            printf("\tError: Circular buffer is not empty after removing all values\r\n");
            vTaskSuspend(NULL);
        }
        else
        {
            printf("\tCircular buffer is empty as expected\r\n");
        }

        printf("Circular buffer test passed\r\n");
        vTaskSuspend(NULL);

    }
}   

#endif
