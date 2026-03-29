# Fire Guard Edge AI - MLOps Pipeline

Đây là thư mục chứa toàn bộ quy trình huấn luyện và triển khai AI cho STM32.

---

## 🏗️ Cấu trúc Pipeline

1.  **Dữ liệu (Data):** Chứa các file CSV hoặc các script thu thập dữ liệu từ cảm biến thật.
2.  **Kiến trúc (Architecture):** Định nghĩa mạng Nơ-ron PyTorch (ANN) đồng nhất cho cả nền tảng Desktop và Embedded.
3.  **Huấn luyện (Training):** Sử dụng các kỹ thuật Gradient Descent để tối ưu trọng số.
4.  **Triển khai (Export):** Chuyển đổi mô hình PyTorch (.pth) sang:
    *   **ONNX:** Cho các ứng dụng Web/App.
    *   **C-Header (.h):** Cho dự án STM32 (Đây là bước quan trọng nhất).

---

## ⚡ Hướng dẫn sử dụng

### Bước 1: Thu thập Dữ liệu (Hoặc sinh giả lập)
```bash
python data/generate_dataset.py
```

### Bước 2: Huấn luyện và Xuất Mô hình
```bash
python src/train.py
```
> **Kết quả:** Các file trọng số sẽ xuất hiện tại `model/export/`. Bạn hãy copy file `.h` vào dự án STM32.

---

## 📊 Thông số Model
*   **Input:** 3 (Temperature, Humidity, Smoke Level)
*   **Layers:** 1 input, 2 Hidden (ReLU), 1 Output (Softmax)
*   **Output:** [Safe, Warning, Danger]
*   **Quantization:** Float32 (Độ chính xác cao cho Cortex-M3)
