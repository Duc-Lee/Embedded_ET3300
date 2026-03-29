import sys
import serial
import struct
import numpy as np
import pyqtgraph as pg
from PyQt6.QtWidgets import QApplication, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout, QLabel
from PyQt6.QtCore import QTimer, Qt

# Dinh nghia Packet (Khop voi comm_protocol.h tren STM32)
# Structure: Header(1) + ID(2) + State(1) + T(4) + H(4) + S(4) + Conf(4) + Label(1) + CS(1) + End(1)
PKT_STRUCT = "<B H B f f f f B B B" 
PKT_SIZE = struct.calcsize(PKT_STRUCT)

class FireGuardMonitor(QMainWindow):
    def __init__(self, port='COM1', baud=115200):
        super().__init__()
        self.setWindowTitle("AIoT Fire Guard - Real-time Edge AI Monitor")
        self.resize(1000, 700)
        
        # Init Serial
        try:
            self.ser = serial.Serial(port, baud, timeout=0.1)
        except:
            print(f"Error: Could not open port {port}")
            sys.exit(1)

        # UI Setup
        self.init_ui()
        
        # Data Buffers
        self.ptr = 0
        self.data_temp = np.zeros(100)
        self.data_smoke = np.zeros(100)
        self.data_conf = np.zeros(100)
        
        # Timer for updates
        self.timer = QTimer()
        self.timer.timeout.connect(self.update_plot)
        self.timer.start(50)

    def init_ui(self):
        main_widget = QWidget()
        self.setCentralWidget(main_widget)
        layout = QVBoxLayout(main_widget)
        
        # Upper info cards
        info_layout = QHBoxLayout()
        self.lbl_status = QLabel("SYSTEM: IDLE")
        self.lbl_status.setStyleSheet("font-size: 20pt; color: white; background: green; padding: 10px; border-radius: 5px")
        self.lbl_ai = QLabel("AI: SAFE (100%)")
        self.lbl_ai.setStyleSheet("font-size: 16pt; color: yellow; background: #222; padding: 10px; border-radius: 5px")
        info_layout.addWidget(self.lbl_status)
        info_layout.addWidget(self.lbl_ai)
        layout.addLayout(info_layout)

        # Plot Widgets
        self.plot_sensor = pg.PlotWidget(title="Sensors Trend (Temp & Smoke %)")
        self.plot_conf = pg.PlotWidget(title="AI Model Confidence (%)")
        
        layout.addWidget(self.plot_sensor)
        layout.addWidget(self.plot_conf)
        
        self.curve_temp = self.plot_sensor.plot(pen='r', name='Temp')
        self.curve_smoke = self.plot_sensor.plot(pen='b', name='Smoke %')
        self.curve_conf = self.plot_conf.plot(pen='g', name='Confidence')

    def update_plot(self):
        if self.ser.in_waiting >= PKT_SIZE:
            raw = self.ser.read(PKT_SIZE)
            try:
                # Parse Packet
                data = struct.unpack(PKT_STRUCT, raw)
                if data[0] == 0xAA and data[-1] == 0x55:
                    _, mid, state, t, h, s, conf, label, cs, _ = data
                    
                    # Update Graphs
                    self.data_temp = np.roll(self.data_temp, -1)
                    self.data_smoke = np.roll(self.data_smoke, -1)
                    self.data_conf = np.roll(self.data_conf, -1)
                    
                    self.data_temp[-1] = t
                    self.data_smoke[-1] = s
                    self.data_conf[-1] = conf * 100
                    
                    self.curve_temp.setData(self.data_temp)
                    self.curve_smoke.setData(self.data_smoke)
                    self.curve_conf.setData(self.data_conf)
                    
                    # Update Status UI
                    states = ["INIT", "IDLE", "WARNING", "DANGER", "RECOVERY"]
                    labels = ["SAFE", "WARNING", "FIRE"]
                    self.lbl_status.setText(f"SYSTEM: {states[state]}")
                    self.lbl_ai.setText(f"AI: {labels[label]} ({conf*100:.1f}%)")
                    
                    if state == 3: # Danger
                        self.lbl_status.setStyleSheet("font-size: 24pt; font-weight: bold; color: white; background: red; padding: 10px")
                    elif state == 2: # Warning
                        self.lbl_status.setStyleSheet("font-size: 20pt; color: black; background: orange; padding: 10px")
                    else:
                        self.lbl_status.setStyleSheet("font-size: 20pt; color: white; background: green; padding: 10px")

            except Exception as e:
                print(f"Parse error: {e}")

if __name__ == "__main__":
    app = QApplication(sys.argv)
    # Thay doi 'COM1' thanh cong COM that cua STM32
    window = FireGuardMonitor(port='COM3') 
    window.show()
    sys.exit(app.exec())
