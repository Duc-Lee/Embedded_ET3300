/* ================================================================
 * config.h — Central Configuration File
 * Single Source of Truth cho toàn bộ dự án Fire Guard AI
 *
 * QUY TẮC:
 *   - Mọi thông số cấu hình phải khai báo TẠI ĐÂY
 *   - KHÔNG hardcode số ma thuật trong code chức năng
 *   - Đặt lại đây khi deploy lên môi trường khác
 * ================================================================ */

#ifndef CONFIG_H
#define CONFIG_H

/* ---------------------------------------------------------------
 * PHIÊN BẢN FIRMWARE
 * --------------------------------------------------------------- */
#define FW_VERSION_MAJOR   1
#define FW_VERSION_MINOR   2
#define FW_VERSION_PATCH   0
#define FW_VERSION_STR     "v1.2.0"
#define FW_BUILD_DATE      __DATE__

/* ---------------------------------------------------------------
 * CẤU HÌNH PHẦN CỨNG
 * --------------------------------------------------------------- */
/* DHT22 */
#define DHT22_GPIO_PORT         GPIOA
#define DHT22_GPIO_PIN          GPIO_PIN_1
#define DHT22_READ_TIMEOUT_MS   3U       /* Timeout đọc 1 lần */
#define DHT22_MAX_RETRIES       3U       /* Số lần thử lại khi lỗi */

/* MQ2 */
#define MQ2_ADC_CHANNEL         ADC_CHANNEL_0
#define MQ2_DO_GPIO_PORT        GPIOA
#define MQ2_DO_GPIO_PIN         GPIO_PIN_2
#define MQ2_WARMUP_MS           30000U   /* 30 giây warm-up sau cấp nguồn */
#define MQ2_ADC_OVERSAMPLE      8U       /* Lấy 8 mẫu rồi lấy trung bình */

/* LCD I2C */
#define LCD_I2C_HANDLE          hi2c1
#define LCD_I2C_ADDRESS         (0x27 << 1)
#define LCD_I2C_TIMEOUT_MS      50U

/* UART Debug */
#define DEBUG_UART_HANDLE       huart1
#define DEBUG_UART_BAUDRATE     115200U
#define DEBUG_UART_TIMEOUT_MS   100U

/* ---------------------------------------------------------------
 * CẤU HÌNH TIMING
 * --------------------------------------------------------------- */
#define SENSOR_SCAN_INTERVAL_MS     2000U   /* Chu kỳ đọc cảm biến */
#define DISPLAY_REFRESH_INTERVAL_MS 1000U   /* Chu kỳ cập nhật LCD */
#define WATCHDOG_TIMEOUT_MS         4000U   /* IWDG reset sau 4 giây */

/* ---------------------------------------------------------------
 * CẤU HÌNH AI / NGƯỠNG CẢNH BÁO
 * --------------------------------------------------------------- */
#define AI_CONFIDENCE_THRESHOLD     0.70f   /* Dưới 70% → "Uncertain" */
#define AI_DANGER_HYSTERESIS        2U      /* Phải có 2 lần DANGER liên tiếp */
#define MQ2_HARD_THRESHOLD_ADC      3200U   /* Fallback khi AI không chắc */
#define TEMP_HARD_THRESHOLD_CELSIUS 60.0f   /* Fallback nhiệt độ */

/* ---------------------------------------------------------------
 * CẤU HÌNH KALMAN FILTER
 * --------------------------------------------------------------- */
#define KALMAN_Q_TEMPERATURE    0.01f   /* Process noise: nhiệt thay đổi chậm */
#define KALMAN_R_TEMPERATURE    1.00f   /* Measurement noise: DHT22 ±0.5°C   */
#define KALMAN_Q_HUMIDITY       0.01f
#define KALMAN_R_HUMIDITY       2.00f   /* DHT22 độ ẩm có nhiễu cao hơn      */
#define KALMAN_Q_SMOKE          0.10f   /* Process noise: khói thay đổi nhanh */
#define KALMAN_R_SMOKE          5.00f

/* ---------------------------------------------------------------
 * CẤU HÌNH CIRCULAR BUFFER
 * --------------------------------------------------------------- */
#define SENSOR_HISTORY_SIZE     16U    /* Số mẫu lưu lịch sử */
#define TREND_THRESHOLD_CELSIUS 1.5f   /* Ngưỡng phát hiện xu hướng tăng/giảm */

/* ---------------------------------------------------------------
 * TÍNH NĂNG BẬT/TẮT (Feature Flags)
 * --------------------------------------------------------------- */
#define FEATURE_DEBUG_UART      1   /* 1=Bật/0=Tắt UART log */
#define FEATURE_KALMAN_FILTER   1   /* 1=Bật/0=Tắt Kalman denoising */
#define FEATURE_TREND_DETECT    1   /* 1=Bật/0=Tắt phân tích xu hướng */
#define FEATURE_HARD_FALLBACK   1   /* 1=Dùng ngưỡng cứng khi AI không chắc */
#define FEATURE_IWDG            1   /* 1=Bật/0=Tắt Watchdog (Tắt khi debug) */

/* ---------------------------------------------------------------
 * MACRO TIỆN ÍCH
 * --------------------------------------------------------------- */
#define ARRAY_SIZE(arr)    (sizeof(arr) / sizeof((arr)[0]))
#define CONSTRAIN(x,lo,hi) ((x)<(lo)?(lo):((x)>(hi)?(hi):(x)))
#define MS_TO_S(ms)        ((ms) / 1000U)

#endif /* CONFIG_H */
