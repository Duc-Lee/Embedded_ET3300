/* ================================================================
 * calibration.h - Tu hieu chuan cam bien (Self-Calibration)
 * Tinh toan "muc nen" (Baseline) cho cam bien khoi MQ2 va nhiet do.
 * ================================================================ */

#ifndef CALIBRATION_H
#define CALIBRATION_H

#include <stdint.h>

typedef struct {
    float temp_baseline;     /* Muc nhiet do phong "Binh thuong" */
    float smoke_baseline;    /* Muc ADC khoi MQ2 "Binh thuong" */
    uint8_t is_calibrated;   /* Da duoc hieu chuan hay chua */
    uint32_t samples_taken;  /* So mau da lay de hieu chuan */
} CalibrationData_t;

/* Khoi tao qua trinh hieu chuan (Nghi trong 10-20 giay sau khi bat dien) */
void Calib_Start(void);

/* Cap nhat du lieu vao Baseline hien tai */
void Calib_Process(float raw_temp, float raw_smoke);

/* Lay do sai lech so voi Baseline (Dung cho AI features) */
float Calib_GetTempDelta(float current_temp);
float Calib_GetSmokeDelta(float current_smoke);

CalibrationData_t* Calib_GetData(void);

#endif /* CALIBRATION_H */
