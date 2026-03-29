#include "ai_engine.h"
#include <math.h>
#include <string.h>
#include "fire_model_weights.h"

static inline float relu(float x) { return (x > 0.0f) ? x : 0.0f; }

static void softmax(float *vec, int n) {
    float max_val = vec[0];
    for (int i = 1; i < n; i++) if (vec[i] > max_val) max_val = vec[i];
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        vec[i] = expf(vec[i] - max_val);
        sum += vec[i];
    }
    for (int i = 0; i < n; i++) vec[i] /= sum;
}

static void normalize_input(const AI_Input_t *in, float *out) {
    float raw[ANN_INPUT_SIZE] = {
        in->temperature, in->humidity, in->smoke_level,
        in->delta_temp, in->delta_smoke, in->smoke_accel, in->flame_level
    };
    for (int i = 0; i < ANN_INPUT_SIZE; i++) {
        out[i] = (raw[i] - NORM_MIN[i]) / NORM_RANGE[i];
        if (out[i] < 0.0f) out[i] = 0.0f;
        if (out[i] > 1.0f) out[i] = 1.0f;
    }
}

void AI_Init(void) {}

AI_Result_t AI_Predict(AI_Input_t input) {
    AI_Result_t result = {0};
    float x[ANN_INPUT_SIZE];
    normalize_input(&input, x);

    /* Deep Layer 1 (16) */
    float h1[ANN_HIDDEN1_SIZE];
    for (int j = 0; j < ANN_HIDDEN1_SIZE; j++) {
        float sum = layer1_bias[j];
        for (int i = 0; i < ANN_INPUT_SIZE; i++) sum += x[i] * layer1_weight[j][i];
        h1[j] = relu(sum);
    }

    /* Deep Layer 2 (12) */
    float h2[ANN_HIDDEN2_SIZE];
    for (int j = 0; j < ANN_HIDDEN2_SIZE; j++) {
        float sum = layer2_bias[j];
        for (int i = 0; i < ANN_HIDDEN1_SIZE; i++) sum += h1[i] * layer2_weight[j][i];
        h2[j] = relu(sum);
    }

    /* Deep Layer 3 (8) */
    float h3[ANN_HIDDEN3_SIZE];
    for (int j = 0; j < ANN_HIDDEN3_SIZE; j++) {
        float sum = layer3_bias[j];
        for (int i = 0; i < ANN_HIDDEN2_SIZE; i++) sum += h2[i] * layer3_weight[j][i];
        h3[j] = relu(sum);
    }

    /* Deep Layer 4 (4) */
    float h4[ANN_HIDDEN4_SIZE];
    for (int j = 0; j < ANN_HIDDEN4_SIZE; j++) {
        float sum = layer4_bias[j];
        for (int i = 0; i < ANN_HIDDEN3_SIZE; i++) sum += h3[i] * layer4_weight[j][i];
        h4[j] = relu(sum);
    }

    /* Output Layer (3) */
    float out[ANN_OUTPUT_SIZE];
    for (int j = 0; j < ANN_OUTPUT_SIZE; j++) {
        float sum = layer5_bias[j];
        for (int i = 0; i < ANN_HIDDEN4_SIZE; i++) sum += h4[i] * layer5_weight[j][i];
        out[j] = sum;
    }
    softmax(out, ANN_OUTPUT_SIZE);

    float max_prob = 0.0f;
    int   max_idx  = 0;
    for (int i = 0; i < ANN_OUTPUT_SIZE; i++) {
        result.probability[i] = out[i];
        if (out[i] > max_prob) {
            max_prob = out[i];
            max_idx  = i;
        }
    }
    result.label = (Fire_Status_t)max_idx;
    result.confidence = max_prob;
    return result;
}

Fire_Status_t AI_Classify(AI_Input_t input) {
    return AI_Predict(input).label;
}
