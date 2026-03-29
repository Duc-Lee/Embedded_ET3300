#ifndef FSM_H
#define FSM_H

#include <stdint.h>

/* System Finite State Machine - State Definitions */
typedef enum {
    SYS_STATE_INIT = 0,
    SYS_STATE_IDLE,
    SYS_STATE_WARNING,
    SYS_STATE_DANGER,
    SYS_STATE_ERROR
} SysState_t;

/* State Machine Event Definitions */
typedef enum {
    SYS_EVENT_INIT_DONE = 0,
    SYS_EVENT_AI_SAFE,
    SYS_EVENT_AI_WARN,
    SYS_EVENT_AI_DANGER,
    SYS_EVENT_ERROR_DETECTED
} SysEvent_t;

/* FSM Core Functions */
void       FSM_Init(void);
void       FSM_HandleEvent(SysEvent_t event);
SysState_t FSM_GetState(void);

#endif /* FSM_H */
