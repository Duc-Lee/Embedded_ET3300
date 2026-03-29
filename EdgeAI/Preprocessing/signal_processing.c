#include "signal_processing.h"
#include <string.h>
#include <math.h>

/* ================================================================
 * MOVING AVERAGE FILTER
 * ================================================================ */
void MAF_Init(MovingAvgFilter_t *f) {
    memset(f, 0, sizeof(MovingAvgFilter_t));
}

float MAF_Update(MovingAvgFilter_t *f, float new_val) {
    /* Neu buffer chua day: tru mau cu nhat di (neu co) */
    if (f->count == MAF_WINDOW_SIZE) {
        f->sum -= f->buf[f->idx];
    } else {
        f->count++;
    }

    f->buf[f->idx] = new_val;
    f->sum        += new_val;
    f->idx         = (f->idx + 1U) % MAF_WINDOW_SIZE;

    return f->sum / (float)f->count;
}

/* ================================================================
 * EWMA FILTER
 * ================================================================ */
void EWMA_Init(EWMA_Filter_t *f, float alpha, float init_val) {
    f->alpha  = alpha;
    f->output = init_val;
}

float EWMA_Update(EWMA_Filter_t *f, float new_val) {
    f->output = f->alpha * new_val + (1.0f - f->alpha) * f->output;
    return f->output;
}

/* ================================================================
 * FEATURE ENGINEERING
 * Tinh cac dac trung nang cao truoc khi dua vao ANN
 * ================================================================ */
void Feature_Compute(FeatureVector_t *feat,
                     float temp,  float humi,  float smoke,
                     float p_temp, float p_smoke, float pp_smoke) {
    feat->temperature     = temp;
    feat->humidity        = humi;
    feat->smoke_level     = smoke;

    /* Van toc thay doi (Velocity) */
    feat->delta_temp      = temp  - p_temp;
    float current_ds      = smoke - p_smoke;
    feat->delta_smoke     = current_ds;

    /* Gia toc thay doi (Acceleration) - Phat hien su bung no */
    float prev_ds         = p_smoke - pp_smoke;
    feat->smoke_accel     = current_ds - prev_ds;
}


/* ================================================================
 * OUTLIER DETECTION (Z-Score Method)
 * Phat hien gia tri bat thuong (cam bien bi nhieu/hu hong)
 * Z-score = |val - mean| / std_dev
 * Nguong thuong dung: 2.5 ~ 3.0
 * ================================================================ */
uint8_t IsOutlier_ZScore(float val, float mean, float std_dev,
                         float threshold) {
    if (std_dev < 1e-6f) return 0;    /* Tranh chia cho 0 */
    float z = fabsf(val - mean) / std_dev;
    return (z > threshold) ? 1U : 0U;
}
