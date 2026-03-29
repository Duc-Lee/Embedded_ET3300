#ifndef MQ2_H
#define MQ2_H

#include "main.h"

/* ===================================
 * MQ2 GAS/SMOKE SENSOR DRIVER
 * Chân kết nối: AO -> PA0 (ADC1_IN0)
 *               DO -> PA2 (GPIO Input)
 * =================================== */

/* Ngưỡng ADC cảnh báo (0 - 4095) */
#define MQ2_THRESHOLD_WARNING   1500U   /* Nguy cơ - khói nhạt */
#define MQ2_THRESHOLD_DANGER    2800U   /* Nguy hiểm - khói dày */

/* Hàm khởi tạo ADC cho MQ2 */
void MQ2_Init(void);

/* Đọc giá trị ADC thô từ cảm biến (0 - 4095) */
uint16_t MQ2_ReadRaw(void);

/* Đọc phần trăm nồng độ khói (0% - 100%) */
float MQ2_ReadPercent(void);

/* Đọc trạng thái Digital Output (1 = Vượt ngưỡng biến trở) */
uint8_t MQ2_ReadDigital(void);

#endif /* MQ2_H */
