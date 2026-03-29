/* ================================================================
 * ai_diagnostics.h - Tu kiem tra suc khoe cua AI Model
 *
 * Van de trong he thong nhung thuc te:
 *   - Cam bien bi hong: du lieu dau vao lech khoi phan phoi train
 *   - Model drift: moi truong thay doi, model cu khong con chinh xac
 *   - Inference error: ket qua AI luon thieu chac chan (entropy cao)
 *
 * Giai phap (khong can retrain):
 *   - Input Distribution Monitor: kiem tra dau vao co nam trong dai train khong
 *   - Prediction Entropy Monitor: AI "khong chac" -> canh bao nguoi dung
 *   - Confidence Histogram:       theo doi do tin cay theo thoi gian
 *   - Self-test Routine:          chay cac test case co san ket qua biet truoc
 * ================================================================ */

#ifndef AI_DIAGNOSTICS_H
#define AI_DIAGNOSTICS_H

#include <stdint.h>
#include "../Inference/ai_engine.h"

/* ---------------------------------------------------------------
 * TRANG THAI SUC KHOE CUA AI
 * --------------------------------------------------------------- */
typedef enum {
    AI_HEALTH_OK       = 0x00,  /* Hoat dong binh thuong */
    AI_HEALTH_WARN     = 0x01,  /* Co dau hieu bat thuong, van dung duoc */
    AI_HEALTH_DEGRADED = 0x02,  /* Ket qua khong dang tin, dung fallback */
} AI_HealthStatus_t;

/* Bao cao suc khoe day du */
typedef struct {
    AI_HealthStatus_t status;
    float  avg_confidence;      /* Trung binh do tin cay N frame gan nhat */
    float  entropy;             /* Shannon entropy cua output hien tai */
    uint8_t low_conf_streak;    /* So frame lien tiep co confidence thap */
    uint8_t input_out_of_range; /* Co dau vao ngoai phan phoi train? */
    uint32_t total_inferences;  /* Tong so lan suy luan da thuc hien */
} AI_HealthReport_t;

/* ---------------------------------------------------------------
 * KHAI BAO HAM
 * --------------------------------------------------------------- */

/* Khoi tao module diagnostics */
void AIDiag_Init(void);

/* Ghi nhan ket qua 1 lan inference, cap nhat health report */
void AIDiag_Record(const AI_Result_t *result, const AI_Input_t *input);

/* Lay bao cao suc khoe hien tai */
AI_HealthReport_t AIDiag_GetReport(void);

/* Chay self-test voi 3 test case biet truoc ket qua
 * Return: so test case pass (max=3) */
uint8_t AIDiag_SelfTest(void);

/* Tinh Shannon Entropy cua xac suat output (0=hoan toan chac, log2(3)=khong chac) */
float AIDiag_Entropy(const float *probs, uint8_t n);

#endif /* AI_DIAGNOSTICS_H */
