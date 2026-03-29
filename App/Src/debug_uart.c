#include "debug_uart.h"
#include <stdio.h>
#include <string.h>

extern UART_HandleTypeDef huart1;

/* Buffer UART */
static char uart_buf[128];

static const char *level_str[] = {"INFO ", "WARN ", "ERROR", "ALERT"};
static const char *status_str[] = {"SAFE", "WARN", "FIRE"};
static const char *state_str[]  = {"INIT", "IDLE", "WARNING", "DANGER", "RECOVERY"};

void Debug_Init(void) {
    /* UART1 cấu hình trong main: PA9=TX, PA10=RX, 115200-8N1 */
    Debug_Log(LOG_INFO, "=== FIRE GUARD AI v1.0 STARTED ===");
    Debug_Log(LOG_INFO, "ANN: 3->8->4->3 | Kalman+FSM+CircBuf");
}

void Debug_Log(LogLevel_t level, const char *msg) {
    int len = snprintf(uart_buf, sizeof(uart_buf),
                       "[%7lums] [%s] %s\r\n",
                       HAL_GetTick(),
                       level_str[level],
                       msg);
    HAL_UART_Transmit(&huart1, (uint8_t *)uart_buf, (uint16_t)len, 100);
}

/**
 * @brief Xuất log chi tiết dữ liệu cảm biến + kết quả AI ra UART
 */
void Debug_LogSensor(float temp, float humi, float smoke_pct,
                     AI_Result_t ai_result, SysState_t fsm_state) {
    int len = snprintf(uart_buf, sizeof(uart_buf),
        "[%7lums] [%s] T=%5.1f H=%5.1f S=%5.1f%% "
        "| AI:%-4s(%.2f) P[S=%.2f W=%.2f D=%.2f] "
        "| FSM:%-8s\r\n",
        HAL_GetTick(),
        level_str[ai_result.label],
        temp, humi, smoke_pct,
        status_str[ai_result.label],
        ai_result.confidence,
        ai_result.probability[0],
        ai_result.probability[1],
        ai_result.probability[2],
        state_str[fsm_state]);

    HAL_UART_Transmit(&huart1, (uint8_t *)uart_buf, (uint16_t)len, 200);
}
