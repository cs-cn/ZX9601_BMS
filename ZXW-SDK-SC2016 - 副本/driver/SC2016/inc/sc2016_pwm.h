#ifndef __SC2016_PWM_H__
#define __SC2016_PWM_H__

#include "types.h"

typedef enum {
    TPWM_CLK_SRC_375KHz,
    TPWM_CLK_SRC_12MHz
} TPWM_CLK_SRC;

typedef enum {
    PERIOD_1  = 1,
    PERIOD_8  = 8,
    PERIOD_16 = 16,
    PERIOD_32 = 32
} TPWM_PRD;


typedef enum {
    PWM_PIN0,
    PWM_PIN1,
    PWM_PIN_ALL,
} PWM_PIN_SEL;

typedef enum {
    PWM_POLY_LOW,
    PWM_POLY_HIGH,
} PWM_POLY_SEL;

typedef enum {
    PWM_48MHZ,
    PWM_24MHZ,
} PWM_CLK_SEL;
typedef enum {
    PWM_CYCLE_256,
    PWM_CYCLE_128,
    PWM_CYCLE_64,
    PWM_CYCLE_32,
} PWM_CYCLE_SEL;

typedef enum {
    PWM_DITHER_VALUE0,
    PWM_DITHER_VALUE1,
    PWM_DITHER_VALUE2,
    PWM_DITHER_VALUE3
} PWM_DITHER_VALUE_SEL;

typedef enum {
    PWM_DITHER_PERIOD0,
    PWM_DITHER_PERIOD1,
    PWM_DITHER_PERIOD2,
    PWM_DITHER_PERIOD3
} PWM_DITHER_PERIOD_SEL;

static inline void __hal_pwm_fsk_mode_disable() {
    PWM->CTRL &= ~PWM_CTRL_FSK_MODE_EN;
}
static inline void __hal_pwm_refresh() {
    PWM->CTRL |= 1;
}

/**
 * @brief 初始化PWM模块
 *
 * @param clk PWM时钟选择:
 *            PWM_48MHZ: 48MHz时钟
 *            PWM_24MHZ: 24MHz时钟
 */
void hal_pwm_init(PWM_CLK_SEL clk);

/**
 * @brief 使能或禁用PWM模块
 *
 * @param en 使能标志:
 *           true: 使能PWM
 *           false: 禁用PWM
 */
void hal_pwm_enable(bool en);

/**
 * @brief 配置PWM通道
 *
 * @param pin PWM引脚选择:
 *            PWM_PIN0: PWM引脚0
 *            PWM_PIN1: PWM引脚1
 *            PWM_PIN_ALL: 所有PWM引脚
 * @param poly PWM极性选择:
 *             PWM_POLY_LOW: 低电平有效
 *             PWM_POLY_HIGH: 高电平有效
 */
void hal_pwm_ch_config(PWM_PIN_SEL pin, PWM_POLY_SEL poly);

/**
 * @brief 禁用PWM通道
 *
 * @param pin PWM引脚选择:
 *            PWM_PIN0: PWM引脚0
 *            PWM_PIN1: PWM引脚1
 *            PWM_PIN_ALL: 所有PWM引脚
 */
void hal_pwm_ch_disable(PWM_PIN_SEL pin);

/**
 * @brief 设置PWM周期和占空比
 *
 * @param pin PWM引脚选择:
 *            PWM_PIN0: PWM引脚0
 *            PWM_PIN1: PWM引脚1
 *            PWM_PIN_ALL: 所有PWM引脚
 * @param period PWM周期值
 * @param rise_point 上升沿点
 * @param fall_point 下降沿点
 */
void hal_pwm_set_period(PWM_PIN_SEL pin, uint16_t period, uint16_t rise_point, uint16_t fall_point);

/**
 * @brief 设置PWM抖动参数
 *
 * @param value 抖动值选择
 * @param period 抖动周期选择
 * @param cnt 抖动计数值
 */
void hal_pwm_dither_set(PWM_DITHER_VALUE_SEL  value,
                        PWM_DITHER_PERIOD_SEL period,
                        uint8_t               cnt);

/**
 * @brief 配置PWM FSK模式
 *
 * @param cycle PWM周期选择
 */
void hal_pwm_fsk_mode_config(PWM_CYCLE_SEL cycle);

/**
 * @brief 使能或禁用PWM中断
 *
 * @param state 中断状态:
 *              ENABLE: 使能中断
 *              DISABLE: 禁用中断
 */
void hal_pwm_interrupt_enable(STATE state);

/**
 * @brief 获取PWM周期值
 *
 * @return uint16_t 当前PWM周期值
 */
uint16_t hal_pwm_period_get(void);

/**
 * @brief 使能或禁用PWM抖动功能
 *
 * @param state 抖动功能状态:
 *              ENABLE: 使能抖动
 *              DISABLE: 禁用抖动
 */
void hal_pwm_dither_enable(STATE state);

#endif
