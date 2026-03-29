#include "lcd_i2c.h"
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

/* =========================================
 * LCD 16x2 qua module I2C PCF8574
 * Địa chỉ I2C: 0x27 (Dịch trái 1 bit => 0x4E)
 * Chân STM32: SDA=PB7, SCL=PB6 (I2C1)
 * ========================================= */

/* Bit điều khiển LCD qua PCF8574 */
#define LCD_RS  (1 << 0)  /* Register Select */
#define LCD_EN  (1 << 2)  /* Enable */
#define LCD_BL  (1 << 3)  /* Backlight */

/* Gửi 1 byte qua I2C đến PCF8574 */
static void LCD_I2C_Write(uint8_t data) {
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, &data, 1, HAL_MAX_DELAY);
}

/* Tạo xung Enable để LCD chốt dữ liệu */
static void LCD_Toggle_Enable(uint8_t data) {
    HAL_Delay(1);
    LCD_I2C_Write(data | LCD_EN | LCD_BL);
    HAL_Delay(1);
    LCD_I2C_Write((data & ~LCD_EN) | LCD_BL);
    HAL_Delay(1);
}

/* Gửi 4-bit (nibble) qua I2C */
static void LCD_Send_Nibble(uint8_t nibble, uint8_t mode) {
    uint8_t data = (nibble & 0xF0) | mode | LCD_BL;
    LCD_I2C_Write(data);
    LCD_Toggle_Enable(data);
}

/* Gửi lệnh (Command) hoặc dữ liệu (Data) */
static void LCD_Send_Byte(uint8_t byte, uint8_t mode) {
    LCD_Send_Nibble(byte & 0xF0, mode);
    LCD_Send_Nibble((byte << 4) & 0xF0, mode);
}

/**
 * @brief Khởi tạo LCD 16x2 ở chế độ 4-bit, 2 dòng
 */
void LCD_I2C_Init(void) {
    HAL_Delay(50); /* Chờ nguồn LCD ổn định */

    /* Chuỗi khởi tạo theo datasheet HD44780 */
    LCD_Send_Nibble(0x30, 0); HAL_Delay(5);
    LCD_Send_Nibble(0x30, 0); HAL_Delay(1);
    LCD_Send_Nibble(0x30, 0); HAL_Delay(1);
    LCD_Send_Nibble(0x20, 0); /* Chuyển sang chế độ 4-bit */

    LCD_Send_Byte(0x28, 0);   /* Function Set: 4-bit, 2 Line, 5x8 Dots */
    LCD_Send_Byte(0x0C, 0);   /* Display ON, Cursor OFF, Blink OFF */
    LCD_Send_Byte(0x06, 0);   /* Entry Mode: Tăng địa chỉ, không dịch màn */
    LCD_Send_Byte(0x01, 0);   /* Clear Display */
    HAL_Delay(2);
}

/**
 * @brief Xóa màn hình LCD
 */
void LCD_I2C_Clear(void) {
    LCD_Send_Byte(0x01, 0);
    HAL_Delay(2);
}

/**
 * @brief Di chuyển con trỏ đến vị trí (row, col)
 * @param row: 0 = dòng 1, 1 = dòng 2
 * @param col: 0 đến 15
 */
void LCD_I2C_SetCursor(uint8_t row, uint8_t col) {
    uint8_t address = (row == 0) ? (0x80 + col) : (0xC0 + col);
    LCD_Send_Byte(address, 0);
}

/**
 * @brief Hiển thị chuỗi ký tự lên LCD
 * @param str: Chuỗi cần hiển thị (Max 16 ký tự/dòng)
 */
void LCD_I2C_SendStr(char *str) {
    while (*str) {
        LCD_Send_Byte((uint8_t)(*str), LCD_RS);
        str++;
    }
}

/**
 * @brief Hiển thị 1 ký tự tại vị trí hiện tại
 */
void LCD_I2C_SendChar(char c) {
    LCD_Send_Byte((uint8_t)c, LCD_RS);
}
