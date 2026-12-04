#include "task_lcd.h"
#include "between.h"

#if defined(ENABLE_FREERTOS_ECE353)

/******************************************************************************/
/* Global Variables                                                           */
/******************************************************************************/
QueueHandle_t xQueue_LCD = NULL;

/* Created in the main file. The gatekeeper holds it while drawing so the CLI's
 * LCD commands (which still draw directly) can't draw at the same time. */
extern SemaphoreHandle_t LCD_Mutex;

/******************************************************************************/
/* Public Function Definitions                                                */
/******************************************************************************/

/**
 * @brief
 * LCD gatekeeper. This is the only task the game uses to draw on the LCD.
 */
void task_lcd(void *arg)
{
    sensor_payload_t payload;

    (void)arg;

    while(1)
    {
        if (xQueueReceive(xQueue_LCD, &payload, portMAX_DELAY) == pdTRUE) {
            xSemaphoreTake(LCD_Mutex, portMAX_DELAY);

            switch (payload.lcd.cmd) {
                case LCD_CMD_CLEAR_SCREEN:
                    lcd_clear_screen(payload.lcd.bcolor);
                    break;

                case LCD_CMD_DRAW_RECTANGLE:
                    lcd_clear_screen(payload.lcd.bcolor);

                    /* Outer border rectangle */
                    lcd_draw_rectangle(payload.lcd.x, payload.lcd.y,
                                       payload.lcd.width, payload.lcd.height,
                                       payload.lcd.fcolor, payload.lcd.centered);
                    break;

                case LCD_CMD_DRAW_STRING:
                    lcd_draw_string((char *)payload.lcd.string,
                                    payload.lcd.x, payload.lcd.y,
                                    payload.lcd.fcolor, payload.lcd.bcolor);
                    break;

                case LCD_CMD_DRAW_CARD: {
                    card_t card =
                    {
                        .suit         = (card_suit_t)payload.lcd.card_suit,
                        .rank         = (card_rank_t)payload.lcd.card_rank,
                        .hidden       = false,
                        .card_bcolor  = LCD_COLOR_WHITE,
                        .border_color = LCD_COLOR_BLUE,
                    };

                    between_render_card(&card, (between_card_location_t)payload.lcd.card_location);
                    break;
                }

                case LCD_CMD_DRAW_START_SCREEN:
                    between_render_start_screen();
                    break;

                case LCD_CMD_SET_BRIGHTNESS:
                    lcd_set_brightness(payload.lcd.brightness);
                    break;

                default:
                    break;
            }

            xSemaphoreGive(LCD_Mutex);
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
        "LCD",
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