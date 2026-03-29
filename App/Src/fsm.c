#include "fsm.h"
#include "alarm_manager.h"
#include "display_manager.h"

static SysState_t current_state = SYS_STATE_INIT;

void FSM_Init(void) {
    current_state = SYS_STATE_INIT;
}

SysState_t FSM_GetState(void) {
    return current_state;
}

/**
 * @brief Hành động khi vào một trạng thái mới (Entry Action)
 */
void FSM_OnEntry(SysState_t new_state) {
    switch (new_state) {
        case SYS_STATE_IDLE:
            AlarmManager_AllOff();
            AlarmManager_Update(FIRE_SAFE);
            break;

        case SYS_STATE_WARNING:
            AlarmManager_Update(FIRE_WARNING);
            /* Nhấp nháy LED đỏ 3 lần để cảnh báo */
            for (int i = 0; i < 3; i++) {
                AlarmManager_Update(FIRE_WARNING);
                HAL_Delay(200);
                AlarmManager_AllOff();
                HAL_Delay(200);
            }
            break;

        case SYS_STATE_DANGER:
            AlarmManager_Update(FIRE_DANGER);
            break;

        case SYS_STATE_RECOVERY:
            AlarmManager_AllOff();
            break;

        default:
            break;
    }
}

/**
 * @brief Xử lý sự kiện và thực hiện chuyển trạng thái
 * Bảng chuyển trạng thái (State Transition Table):
 *
 * Current State | Event        | Next State   | Action
 * --------------|--------------|--------------|------------------
 * INIT          | INIT_DONE    | IDLE         | Hiển thị màn chính
 * IDLE          | AI_WARN      | WARNING      | Đèn vàng, LCD cảnh báo
 * IDLE          | AI_DANGER    | DANGER       | Còi, đèn đỏ liên tục
 * WARNING       | AI_SAFE      | IDLE         | Tắt cảnh báo
 * WARNING       | AI_DANGER    | DANGER       | Leo thang cảnh báo
 * DANGER        | ACK          | RECOVERY     | Ghi nhận xử lý
 * RECOVERY      | SENSOR_OK    | IDLE         | Phục hồi bình thường
 */
void FSM_HandleEvent(SysEvent_t event) {
    SysState_t next_state = current_state;

    switch (current_state) {
        case SYS_STATE_INIT:
            if (event == SYS_EVENT_INIT_DONE) next_state = SYS_STATE_IDLE;
            break;

        case SYS_STATE_IDLE:
            if (event == SYS_EVENT_AI_WARN)   next_state = SYS_STATE_WARNING;
            if (event == SYS_EVENT_AI_DANGER)  next_state = SYS_STATE_DANGER;
            break;

        case SYS_STATE_WARNING:
            if (event == SYS_EVENT_AI_SAFE)   next_state = SYS_STATE_IDLE;
            if (event == SYS_EVENT_AI_DANGER)  next_state = SYS_STATE_DANGER;
            break;

        case SYS_STATE_DANGER:
            if (event == SYS_EVENT_ACK)        next_state = SYS_STATE_RECOVERY;
            break;

        case SYS_STATE_RECOVERY:
            if (event == SYS_EVENT_SENSOR_OK)  next_state = SYS_STATE_IDLE;
            if (event == SYS_EVENT_AI_DANGER)  next_state = SYS_STATE_DANGER;
            break;

        default:
            next_state = SYS_STATE_INIT;
            break;
    }

    /* Chỉ thực thi Entry Action khi có chuyển trạng thái thực sự */
    if (next_state != current_state) {
        current_state = next_state;
        FSM_OnEntry(next_state);
    }
}
