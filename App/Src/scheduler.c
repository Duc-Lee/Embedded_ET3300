#include "scheduler.h"
#include "main.h"
#include <string.h>

/* Khai bao cac ham tac vu thuc su thuc thi (se duoc define o sensor_manager, alarm_manager...) */
extern void Task_SensorScan_Cb(void);
extern void Task_UIRefresh_Cb(void);
extern void Task_AlarmBlink_Cb(void);
extern void Task_ButtonScan_Cb(void);
extern void Task_Diag_Cb(void);

/* Danh dach Task mac dinh */
static Task_t task_list[MAX_TASKS] = {
    {Task_SensorScan_Cb, 2000, 0, 1},  /* 2 giay/lan doc cam bien & AI */
    {Task_UIRefresh_Cb,   500, 0, 1},  /* 0.5 giay/lan cap nhat LCD */
    {Task_AlarmBlink_Cb,  200, 0, 1},  /* 0.2 giay/lan nhap nhay LED khi bao dong */
    {Task_ButtonScan_Cb,   50, 0, 1},  /* 50ms/lan quet nut bam (Debounce) */
    {Task_Diag_Cb,       5000, 0, 1}   /* 5 giay/lan hien thi chẩn đoán AI */
};

void Scheduler_Init(void) {
    for (int i = 0; i < MAX_TASKS; i++) {
        task_list[i].last_tick = HAL_GetTick();
    }
}

void Scheduler_Run(void) {
    uint32_t current_tick = HAL_GetTick();

    for (int i = 0; i < MAX_TASKS; i++) {
        if (task_list[i].enabled && (current_tick - task_list[i].last_tick >= task_list[i].period_ms)) {
            task_list[i].last_tick = current_tick;
            task_list[i].callback(); /* Thuc thi tac vu */
        }
    }
}

void Scheduler_SetTaskPeriod(TaskID_t id, uint32_t period) {
    if (id < MAX_TASKS) task_list[id].period_ms = period;
}

void Scheduler_EnableTask(TaskID_t id, uint8_t enable) {
    if (id < MAX_TASKS) task_list[id].enabled = enable;
}
