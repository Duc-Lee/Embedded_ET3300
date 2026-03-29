/* ================================================================
 * signal_processing.h - Tien xu ly tin hieu cam bien
 *
 * Cac thuat toan xu ly truoc khi dua vao AI:
 *   - Moving Average Filter (don gian, it RAM)
 *   - Exponential Weighted Moving Average (EWMA)
 *   - Z-score Anomaly Detection (phat hien gia tri bat thuong)
 *   - Feature Engineering (tinh rate-of-change, delta)
 * ================================================================ */

#ifndef SIGNAL_PROCESSING_H
#define SIGNAL_PROCESSING_H

#include <stdint.h>

/* ---------------------------------------------------------------
 * MOVING AVERAGE FILTER
 * Luu N mau cuoi, tra ve trung binh truot
 * --------------------------------------------------------------- */
#define MAF_WINDOW_SIZE  8U

typedef struct {
    float    buf[MAF_WINDOW_SIZE];
    uint8_t  idx;
    uint8_t  count;
    float    sum;
} MovingAvgFilter_t;

void  MAF_Init(MovingAvgFilter_t *f);
float MAF_Update(MovingAvgFilter_t *f, float new_val);

/* ---------------------------------------------------------------
 * EWMA - Exponential Weighted Moving Average
 * Phan ung nhanh hon MAF, it bo nho hon
 * y[n] = alpha * x[n] + (1 - alpha) * y[n-1]
 * --------------------------------------------------------------- */
typedef struct {
    float output;   /* Gia tri da loc hien tai */
    float alpha;    /* He so lam mo: 0=rat cham, 1=khong loc */
} EWMA_Filter_t;

void  EWMA_Init(EWMA_Filter_t *f, float alpha, float init_val);
float EWMA_Update(EWMA_Filter_t *f, float new_val);

/* ---------------------------------------------------------------
 * FEATURE ENGINEERING
 * Tinh cac dac trung bo sung cho ANN de tang do chinh xac
 * --------------------------------------------------------------- */
typedef struct {
    float temperature;    
    float humidity;       
    float smoke_level;    
    float delta_temp;     /* (°C/cycle) */
    float delta_smoke;    /* (ADC/cycle) */
    float smoke_accel;    /* Acceleration */
} FeatureVector_t;

/* Tinh toan feature vector tu du lieu cam bien hien tai va lich su */
void Feature_Compute(FeatureVector_t *feat,
                     float temp, float humi, float smoke,
                     float p_temp, float p_smoke, float pp_smoke);


/* Kiem tra gia tri co the la nhieu (outlier) khong */
uint8_t IsOutlier_ZScore(float val, float mean, float std_dev,
                         float threshold);

#endif /* SIGNAL_PROCESSING_H */
