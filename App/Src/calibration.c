#include "calibration.h"
#include <string.h>

static CalibrationData_t calib = {25.0f, 200.0f, 0, 0};

#define CALIB_MAX_SAMPLES  30U   /* Lay 30 mau tuong duong ~1 phut dau */

void Calib_Start(void) {
    calib.is_calibrated = 0;
    calib.samples_taken = 0;
    calib.temp_baseline = 0;
    calib.smoke_baseline = 0;
}

void Calib_Process(float raw_temp, float raw_smoke) {
    if (calib.is_calibrated) return;

    /* Lay trung binh tich luy (Cumulative Moving Average) */
    calib.temp_baseline = (calib.temp_baseline * calib.samples_taken + raw_temp) / (calib.samples_taken + 1);
    calib.smoke_baseline = (calib.smoke_baseline * calib.samples_taken + raw_smoke) / (calib.samples_taken + 1);
    
    calib.samples_taken++;
    
    if (calib.samples_taken >= CALIB_MAX_SAMPLES) {
        calib.is_calibrated = 1;
        /* Ghi log hoặc hien thi "Calibrated" tren LCD */
    }
}

float Calib_GetTempDelta(float current_temp) {
    return current_temp - calib.temp_baseline;
}

float Calib_GetSmokeDelta(float current_smoke) {
    return current_smoke - calib.smoke_baseline;
}

CalibrationData_t* Calib_GetData(void) {
    return &calib;
}
