#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include "../EdgeAI/Inference/ai_engine.h"

/* Cấu trúc dữ liệu hiển thị */
typedef struct {
    float temp;
    float humi;
    float smoke_pct;
    Fire_Status_t status;
} Display_Data_t;

/* Khởi tạo màn hình và hiển thị màn chào */
void DisplayManager_Init(void);

/* Cập nhật toàn bộ thông số lên LCD */
void DisplayManager_Update(Display_Data_t *display_data);

/* Hiển thị màn hình cảnh báo ĐẶC BIỆT khi AI phát hiện cháy */
void DisplayManager_ShowAlert(Fire_Status_t status);

#endif /* DISPLAY_MANAGER_H */
