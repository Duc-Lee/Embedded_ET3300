#ifndef KALMAN_FILTER_H
#define KALMAN_FILTER_H

/* ================================================================
 * KALMAN FILTER - Bộ lọc nhiễu cảm biến theo thời gian thực
 * Áp dụng cho: Nhiệt độ, Độ ẩm, Nồng độ khói
 *
 * Mô hình 1D (Scalar Kalman):
 *   Predict:  x_pred = x,  P_pred = P + Q
 *   Update:   K = P_pred / (P_pred + R)
 *             x = x_pred + K*(z - x_pred)
 *             P = (1 - K) * P_pred
 * ================================================================ */

typedef struct {
    float x;    /* Trạng thái ước tính hiện tại */
    float P;    /* Hiệp phương sai lỗi ước tính */
    float Q;    /* Nhiễu quá trình (Process noise) - càng nhỏ càng tin mô hình */
    float R;    /* Nhiễu đo lường (Measurement noise) - càng nhỏ càng tin cảm biến */
    float K;    /* Kalman Gain */
} KalmanFilter_t;

/* Khởi tạo Kalman Filter với giá trị ban đầu */
void Kalman_Init(KalmanFilter_t *kf, float init_val, float Q, float R);

/* Cập nhật Filter với giá trị đo mới, trả về giá trị đã lọc */
float Kalman_Update(KalmanFilter_t *kf, float measurement);

#endif /* KALMAN_FILTER_H */
