# Edge AI Layer - ANN & Signal Architecture

This layer implements the "Intelligence" of FireGuard AI. It processes raw sensor data into high-confidence results using **TinyML** principles.

---

## 🎨 AI Engine (Artificial Neural Network)
- **Model Topology:** 7-8-4-3 MLP.
- **Layers:**
  - **Input (7):** Temperature, Humidity, Smoke Level, Delta-T, Delta-S, Smoke-Accel, Flame IR.
  - **Hidden 1 (8):** Shared feature weights (ReLU).
  - **Hidden 2 (4):** Distilled feature logic (ReLU).
  - **Output (3):** Safe, Warning, Danger (Softmax).
- **Inference Speed:** <1ms on Cortex-M3 (72MHz).
- **Weights:** Compressed as static const header files (C-Inference).

---

## 🌪 Signal Processing & Intelligence
### 1. **Filtration (Kalman Filter)**
- Implements 1D Scalar Kalman Filters to remove DAC noise and jitter.
- Parameters tuned for individual sensor dynamics (Q/R parameters).

### 2. **PostProcessing (Stabilization)**
- **Majority Voting:** Results must be confirmed across multiple cycles.
- **Debounce Filter:** Preventing state flapping during transitions.
- **Cooldown Timer:** Maintains alert states after a threat has passed for safe exit.

### 3. **Diagnostics (Self-Check AI)**
- **Confidence Tracking:** Monitors model output certainty.
- **Confidence Entropy:** Calculates result distribution quality.
- **Degradation Detection:** If entropy is high or confidence is low, the system raises an `ERROR` flag.

---

## 🏗 ML Workflow (MLOps)
Data collected from STM32 is used to retrain the PyTorch model (`model/src/train.py`), then automatically exported to `EdgeAI/Inference/fire_model_weights.h`.
