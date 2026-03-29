#include "data_buffer.h"
#include <string.h>

void CBuf_Init(CircularBuffer_t *cb) {
    memset(cb, 0, sizeof(CircularBuffer_t));
}

void CBuf_Push(CircularBuffer_t *cb, SensorSample_t sample) {
    cb->buf[cb->head] = sample;
    cb->head = (cb->head + 1U) & CBUF_SIZE_MASK;
    if (cb->count < CBUF_SIZE) cb->count++;
}

SensorSample_t CBuf_PeekLatest(const CircularBuffer_t *cb) {
    uint8_t idx = (cb->head == 0) ? (CBUF_SIZE - 1U) : (cb->head - 1U);
    return cb->buf[idx];
}

float CBuf_AvgTemperature(const CircularBuffer_t *cb) {
    if (cb->count == 0) return 0.0f;
    float sum = 0.0f;
    for (uint8_t i = 0; i < cb->count; i++) {
        sum += cb->buf[i].temperature;
    }
    return sum / (float)cb->count;
}

/**
 * @brief Phát hiện xu hướng nhiệt độ bằng cách so sánh nửa đầu và nửa cuối buffer
 * @return  1 = Đang tăng (có thể nguy hiểm, cần chú ý)
 *         -1 = Đang giảm (hệ thống ổn định hơn)
 *          0 = Ổn định
 */
int8_t CBuf_TempTrend(const CircularBuffer_t *cb) {
    if (cb->count < 4) return 0;

    float sum_old = 0.0f, sum_new = 0.0f;
    uint8_t half = cb->count / 2;

    for (uint8_t i = 0; i < half; i++) {
        sum_old += cb->buf[i].temperature;
    }
    for (uint8_t i = half; i < cb->count; i++) {
        sum_new += cb->buf[i].temperature;
    }

    float avg_old = sum_old / half;
    float avg_new = sum_new / (cb->count - half);

    if (avg_new - avg_old > 1.5f)  return  1;  /* Tăng hơn 1.5°C */
    if (avg_old - avg_new > 1.5f)  return -1;  /* Giảm hơn 1.5°C */
    return 0;
}
