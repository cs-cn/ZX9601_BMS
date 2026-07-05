#include "timer.h"

volatile struct timer_device soft_timer[TIMER_ID_MAX] = {0};

static bool is_soft_timer_empty(void) {
    int i = 0;
    for (i = 0; i < TIMER_ID_MAX; i++) {
        if (soft_timer[i].state != TIMER_STATE_IDLE)
            return false;
    }
    return true;
}

static int8_t get_soft_timer_idx(uint32_t time) {
    int8_t i = 0;
    if (time == 0) {
        return -1;
    }

    for (i = 0; i < TIMER_ID_MAX; i++) {
        if (soft_timer[i].state == TIMER_STATE_IDLE)
            return i;
    }
    return -1;
}

static void timer_callback(void) {
    for (uint8_t i = 0; i < TIMER_ID_MAX; i++) {
        if (soft_timer[i].state == TIMER_STATE_RUNNING) {
            soft_timer[i].timer_cnt++;
            if (soft_timer[i].timer_cnt >= soft_timer[i].callback_trigger_cnt) {
                soft_timer[i].timer_cb(soft_timer[i].id);
                soft_timer[i].timer_cnt = 0;
            }
        }
    }
}

bool timer_is_used(int8_t timer_id) {
    return soft_timer[timer_id].state != TIMER_STATE_IDLE;
}

// time:必须是100的倍数
int8_t timer_request(uint32_t time,uint8_t id,pFuncId soft_timer_callback) {
    int8_t timer_id = get_soft_timer_idx(time);
    if (timer_id < 0) {
        return timer_id;
    }
    if((time < TIMER_PERIOD) || (time % TIMER_PERIOD)) {
        return -1;
    }
    soft_timer[timer_id].period = time;
    soft_timer[timer_id].timer_cb = soft_timer_callback;
    soft_timer[timer_id].id = id;
    soft_timer[timer_id].timer_cnt = 0;
    soft_timer[timer_id].callback_trigger_cnt = time / TIMER_PERIOD;
    soft_timer[timer_id].state = TIMER_STATE_RUNNING;
    hal_timer_start(TIM_ID1, CLK_MODE_US, TIMER_PERIOD);
    hal_timer_register_callback(TIM_ID1, timer_callback);

    return timer_id;
}

void timer_suspend(uint8_t timer_id) {
    soft_timer[timer_id].state = TIMER_STATE_SUSPEND;
    soft_timer[timer_id].timer_cnt = 0;
}

void timer_resume(uint8_t timer_id) {
    if (soft_timer[timer_id].state == TIMER_STATE_SUSPEND) {
        soft_timer[timer_id].state = TIMER_STATE_RUNNING;
        soft_timer[timer_id].timer_cnt = 0;
    }
}

void timer_reset(uint8_t timer_id) {
    soft_timer[timer_id].timer_cnt = 0;
}

void timer_release(uint8_t timer_id) {
    soft_timer[timer_id].state = TIMER_STATE_IDLE;
    soft_timer[timer_id].period = 0;
    soft_timer[timer_id].timer_cb = NULL;
    soft_timer[timer_id].timer_cnt = 0;
    soft_timer[timer_id].callback_trigger_cnt = 0;
    
    if (is_soft_timer_empty()) {
        hal_timer_stop(TIM_ID1);
    }
}
