# FireGuard AI - Smart Fire Detection System (STM32 Edge AI)

FireGuard AI is a production-grade IoT system for intelligent fire detection, featuring **Edge AI (ANN)**, **7-Feature Multi-Sensor Fusion**, and a **Time-Triggered Task Scheduler**. The system is built on **STM32F103C8T6** (Blue Pill) and follows professional embedded standards.

---

## 🛠 Features & Technologies
- **Edge AI Brain:** A custom 7-8-4-3 Artificial Neural Network (MLP) deployed on-chip.
- **Advanced DSP:** 1D Kalman Filters for noise suppression across all sensors.
- **Multitasking:** Non-blocking Task Scheduler (Time-Triggered Architecture).
- **Embedded Reliability:** IWDG Watchdog, Flash persistence for calibration baselines.
- **Rich Interaction:** LCD 16x2 dashboard, real-time PC visualization (PyQt).
- **7-Sensor Perception:** [T, H, S, ∆T (Velocity), ∆S (Velocity), dSa (Accel), Flame IR].

---

## 📋 Hardware Bill of Materials (BOM)
| Component | Specification | Purpose |
| :--- | :--- | :--- |
| **MCU** | **STM32F103C8T6** (Blue Pill) | Main controller & Edge AI Engine |
| **Temp/Hum Sensor** | **DHT22** (AM2302) | High-precision climate monitoring |
| **Gas/Smoke Sensor**| **MQ2** (Analog/Digital) | Smoke & Flammable gas detection |
| **Flame Sensor** | **IR Flame Detector** (5-way or 1-way) | Fire radiation detection (IR) |
| **Display** | **LCD 1602** + **I2C PCF8574** | Local system status visualization |
| **Actuator (Relay)** | **1-Channel Relay Module** | Power-cut or Active cooling control |
| **Alert (Audio)** | **Active Buzzer** | High-decibel fire alarm |
| **Visual Indicators**| **LEDs (Red, Green)** | Local system state indication |
| **Debugging** | **USB-to-TTL** (CH340/CP2102) | Real-time AI Dashboard telemetry |

---

```text
.
├── Makefile                # GCC ARM build script
├── Core/                   # STM32 Kernel & HAL configuration
├── App/                    # High-level Business Logic (Inc/Src separation)
│   ├── Inc/                # System Services (Scheduler, FSM, Telemetry)
│   └── Src/                # Application implementations
├── EdgeAI/                 # TinyML Pipeline (Inference & Signal Proc)
├── Modules/                # Hardware Drivers (DHT22, MQ2, Relay, LCD)
├── model/                  # AI Research (Training, Dataset, Export)
└── tools/                  # PC Operations (Real-time Dashboard)
```

## 🚀 Getting Started
1. **Compilation (Linux/GCC):**
   ```bash
   make all
   ```
2. **Training (PyTorch):**
   ```bash
   python model/src/train.py
   ```
3. **Hardware Setup:** Connect sensors to PA0..PA5, Relay to PB11.

## 📍 Hardware Pinout Summary
For full details, see [Modules/README.md](Modules/README.md).

| Component | STM32 Pin | Function |
| :--- | :--- | :--- |
| **DHT22** | **PA1** | Temp/Humidity |
| **MQ2** | **PA0 (A), PA2 (D)** | Smoke Level + Interrupt |
| **Flame** | **PA4 (A), PA5 (D)** | Flame Level + Interrupt |
| **LCD 16x2** | **PB6, PB7** | I2C Display |
| **Relay** | **PB11** | Actuator (Power Cut) |
| **Buzzer** | **PB0** | Audio Alarm |
| **Debug** | **PA9, PA10** | UART (115200) |

---

## 🏗 System Architecture

FireGuard AI uses a **Finite State Machine (FSM)** with 5 states:
1. `INIT`: Hardware self-check and baseline calibration.
2. `IDLE`: Normal monitoring mode.
3. `WARNING`: Early fire indicators detected (Orange LED).
4. `DANGER`: Confirmed fire (Red LED, Buzzer, Relay Actuation).
5. `ERROR`: Sensor failure or AI diagnostics degradation.
