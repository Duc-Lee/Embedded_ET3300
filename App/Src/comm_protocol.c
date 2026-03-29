#include "comm_protocol.h"
#include "main.h"
#include <string.h>

extern UART_HandleTypeDef huart1;

void Comm_SendTelemetry(const TelemetryPacket_t *pkt) {
    /* GUI BINARY TRUC TIEP QUA UART ĐE GIAM LATENCY VA BANG THONG */
    /* Day la cach ma cua san pham that gui du lieu den Gateway/LTE */
    HAL_UART_Transmit(&huart1, (uint8_t *)pkt, sizeof(TelemetryPacket_t), 100);
}

/* Tinh XOR Checksum truoc khi gui (Simple Checksum) */
uint8_t Comm_CalculateChecksum(const uint8_t *data, uint16_t len) {
    uint8_t checksum = 0;
    for (int i = 0; i < len; i++) {
        checksum ^= data[i];
    }
    return checksum;
}
