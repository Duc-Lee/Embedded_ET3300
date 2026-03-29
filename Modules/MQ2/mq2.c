#include "mq2.h"

/* Handle ADC1 được khai báo trong main.c do CubeMX sinh ra */
extern ADC_HandleTypeDef hadc1;

/**
 * @brief Khởi tạo ADC cho MQ2
 */
void MQ2_Init(void) {
    /* ADC đã được cấu hình qua CubeMX/CubeIDE
     * Chỉ cần Calibrate ADC để tăng độ chính xác */
    HAL_ADCEx_Calibration_Start(&hadc1);
}

/**
 * @brief Đọc giá trị ADC thô từ MQ2 (Chân PA0 - ADC1_IN0)
 * @return Giá trị 12-bit: 0 đến 4095
 */
uint16_t MQ2_ReadRaw(void) {
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    uint16_t raw = (uint16_t)HAL_ADC_GetValue(&hadc1);
    HAL_ADC_Stop(&hadc1);
    return raw;
}

/**
 * @brief Chuyển đổi giá trị ADC thành phần trăm nồng độ
 * @return 0.0f đến 100.0f
 */
float MQ2_ReadPercent(void) {
    uint16_t raw = MQ2_ReadRaw();
    return ((float)raw / 4095.0f) * 100.0f;
}

/**
 * @brief Đọc chân Digital Output DO (PA2)
 * @return 1 nếu nồng độ vượt ngưỡng biến trở trên module
 */
uint8_t MQ2_ReadDigital(void) {
    /* DO ở mức LOW khi phát hiện khói (Active Low) */
    return (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_RESET) ? 1 : 0;
}
