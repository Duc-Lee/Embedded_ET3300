#ifndef ALARM_MANAGER_H
#define ALARM_MANAGER_H

#include "main.h"
#include "../EdgeAI/Inference/ai_engine.h"

/* Chân GPIO điều khiển (Khớp với bảng Pinout trong báo cáo) */
#define BUZZER_PORT     GPIOB
#define BUZZER_PIN      GPIO_PIN_0

#define LED_RED_PORT    GPIOB
#define LED_RED_PIN     GPIO_PIN_1

#define LED_GREEN_PORT  GPIOB
#define LED_GREEN_PIN   GPIO_PIN_10

/* Khởi tạo các chân GPIO Output */
void AlarmManager_Init(void);

/* Cập nhật trạng thái cảnh báo dựa trên kết quả AI */
void AlarmManager_Update(Fire_Status_t status);

/* Tắt tất cả cảnh báo */
void AlarmManager_AllOff(void);

#endif /* ALARM_MANAGER_H */
