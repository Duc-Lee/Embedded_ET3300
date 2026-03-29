# Hardware Modules & Pinout Definition

This folder contains low-level drivers for all FireGuard AI sensors and actuators.

## 📍 Pinout Connection Table

| Component | Pin (STM32) | Type | Function |
| :--- | :--- | :--- | :--- |
| **DHT22** | **PA1** | 1-Wire (OD) | Digital Temp/Hum sensing |
| **MQ2 (Analog)** | **PA0** | ADC1_CH0 | Smoke level for ANN training |
| **MQ2 (Interrupt)**| **PA2** | EXTI2 (Filter) | High-priority smoke interrupt |
| **Flame (Analog)** | **PA4** | ADC1_CH4 | Flame IR level for ANN training |
| **Flame (Interrupt)**| **PA5** | EXTI5 (Filter) | High-priority fire interrupt |
| **LCD 16x2** | **PB6**, **PB7** | I2C1 | System UI visualization |
| **Relay** | **PB11** | GP_Output | Safety Actuator (Power Cut Off) |
| **Buzzer** | **PB0** | GP_Output | Audio alert (Active High) |
| **Red LED** | **PB1** | GP_Output | Danger status visual indicator |
| **Green LED** | **PB10**| GP_Output | Clean/Safe status visual indicator |
| **Debug Console** | **PA9**, **PA10**| UART1 | PC Serial link (115200-8N1) |

## 🔌 Hardware Protocols
1. **DHT22 (Custom 1-Wire)**: Uses a microsecond delay-based protocol. Requires `TIM2` for precise timing.
2. **I2C1**: Standard 100KHz I2C for LCD communication.
3. **ADC (12-bit)**: Scans multiple channels (Smoke + Flame) to provide raw floating-point features.
4. **EXTI (Interrupts)**: Handles emergency smoke/fire triggers with sub-microsecond latency.
