#ifndef LCD_I2C_H
#define LCD_I2C_H

#include "main.h"

/* Địa chỉ I2C sau khi dịch trái 1 bit (7-bit address << 1) */
#define LCD_ADDR  (0x27 << 1)

/* Khởi tạo LCD 16x2 qua I2C (Gọi 1 lần trong SensorManager_Init) */
void LCD_I2C_Init(void);

/* Xóa toàn bộ màn hình */
void LCD_I2C_Clear(void);

/* Di chuyển con trỏ: row = 0 (dòng 1) hoặc 1 (dòng 2), col = 0-15 */
void LCD_I2C_SetCursor(uint8_t row, uint8_t col);

/* Hiển thị chuỗi ký tự tại vị trí hiện tại */
void LCD_I2C_SendStr(char *str);

/* Hiển thị 1 ký tự đơn */
void LCD_I2C_SendChar(char c);

#endif /* LCD_I2C_H */
