#include "ai_diagnostics.h"
#include "../Inference/ai_engine.h"
#include <math.h>
#include <string.h>

/* Nguong phat hien van de */
#define LOW_CONF_THRESHOLD      0.65f   /* Duoi nguong nay la "khong chac" */
#define LOW_CONF_STREAK_MAX     5U      /* Canh bao khi co 5 frame lien tiep thieu chac */
#define ENTROPY_WARN_THRESHOLD  0.85f   /* Entropy > 0.85 = AI dang boi roi */

/* Cac dai dau vao hop le (khoang phan phoi train) */
#define INPUT_TEMP_MIN   15.0f
#define INPUT_TEMP_MAX   95.0f
#define INPUT_HUMI_MIN    5.0f
#define INPUT_HUMI_MAX   98.0f
#define INPUT_SMOK_MIN    0.0f
#define INPUT_SMOK_MAX 4095.0f

/* Bo nho noi bo */
static AI_HealthReport_t report = {0};
static float conf_history[16]   = {0};
static uint8_t conf_head        = 0U;
static uint8_t conf_count       = 0U;

/* ================================================================
 * KHOI TAO
 * ================================================================ */
void AIDiag_Init(void) {
    memset(&report,       0, sizeof(report));
    memset(conf_history,  0, sizeof(conf_history));
    conf_head  = 0U;
    conf_count = 0U;
    report.status = AI_HEALTH_OK;
}

/* ================================================================
 * TINH SHANNON ENTROPY
 * E = -sum(p * log2(p))
 * Ket qua: 0.0 (hoan toan chac chan) den log2(3)=1.585 (hoan toan khong chac)
 * ================================================================ */
float AIDiag_Entropy(const float *probs, uint8_t n) {
    float entropy = 0.0f;
    for (uint8_t i = 0; i < n; i++) {
        if (probs[i] > 1e-9f) {
            entropy -= probs[i] * log2f(probs[i]);
        }
    }
    return entropy;
}

/* ================================================================
 * GHI NHAN KET QUA INFERENCE
 * ================================================================ */
void AIDiag_Record(const AI_Result_t *result, const AI_Input_t *input) {
    report.total_inferences++;

    /* 1. Tinh entropy cua output hien tai */
    report.entropy = AIDiag_Entropy(result->probability, ANN_OUTPUT_SIZE);

    /* 2. Cap nhat lich su confidence */
    conf_history[conf_head] = result->confidence;
    conf_head               = (conf_head + 1U) % 16U;
    if (conf_count < 16U) conf_count++;

    /* Tinh trung binh confidence */
    float sum = 0.0f;
    for (uint8_t i = 0; i < conf_count; i++) sum += conf_history[i];
    report.avg_confidence = sum / (float)conf_count;

    /* 3. Theo doi streak confidence thap */
    if (result->confidence < LOW_CONF_THRESHOLD) {
        report.low_conf_streak++;
    } else {
        report.low_conf_streak = 0U;   /* Reset neu co ket qua tot */
    }

    /* 4. Kiem tra dau vao co nam trong phan phoi train khong */
    report.input_out_of_range =
        (input->temperature < INPUT_TEMP_MIN || input->temperature > INPUT_TEMP_MAX ||
         input->humidity    < INPUT_HUMI_MIN || input->humidity    > INPUT_HUMI_MAX ||
         input->smoke_level < INPUT_SMOK_MIN || input->smoke_level > INPUT_SMOK_MAX)
        ? 1U : 0U;

    /* 5. Xac dinh trang thai suc khoe tong quat */
    if (report.low_conf_streak >= LOW_CONF_STREAK_MAX ||
        report.input_out_of_range) {
        report.status = AI_HEALTH_DEGRADED;
    } else if (report.entropy > ENTROPY_WARN_THRESHOLD ||
               report.avg_confidence < LOW_CONF_THRESHOLD + 0.1f) {
        report.status = AI_HEALTH_WARN;
    } else {
        report.status = AI_HEALTH_OK;
    }
}

/* ================================================================
 * LAY BAO CAO SUC KHOE
 * ================================================================ */
AI_HealthReport_t AIDiag_GetReport(void) {
    return report;
}

/* ================================================================
 * SELF-TEST: Chay 3 test case co biet truoc ket qua
 * Dung de xac minh firmware deploy dung model hay khong
 * ================================================================ */
uint8_t AIDiag_SelfTest(void) {
    /* Du lieu test va nhan ky vong (da duoc normalize trong ai_engine) */
    static const struct {
        AI_Input_t input;
        Fire_Status_t expected;
    } test_cases[3] = {
        /* Phong binh thuong  -> SAFE    */
        {{ .temperature = 25.0f, .humidity = 70.0f, .smoke_level =  180.0f }, FIRE_SAFE    },
        /* Khoi bep           -> WARNING */
        {{ .temperature = 43.0f, .humidity = 46.0f, .smoke_level = 1700.0f }, FIRE_WARNING },
        /* Hoa hoan           -> DANGER  */
        {{ .temperature = 72.0f, .humidity = 20.0f, .smoke_level = 3500.0f }, FIRE_DANGER  },
    };

    uint8_t passed = 0U;
    for (uint8_t i = 0; i < 3U; i++) {
        Fire_Status_t result = AI_Classify(test_cases[i].input);
        if (result == test_cases[i].expected) {
            passed++;
        }
    }
    return passed;  /* Tra ve 3 neu tat ca deu pass */
}
