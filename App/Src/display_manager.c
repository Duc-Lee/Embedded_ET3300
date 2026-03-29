#include "display_manager.h"
#include "../Modules/LCD_I2C/lcd_i2c.h"
#include <stdio.h>

/* Buffer hiển thị: Tối đa 16 ký tự + null terminator */
static char lcd_buf[17];

/**
 * @brief Khởi tạo và hiển thị màn hình chào hệ thống
 */
void DisplayManager_Init(void) {
    LCD_I2C_Init();
    LCD_I2C_Clear();

    LCD_I2C_SetCursor(0, 0);
    LCD_I2C_SendStr("  FIRE  GUARD   ");
    LCD_I2C_SetCursor(1, 0);
    LCD_I2C_SendStr("   AI  v1.0     ");
    HAL_Delay(2000);

    LCD_I2C_Clear();
    LCD_I2C_SetCursor(0, 0);
    LCD_I2C_SendStr("Initializing... ");
    HAL_Delay(1000);
    LCD_I2C_Clear();
}

/**
 * @brief Cập nhật thông số môi trường lên LCD
 * Dòng 1: T:28.5C  H:65.0%
 * Dòng 2: Smoke:12%  OK
 */
void DisplayManager_Update(Display_Data_t *display_data) {
    /* Dòng 1: Nhiệt độ và Độ ẩm */
    LCD_I2C_SetCursor(0, 0);
    snprintf(lcd_buf, sizeof(lcd_buf), "T:%4.1fC H:%3.0f%%",
             display_data->temp,
             display_data->humi);
    LCD_I2C_SendStr(lcd_buf);

    /* Dòng 2: Nồng độ khói và Trạng thái AI */
    LCD_I2C_SetCursor(1, 0);
    const char *status_str;
    switch (display_data->status) {
        case FIRE_SAFE:    status_str = "OK  "; break;
        case FIRE_WARNING: status_str = "WARN"; break;
        case FIRE_DANGER:  status_str = "FIRE"; break;
        default:           status_str = "----"; break;
    }
    snprintf(lcd_buf, sizeof(lcd_buf), "Smoke:%3.0f%% [%s]",
             display_data->smoke_pct,
             status_str);
    LCD_I2C_SendStr(lcd_buf);
}

/**
 * @brief Hiển thị màn hình cảnh báo toàn màn hình
 */
void DisplayManager_ShowAlert(Fire_Status_t status) {
    LCD_I2C_Clear();
    switch (status) {
        case FIRE_WARNING:
            LCD_I2C_SetCursor(0, 0);
            LCD_I2C_SendStr("!! CANH BAO  !!");
            LCD_I2C_SetCursor(1, 0);
            LCD_I2C_SendStr("Nguy co chay...  ");
            break;

        case FIRE_DANGER:
            LCD_I2C_SetCursor(0, 0);
            LCD_I2C_SendStr("!!! NGUY HIEM!!!");
            LCD_I2C_SetCursor(1, 0);
            LCD_I2C_SendStr("*** CHAY !!!  **");
            break;

        default:
            break;
    }
}
