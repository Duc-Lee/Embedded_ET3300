/* ================================================================
 * main.h — STM32 Main Header (Chuẩn CubeMX)
 * ================================================================ */
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"
#include "Core/Inc/config.h"

/* Handle ngoại vi - Defined in main.c */
extern ADC_HandleTypeDef  hadc1;
extern I2C_HandleTypeDef  hi2c1;
extern TIM_HandleTypeDef  htim2;
extern UART_HandleTypeDef huart1;
extern IWDG_HandleTypeDef hiwdg;

/* Cờ ngắt toàn cục (volatile để tránh compiler optimize) */
extern volatile uint8_t mq2_interrupt_flag;

void Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
