/* ================================================================
 * comm_protocol.h - Giao thuc truyen thong dieu khien (Packetized)
 * Structure de gui du lieu len Gateway mot cach an toan & xac thuc.
 * ================================================================ */

#ifndef COMM_PROTOCOL_H
#define COMM_PROTOCOL_H

#include <stdint.h>

#define PKT_START_BYTE   0xAA
#define PKT_END_BYTE     0x55

#pragma pack(push, 1) /* Bat checksum chat che, khong co padding */
typedef struct {
    uint8_t   start;        /* 0xAA */
    uint16_t  msg_id;       /* So thu tu goi tin */
    uint8_t   sys_state;    /* Trang thai FSM */
    float     temperature;
    float     humidity;
    float     smoke_pct;
    float     ai_confidence;
    uint8_t   fire_label;   /* Ket qua AI */
    uint8_t   checksum;     /* XOR checksum xac thuc du lieu */
    uint8_t   end;          /* 0x55 */
} TelemetryPacket_t;
#pragma pack(pop)

void Comm_SendTelemetry(const TelemetryPacket_t *pkt);

#endif /* COMM_PROTOCOL_H */
