#ifndef DEBUG_UART_H
#define DEBUG_UART_H

/* ================================================================
 * DEBUG UART MONITOR
 * Xuất log thông tin qua UART1 (PA9=TX) để theo dõi bằng
 * Serial Monitor (Tera Term / CoolTerm) ở 115200 baud
 *
 * Format log:
 * [  1234ms] [INFO ] T=28.5 H=65.0 S=12.3% | AI:SAFE (0.92) | FSM:IDLE
 * [  5000ms] [WARN ] T=47.2 H=40.1 S=58.7% | AI:WARN (0.78) | FSM:WARNING
 * [  5002ms] [ALERT] !!! FIRE DETECTED - Confidence: 0.95 !!!
 * ================================================================ */

#include "main.h"
#include "../EdgeAI/Inference/ai_engine.h"
#include "fsm.h"

/* Cấp độ log */
typedef enum {
    LOG_INFO  = 0,
    LOG_WARN  = 1,
    LOG_ERROR = 2,
    LOG_ALERT = 3,
} LogLevel_t;

/* Khởi tạo UART Debug (115200 baud, PA9=TX) */
void Debug_Init(void);

/* Log dữ liệu cảm biến và kết quả AI ra UART */
void Debug_LogSensor(float temp, float humi, float smoke_pct,
                     AI_Result_t ai_result, SysState_t fsm_state);

/* Log tin nhắn tùy chỉnh */
void Debug_Log(LogLevel_t level, const char *msg);

#endif /* DEBUG_UART_H */
