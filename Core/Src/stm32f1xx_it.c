/* ================================================================
 * stm32f1xx_it.c — Interrupt Service Routines
 * Tập trung toàn bộ ISR vào một file để dễ quản lý
 * ================================================================ */
#include "main.h"

extern TIM_HandleTypeDef  htim2;
extern UART_HandleTypeDef huart1;

/* SysTick: HAL time base (1ms tick) */
void SysTick_Handler(void) {
    HAL_IncTick();
}

/* EXTI2: MQ2 Digital Output — Active Low, kích khi phát hiện khói */
void EXTI2_IRQHandler(void) {
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_2);
    /* Callback thực sự xử lý trong: HAL_GPIO_EXTI_Callback() ở main.c */
}

/* USART1: Nhận lệnh qua UART (tùy chọn mở rộng) */
void USART1_IRQHandler(void) {
    HAL_UART_IRQHandler(&huart1);
}

/* Hard Fault: Bẫy lỗi nghiêm trọng */
void HardFault_Handler(void) {
    /* Xuất lỗi qua UART nếu có thể trước khi reset */
    const char *msg = "\r\n[FATAL] HardFault! System will reset.\r\n";
    HAL_UART_Transmit(&huart1, (uint8_t *)msg, 42, 500);
    NVIC_SystemReset();
}

/* Memory Management Fault */
void MemManage_Handler(void) {
    NVIC_SystemReset();
}

/* Bus Fault */
void BusFault_Handler(void) {
    NVIC_SystemReset();
}

/* Usage Fault */
void UsageFault_Handler(void) {
    NVIC_SystemReset();
}
