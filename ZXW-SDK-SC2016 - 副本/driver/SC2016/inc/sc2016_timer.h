#ifndef __SC2016_TIMER_H__
#define __SC2016_TIMER_H__

#include "types.h"

#define TIM_NUM     (3)

typedef enum {
    TIM_ID0 = 0,
    TIM_ID1,
    TIM_ID2,
    TIM_ID_MAX
} TIM_ID;

typedef enum {
    DP_POSEDGE,
    DP_NEGEDGE,
    DP_EDGES,
    DM_POSEDGE,
    DM_NEGEDGE,
    DM_EDGES,
    START_NOW,
} CAP_SEL;

typedef enum {
    CLK_SRC_375KHz,
    CLK_SRC_12MHz
} CLK_SRC;

typedef enum {
    CLK_MODE_MS,
    CLK_MODE_US
} CLK_MODE;

/**
 * @brief 自定义配置timer功能
 *
 * @param id timer编号
 * @param clk_src timer使用的时钟频率
 * @param clk_scale  timer的分频比
 * @param ccr 计时长度
 */
void hal_timer_config(uint8_t id, CLK_SRC clk_src, uint32_t clk_scale, uint32_t ccr);

/**
 * @brief timer死延时
 *
 * @param id timer编号
 * @param timer_mode timer的工作模式 CLK_MODE_US/CLK_MODE_MS
 * @param time delay时间 us/ms
 */
void hal_timer_delay(uint8_t id, CLK_MODE timer_mode, uint32_t time);

/**
 * @brief 开启timer定时
 *
 * @param id timer编号
 * @param timer_mode timer的工作模式 CLK_MODE_US/CLK_MODE_MS
 * @param time 定时时间 us/ms
 */
void hal_timer_start(uint8_t id, CLK_MODE timer_mode, uint32_t time);

/**
 * @brief 暂停timer定时中断
 *
 * @param id timer编号
 */
void hal_timer_suspend(uint8_t id);

/**
 * @brief 恢复timer定时中断
 *
 * @param id timer编号
 */
void hal_timer_resume(uint8_t id);

/**
 * @brief 使能timer中断
 *
 * @param id timer编号
 * @param en true:  使能中断
 *           false: 关闭中断
 */
void hal_timer_enable_intr(uint8_t id, bool en);

/**
 * @brief
 *
 * @param id timer编号
 * @param timer_mode timer的工作模式 CLK_MODE_US/CLK_MODE_MS
 * @return uint16_t timer已经计时的时间 us/ms
 */
uint16_t hal_timer_get_count_time(uint8_t id, CLK_MODE timer_mode);

/**
 * @brief 重新设置timer auto-reload的时钟counter
 *
 * @param id timer编号
 * @param time 需要配置的auto-reload值
 */
void hal_timer_set_reload(uint8_t id, uint32_t time);

/**
 * @brief 清零timer当前的计时count
 *
 * @param id timer编号
 */
void hal_timer_reset_count(uint8_t id);

/**
 * @brief 配置timer capture DPDM电平、沿变化时间
 *
 * @param id timer编号
 * @param en 开启或关闭capture
 * @param start capture起始条件
 * @param end capture结束条件
 * @param clk_src timer使用的时钟频率，12M时精度为1us，375K时精度为40us
 */
void hal_timer_capture_config(uint8_t id, bool en, CAP_SEL start, CAP_SEL end, CLK_SRC clk_src);

/**
 * @brief 重新开始timer capture功能
 *
 * @param id timer编号
 */
void hal_timer_start_capture(uint8_t id);

/**
 * @brief 关闭timer计时
 *
 * @param id timer编号
 */
void hal_timer_stop(uint8_t id);

/**
 * @brief 查询timer是否被使能
 *
 * @param id timer编号
 * @return true
 * @return false
 */
bool hal_timer_is_enable(uint8_t id);

/**
 * @brief 注册timer计时回调函数
 *
 * @param id timer编号
 * @param p_timer_cb timer计时达到后的回调函数
 */
void hal_timer_register_callback(uint8_t id, pFunc p_timer_cb);

#endif
