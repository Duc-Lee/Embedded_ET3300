#include "main.h"
#include "App/sensor_manager.h"
#include "App/fsm.h"
#include "App/alarm_manager.h"
#include "App/display_manager.h"
#include "App/data_buffer.h"
#include "App/debug_uart.h"
#include "App/scheduler.h"
#include "App/calibration.h"
#include "EdgeAI/Inference/ai_engine.h"
#include "EdgeAI/Inference/kalman_filter.h"
#include "Modules/DHT22/dht22.h"
#include "Modules/MQ2/mq2.h"
#include <stdio.h>

/* Global Handle */
ADC_HandleTypeDef  hadc1;
I2C_HandleTypeDef  hi2c1;
TIM_HandleTypeDef  htim2;
UART_HandleTypeDef huart1;
IWDG_HandleTypeDef hiwdg;

/* Critical Path Flags */
volatile uint8_t emergency_interrupt_flag = 0;

static void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM2_Init(void);
static void MX_UART1_Init(void);
static void MX_IWDG_Init(void);

int main(void) {
    HAL_Init();
    SystemClock_Config();

    /* Peripheral Initialization */
    MX_GPIO_Init();
    MX_ADC1_Init();
    MX_I2C1_Init();
    MX_TIM2_Init();
    MX_UART1_Init();
    MX_IWDG_Init();

    /* Application Layer Start */
    SensorManager_Init();
    Scheduler_Init();
    Calib_Start();
    Debug_Init();

    while (1) {
        HAL_IWDG_Refresh(&hiwdg);

        /* High-Priority Hardware Interrupts */
        if (emergency_interrupt_flag) {
            emergency_interrupt_flag = 0;
            FSM_HandleEvent(SYS_EVENT_AI_DANGER);
        }

        /* Time-triggered Task Dispatcher */
        Scheduler_Run();
    }
}

/* ------------------------------------------------------------------
 * TASK CALLBACKS Implementation
 * ------------------------------------------------------------------ */

void Task_SensorScan_Cb(void) {
    SensorManager_Process();
    
    /* Actuator Control - Relay PB11 */
    if (FSM_GetState() == SYS_STATE_DANGER) {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET);
    } else {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET);
    }
}

void Task_UIRefresh_Cb(void)      { /* Reserved for UI refresh */ }
void Task_AlarmBlink_Cb(void)      { /* LED Status indicator */ }
void Task_ButtonScan_Cb(void)      { /* User interface polling */ }
void Task_Diag_Cb(void)            { /* AI Health system check */ }

/* ISR Management */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == GPIO_PIN_2 || GPIO_Pin == GPIO_PIN_5) {
        emergency_interrupt_flag = 1;
    }
}

/* Hardware Configuration Implementation */
static void MX_GPIO_Init(void) {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin   = GPIO_PIN_1;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* EXTI Config for Sensors */
    GPIO_InitStruct.Pin  = GPIO_PIN_2 | GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    HAL_NVIC_SetPriority(EXTI2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI2_IRQn);
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

    GPIO_InitStruct.Pin   = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_10;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* Relay PB11 */
    GPIO_InitStruct.Pin   = GPIO_PIN_11;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET);
}
/* ... (Peripheral config omitted for brevity) ... */
