#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

/* Time-Triggered Task Scheduler Config */
#define MAX_TASKS 10

typedef void (*TaskCallback)(void);

typedef struct {
    TaskCallback callback;
    uint32_t     period;
    uint32_t     last_tick;
    uint8_t      is_active;
} Task_t;

/* Scheduler Core Functions */
void    Scheduler_Init(void);
uint8_t Scheduler_AddTask(TaskCallback cb, uint32_t period);
void    Scheduler_Run(void);

#endif /* SCHEDULER_H */
