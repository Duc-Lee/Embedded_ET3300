#include "alarm_manager.h"

static uint8_t blink_counter = 0;

/**
 * @brief Khởi tạo GPIO cho Buzzer và LED
 */
void AlarmManager_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* Cấu hình chân PB0 (Buzzer), PB1 (LED Đỏ), PB10 (LED Xanh) */
    GPIO_InitStruct.Pin = BUZZER_PIN | LED_RED_PIN | LED_GREEN_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    AlarmManager_AllOff();
}

/**
 * @brief Tắt toàn bộ Buzzer và LED
 */
void AlarmManager_AllOff(void) {
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_RED_PORT, LED_RED_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_RESET);
}

/**
 * @brief Cập nhật trạng thái cảnh báo theo kết quả AI
 * @param status: FIRE_SAFE / FIRE_WARNING / FIRE_DANGER
 */
void AlarmManager_Update(Fire_Status_t status) {
    switch (status) {
        case FIRE_SAFE:
            /* Hệ thống bình thường: LED Xanh sáng, còi tắt */
            HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_SET);
            HAL_GPIO_WritePin(LED_RED_PORT, LED_RED_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
            break;

        case FIRE_WARNING:
            /* Nguy cơ thấp: LED Đỏ nhấp nháy chậm, còi tắt */
            HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_RESET);
            HAL_GPIO_TogglePin(LED_RED_PORT, LED_RED_PIN); /* Nhấp nháy */
            HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
            break;

        case FIRE_DANGER:
            /* NGUY HIỂM CÁO: LED Đỏ bật sáng, Còi báo động liên tục */
            HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_RED_PORT, LED_RED_PIN, GPIO_PIN_SET);
            HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET);
            break;

        default:
            AlarmManager_AllOff();
            break;
    }
}
