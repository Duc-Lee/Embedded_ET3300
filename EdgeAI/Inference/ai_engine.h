#ifndef AI_ENGINE_H
#define AI_ENGINE_H

#include <stdint.h>

/* Deep Learning (DNN) Architecture - 5 Layers (7-16-12-8-4-3) */
#define ANN_INPUT_SIZE    7
#define ANN_HIDDEN1_SIZE  16
#define ANN_HIDDEN2_SIZE  12
#define ANN_HIDDEN3_SIZE  8
#define ANN_HIDDEN4_SIZE  4
#define ANN_OUTPUT_SIZE   3


/* Multi-Sensor Feature Vector */
typedef struct {
    float temperature;    
    float humidity;       
    float smoke_level;    
    float delta_temp;     
    float delta_smoke;    
    float smoke_accel;    
    float flame_level;  
} AI_Input_t;

/* Inference Classification Labels */
typedef enum {
    FIRE_SAFE    = 0,
    FIRE_WARNING = 1,
    FIRE_DANGER  = 2
} Fire_Status_t;

/* AI Analysis Detailed Result */
typedef struct {
    Fire_Status_t label;                         
    float         probability[ANN_OUTPUT_SIZE];  
    float         confidence;                    
} AI_Result_t;

/* AI Engine - Core Functions */
void          AI_Init(void);
AI_Result_t   AI_Predict(AI_Input_t input);
Fire_Status_t AI_Classify(AI_Input_t input);

#endif /* AI_ENGINE_H */
