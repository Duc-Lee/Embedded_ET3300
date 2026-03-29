# Tools (PC Integration)

Tầng này giúp người dùng cuối giám sát dữ liệu và tương tác với hệ thống STM32 qua giao diện máy tính.

## Ứng dụng chính:
- **`monitor.py`**: Local Dashboard được viết bằng PyQt6 và PyQtGraph.
- **`requirements.txt`**: Danh sách thư viện cần cài đặt để chạy Dashboard.

## Tính năng:
1.  **Giao thức Binary**: Giải mã gói tin cấu trúc từ UART (Packetized Data).
2.  **Đồ thị thời gian thực**: Trực quan hóa giá trị cảm biến và Độ tin cậy (Confidence) của AI.
3.  **Trình bày trạng thái FSM**: Hiển thị trạng thái của máy trạng thái từ xa.
