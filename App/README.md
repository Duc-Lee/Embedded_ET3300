# App Layer - Logic & Control Services

This directory contains the central logic and core services of the FireGuard system. Files are separated into **`Inc/`** (Header/Interfaces) and **`Src/`** (Implementations) for production-level scalability.

---

## 📅 System Components

### 1. **Scheduler (Time-Triggered Tasker)**
- **Type:** Non-blocking, cooperatively multitasked scheduler.
- **Tasks:**
  - `SensorScan (2s)`: Triggers AI inference and data collection.
  - `UIRefresh (500ms)`: Updates LCD 16x2.
  - `AlarmBlink (200ms)`: Controls Red LED blink rate during alerts.
  - `Diagnostics (10s)`: Periodic AI health checks.

### 2. **FSM (System State Management)**
- Manages 5 distinct states: `INIT`, `IDLE`, `WARNING`, `DANGER`, `ERROR`.
- Decouples logic transitions from hardware actions (Separation of Concerns).

### 3. **Sensor Manager & Telemetry**
- **Sensing:** Computes 7 features across sensors and pushes to the ANN Engine.
- **Protocol:** Implements a binary packet-based transmission over UART:
  `[START_BYTE][MSG_ID][STATE][TEMP][HUMI][SMOKE][CONFIDENCE][LABEL][END_BYTE]`

---

## 💾 Storage & Persistence
- **Flash Manager:** Simulates EEPROM by using internal STM32 Flash memory pages to store baseline calibration values (PA0..PA4 baselines).
- **Calibration Service:** Establishes calm-state baselines on device boot to distinguish ambient heat from fire incidents.