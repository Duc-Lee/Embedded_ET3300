#include "sensor_manager.h"
#include "flash_manager.h"
#include "comm_protocol.h"
#include "alarm_manager.h"
#include "display_manager.h"
#include "data_buffer.h"
#include "debug_uart.h"
#include "fsm.h"

#include "../EdgeAI/Inference/ai_engine.h"
#include "../EdgeAI/Inference/kalman_filter.h"
#include "../EdgeAI/Preprocessing/signal_processing.h"
#include "../EdgeAI/PostProcessing/post_processing.h"
#include "../EdgeAI/Diagnostics/ai_diagnostics.h"

#include "../Modules/DHT22/dht22.h"
#include "../Modules/MQ2/mq2.h"
#include "../Core/Inc/config.h"

static SystemHealth_t     health      = {0};
static uint16_t           telemtry_id = 0;
static uint32_t           boot_tick   = 0;

static KalmanFilter_t     kf_temp, kf_humi, kf_smoke;
static MovingAvgFilter_t  maf_smoke;
static Debounce_t         ai_debounce;
static Cooldown_t         fire_cooldown;
static CircularBuffer_t   hist_buf;

static float              prev_temp   = 25.0f;
static float              prev_smoke  = 0.0f;
static float              pp_smoke    = 0.0f;

void SensorManager_Init(void) {
    boot_tick = HAL_GetTick();

    float saved_temp, saved_smoke;
    if (Flash_LoadConfig(&saved_temp, &saved_smoke) == HAL_OK) {
        prev_temp = saved_temp;
        prev_smoke = saved_smoke;
    }

    AI_Init();
    AIDiag_Init();
    Debounce_Init(&ai_debounce);
    Cooldown_Init(&fire_cooldown);
    MAF_Init(&maf_smoke);

    Kalman_Init(&kf_temp,  25.0f, KALMAN_Q_TEMPERATURE, KALMAN_R_TEMPERATURE);
    Kalman_Init(&kf_humi,  60.0f, KALMAN_Q_HUMIDITY,    KALMAN_R_HUMIDITY);
    Kalman_Init(&kf_smoke, 100.0f, KALMAN_Q_SMOKE,       KALMAN_R_SMOKE);

    CBuf_Init(&hist_buf);
    DHT22_Init();
    MQ2_Init();
    AlarmManager_Init();
    DisplayManager_Init();
}

SM_Error_t SensorManager_Process(void) {
    health.uptime_ms = HAL_GetTick() - boot_tick;
    health.total_scans++;

    /* Sensing Layer */
    float r_temp = health.temperature;
    DHT22_Data_t dht_raw;
    if (DHT22_ReadData(&dht_raw) != 0) health.error_flags |= SM_ERR_DHT22;
    float r_smoke = (float)MQ2_ReadRaw();
    float r_flame = (float)HAL_ADC_GetValue(&hadc1); /* Flame Sensor PA4 */

    /* Preprocessing */
    health.temperature = Kalman_Update(&kf_temp, r_temp);
    health.humidity    = Kalman_Update(&kf_humi, (float)dht_raw.hum);
    float f_smoke      = Kalman_Update(&kf_smoke, MAF_Update(&maf_smoke, r_smoke));

    FeatureVector_t features;
    Feature_Compute(&features, health.temperature, health.humidity, f_smoke, 
                    prev_temp, prev_smoke, pp_smoke);
    
    prev_temp = health.temperature;
    pp_smoke  = prev_smoke;
    prev_smoke = f_smoke;

    /* Inference Engine (7-Features) */
    AI_Input_t ai_in = {
        .temperature = features.temperature,
        .humidity    = health.humidity,
        .smoke_level = features.smoke_level,
        .delta_temp  = features.delta_temp,
        .delta_smoke = features.delta_smoke,
        .smoke_accel = features.smoke_accel,
        .flame_level = r_flame
    };
    health.ai_result = AI_Predict(ai_in);

    /* Postprocessing & Stabilization */
    Fire_Status_t confirmed = Debounce_Update(&ai_debounce, health.ai_result.label);
    Fire_Status_t final     = Cooldown_Apply(&fire_cooldown, confirmed);

    /* Diagnostics Update */
    AIDiag_Record(&(health.ai_result), &ai_in);
    
    /* Control Logic (FSM & Actuators) */
    SysEvent_t event = (final == FIRE_DANGER) ? SYS_EVENT_AI_DANGER : 
                       (final == FIRE_WARNING) ? SYS_EVENT_AI_WARN : SYS_EVENT_AI_SAFE;
    FSM_HandleEvent(event);
    
    AlarmManager_Update(final);
    Display_Data_t d_disp = {health.temperature, health.humidity, (f_smoke/4095.0f)*100.0f, final};
    DisplayManager_Update(&d_disp);

    /* Telemetry Layer */
    TelemetryPacket_t pkt = {
        .start = PKT_START_BYTE, .msg_id = telemtry_id++, .sys_state = (uint8_t)FSM_GetState(),
        .temperature = health.temperature, .humidity = health.humidity, .smoke_pct = d_disp.smoke_pct,
        .ai_confidence = health.ai_result.confidence, .fire_label = (uint8_t)final, .end = PKT_END_BYTE
    };
    Comm_SendTelemetry(&pkt);

    Debug_LogSensor(health.temperature, health.humidity, d_disp.smoke_pct, health.ai_result, FSM_GetState());

    return health.error_flags;
}
