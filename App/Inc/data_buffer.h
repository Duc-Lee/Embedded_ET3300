#ifndef DATA_BUFFER_H
#define DATA_BUFFER_H

/* ================================================================
 * CIRCULAR BUFFER - Vòng đệm lưu lịch sử dữ liệu cảm biến
 * Dùng để:
 *   - Tính giá trị trung bình trượt (Moving Average)
 *   - Phát hiện xu hướng tăng/giảm (Trend Detection)
 *   - Lưu lịch sử cảnh báo cho báo cáo
 * ================================================================ */

#include <stdint.h>

#define CBUF_SIZE       16U     /* Số mẫu lưu lịch sử (phải là lũy thừa của 2) */
#define CBUF_SIZE_MASK  (CBUF_SIZE - 1U)

/* Mẫu dữ liệu 1 lần đọc */
typedef struct {
    float    temperature;
    float    humidity;
    float    smoke_pct;
    uint8_t  fire_status;   /* 0=Safe, 1=Warning, 2=Danger */
    uint32_t timestamp_ms;  /* HAL_GetTick() */
} SensorSample_t;

/* Circular Buffer struct */
typedef struct {
    SensorSample_t buf[CBUF_SIZE];
    uint8_t        head;    /* Vị trí ghi tiếp theo */
    uint8_t        count;   /* Số phần tử hiện có */
} CircularBuffer_t;

/* Khởi tạo Circular Buffer */
void CBuf_Init(CircularBuffer_t *cb);

/* Thêm 1 mẫu vào buffer (ghi đè mẫu cũ nhất khi đầy) */
void CBuf_Push(CircularBuffer_t *cb, SensorSample_t sample);

/* Đọc mẫu gần nhất (newest first) */
SensorSample_t CBuf_PeekLatest(const CircularBuffer_t *cb);

/* Tính trung bình nhiệt độ từ toàn bộ buffer */
float CBuf_AvgTemperature(const CircularBuffer_t *cb);

/* Phát hiện xu hướng nhiệt độ: 1=Tăng, -1=Giảm, 0=Ổn định */
int8_t CBuf_TempTrend(const CircularBuffer_t *cb);

#endif /* DATA_BUFFER_H */
