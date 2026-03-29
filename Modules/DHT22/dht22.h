#ifndef DHT22_H
#define DHT22_H

#include "main.h"

/* Cấu trúc chứa dữ liệu DHT22 */
typedef struct {
    float temp;
    float hum;
} DHT22_t;

/* Khởi tạo chân GPIO cho DHT22 (Sử dụng PA1) */
void DHT22_Init(void);

/* Hàm đọc dữ liệu từ DHT22 (Xử lý 1-Wire Protocol) */
uint8_t DHT22_Read(DHT22_t *data);

#endif /* DHT22_H */
