#include "kalman_filter.h"

/**
 * @brief Khởi tạo Kalman Filter
 * @param kf       Con trỏ đến struct KalmanFilter
 * @param init_val Giá trị khởi tạo ban đầu (ví dụ: nhiệt độ phòng 25.0)
 * @param Q        Nhiễu quá trình - Gợi ý: 0.01 (thay đổi chậm) ~ 1.0 (thay đổi nhanh)
 * @param R        Nhiễu đo lường - Gợi ý: 1.0 (cảm biến rẻ) ~ 0.1 (cảm biến tốt)
 */
void Kalman_Init(KalmanFilter_t *kf, float init_val, float Q, float R) {
    kf->x = init_val;
    kf->P = 1.0f;
    kf->Q = Q;
    kf->R = R;
    kf->K = 0.0f;
}

/**
 * @brief Cập nhật Kalman Filter với giá trị đo mới
 * @param kf          Con trỏ đến Filter đã khởi tạo
 * @param measurement Giá trị thô đọc từ cảm biến
 * @return            Giá trị đã được lọc (mượt mà hơn)
 */
float Kalman_Update(KalmanFilter_t *kf, float measurement) {
    /* Bước 1 - Predict: Dự đoán trạng thái tiếp theo */
    float x_pred = kf->x;           /* Mô hình không đổi: x tiếp theo = x hiện tại */
    float P_pred = kf->P + kf->Q;   /* Hiệp phương sai dự đoán tăng theo thời gian */

    /* Bước 2 - Update: Cập nhật dựa trên phép đo mới */
    kf->K = P_pred / (P_pred + kf->R);                  /* Kalman Gain */
    kf->x = x_pred + kf->K * (measurement - x_pred);    /* Cập nhật ước tính */
    kf->P = (1.0f - kf->K) * P_pred;                    /* Cập nhật hiệp phương sai */

    return kf->x;
}
