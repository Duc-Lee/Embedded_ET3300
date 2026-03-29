/* ================================================================
 * flash_manager.h - Quan ly luu tru du lieu vao Flash STM32
 * Giup giu lai cac tham so Calibration ngay ca khi mat dien.
 * ================================================================ */

#ifndef FLASH_MANAGER_H
#define FLASH_MANAGER_H

#include "main.h"

/* Dia chi Flash de luu du lieu (Vidu trang cuoi cung cua Flash 64KB - Page 63) */
#define FLASH_STORAGE_ADDR   0x0800FC00 

typedef struct {
    uint32_t magic_header;   /* De xac minh du lieu hop le */
    float    temp_baseline;
    float    smoke_baseline;
    uint32_t checksum;
} FlashConfig_t;

#define FLASH_MAGIC_NUM      0xDEADBEEF

HAL_StatusTypeDef Flash_SaveConfig(float temp, float smoke);
HAL_StatusTypeDef Flash_LoadConfig(float *temp, float *smoke);

#endif /* FLASH_MANAGER_H */
