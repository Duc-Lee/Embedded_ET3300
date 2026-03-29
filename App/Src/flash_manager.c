#include "flash_manager.h"
#include <string.h>

/* Ham ho tro ghi Page 63 (Page cuoi cua STM32F103-64KB) */
HAL_StatusTypeDef Flash_SaveConfig(float temp, float smoke) {
    FlashConfig_t config;
    config.magic_header = FLASH_MAGIC_NUM;
    config.temp_baseline = temp;
    config.smoke_baseline = smoke;
    config.checksum = (uint32_t)(temp + smoke); /* checksum don gian cho AI demo */

    HAL_FLASH_Unlock();
    
    /* 1. Xoa trang Page do truoc khi ghi */
    FLASH_EraseInitTypeDef erase;
    erase.TypeErase = FLASH_TYPEERASE_PAGES;
    erase.PageAddress = FLASH_STORAGE_ADDR;
    erase.NbPages = 1;
    uint32_t pageError = 0;
    
    if (HAL_FLASH_Ex_Erase(&erase, &pageError) != HAL_OK) {
        HAL_FLASH_Lock();
        return HAL_ERROR;
    }

    /* 2. Ghi Word (32-bit) tung phan vao Flash */
    uint32_t *p_data = (uint32_t *)&config;
    uint32_t addr = FLASH_STORAGE_ADDR;
    
    for (int i = 0; i < sizeof(FlashConfig_t) / 4; i++) {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr, p_data[i]) != HAL_OK) {
            HAL_FLASH_Lock();
            return HAL_ERROR;
        }
        addr += 4;
    }

    HAL_FLASH_Lock();
    return HAL_OK;
}

HAL_StatusTypeDef Flash_LoadConfig(float *temp, float *smoke) {
    FlashConfig_t *p_saved = (FlashConfig_t *)FLASH_STORAGE_ADDR;
    
    /* Kiem tra du lieu co hop le hay khong */
    if (p_saved->magic_header != FLASH_MAGIC_NUM) {
        return HAL_ERROR;
    }
    
    *temp = p_saved->temp_baseline;
    *smoke = p_saved->smoke_baseline;
    
    return HAL_OK;
}
