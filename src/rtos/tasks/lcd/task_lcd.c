/**
 * @file task_lcd.c
 * @author Joe Krachey (joe.krachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-07-08
 * 
 * 
 */
 #include "task_lcd.h"

#if defined(ENABLE_FREERTOS_ECE353)

/******************************************************************************/
/* Function Declarations                                                      */
/******************************************************************************/

/******************************************************************************/
/* Global Variables                                                           */
/******************************************************************************/
QueueHandle_t xQueue_LCD = NULL;
/******************************************************************************/
/* Static Function Definitions                                                */
/******************************************************************************/

/******************************************************************************/
/* Public Function Definitions                                                */
/******************************************************************************/

void task_lcd(void *arg)
 {
    sensor_payload_t payload;

    while(1)
    {
        if (xQueueReceive(xQueue_LCD, &payload, portMAX_DELAY) == pdTRUE) {
            switch (payload.lcd.cmd) {
                case LCD_CMD_CLEAR_SCREEN:
                    lcd_clear_screen(0xFFFF);
                    break;
                case LCD_CMD_DRAW_RECTANGLE:
                    uint16_t innerWidth = payload.lcd.width - 8;
                    uint16_t innerHeight = payload.lcd.height - 8;

                    lcd_clear_screen(payload.lcd.bcolor);

                    /* Outer border rectangle — stays whatever border_color the caller set (blue) */
                    lcd_draw_rectangle(payload.lcd.x, payload.lcd.y,
                                        payload.lcd.width, payload.lcd.height,
                                        payload.lcd.fcolor, payload.lcd.centered);

                    /* Inner face rectangle 
                    lcd_draw_rectangle(payload.lcd.x, payload.lcd.y,
                                        innerWidth, innerHeight,
                                        payload.lcd.fcolor, payload.lcd.centered);
                    */
                    break;
                case LCD_CMD_DRAW_STRING:
                    lcd_draw_string(payload.lcd.string, payload.lcd.x, payload.lcd.y, payload.lcd.fcolor, payload.lcd.bcolor);
                    break;
                default:
                    break;
            }
        }
    }
}

bool register_task_lcd(void)
{
    xQueue_LCD = xQueueCreate(1, sizeof(sensor_payload_t));
    if (xQueue_LCD == NULL) {
        return false;
    }

    BaseType_t ret = xTaskCreate(
        task_lcd,
        "Buzzer",
        TASK_LCD_STACK_SIZE,
        NULL,
        TASK_LCD_PRIORITY,
        NULL
    );

    if (ret != pdPASS) {
        return false;
    }

    return true;
}

#endif /* ENABLE_FREERTOS_ECE353 */
