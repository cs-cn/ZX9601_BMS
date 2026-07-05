#ifndef __TIMER_H__
#define __TIMER_H__

#include <device.h>

#define TIMER_ID_MAX 5
#define TIMER_PERIOD 100 //us

enum timer_state {
    TIMER_STATE_IDLE,
    TIMER_STATE_RUNNING,
    TIMER_STATE_SUSPEND,
};

struct timer_device {
    enum timer_state state;
    uint8_t callback_trigger_cnt;
    uint8_t timer_cnt;
    pFuncId timer_cb;
    uint32_t period;
    uint8_t id;
};

extern volatile struct timer_device soft_timer[TIMER_ID_MAX];

/**
 * @brief 请求创建一个软件定时器
 * 
 * @param[in] time 定时器周期，单位为TIMER_PERIOD的倍数
 * @param[in] id 定时器ID，范围0到TIMER_ID_MAX-1
 * @param[in] soft_timer_callback 定时器回调函数指针
 * @return int8_t 成功返回0，失败返回负值
 */
int8_t timer_request(uint32_t time,uint8_t id,pFuncId soft_timer_callback);

/**
 * @brief 挂起指定ID的定时器
 * 
 * @param[in] timer_id 要挂起的定时器ID
 */
void timer_suspend(uint8_t timer_id);

/**
 * @brief 恢复指定ID的定时器运行
 * 
 * @param[in] timer_id 要恢复的定时器ID
 */
void timer_resume(uint8_t timer_id);

/**
 * @brief 重置指定ID的定时器
 * 
 * @param[in] timer_id 要重置的定时器ID
 */
void timer_reset(uint8_t timer_id);

/**
 * @brief 释放指定ID的定时器资源
 * 
 * @param[in] timer_id 要释放的定时器ID
 */
void timer_release(uint8_t timer_id);

/**
 * @brief 检查指定ID的定时器是否正在使用中
 * 
 * @param[in] timer_id 要检查的定时器ID
 * @return bool 正在使用返回true，未使用返回false
 */
bool timer_is_used(int8_t timer_id);

#endif
