/* ================================================================
 * sensor_manager.h — Production Version
 * Bổ sung: Error code, retry logic, health status
 * ================================================================ */
#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include "main.h"
#include "../EdgeAI/Inference/ai_engine.h"

/* Mã lỗi */
typedef enum {
    SM_OK              = 0x00,
    SM_ERR_DHT22       = 0x01,  /* Lỗi đọc cảm biến nhiệt/ẩm */
    SM_ERR_MQ2         = 0x02,  /* Lỗi đọc ADC */
    SM_ERR_AI          = 0x04,  /* Kết quả AI không đủ tin cậy */
    SM_ERR_WARMUP      = 0x08,  /* MQ2 đang trong giai đoạn warm-up */
} SM_Error_t;

/* Trạng thái sức khỏe của toàn hệ thống */
typedef struct {
    float        temperature;       /* Đã qua Kalman */
    float        humidity;          /* Đã qua Kalman */
    float        smoke_pct;         /* Đã qua Kalman, đơn vị % */
    AI_Result_t  ai_result;         /* Kết quả suy luận ANN */
    SM_Error_t   error_flags;       /* Cờ lỗi hệ thống */
    uint8_t      danger_count;      /* Bộ đếm Hysteresis */
    uint32_t     uptime_ms;         /* Thời gian hoạt động */
    uint32_t     total_scans;       /* Tổng số lần quét */
    uint32_t     dht22_errors;      /* Số lỗi DHT22 tích lũy */
} SystemHealth_t;

void             SensorManager_Init(void);
SM_Error_t       SensorManager_Process(void);
SystemHealth_t*  SensorManager_GetHealth(void);

#endif /* SENSOR_MANAGER_H */
