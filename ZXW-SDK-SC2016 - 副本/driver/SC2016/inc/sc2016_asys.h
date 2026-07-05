#ifndef __SC2016_ASYS_H__
#define __SC2016_ASYS_H__

#include "types.h"

typedef enum {
    ACTIVE_MODE = 0x00,
    SUSPEND_MODE = 0x01,
    SHIPPING_MODE = 0x02,
    GREEN_MODE = 0x04
} ASYS_LOWPOWER_MODE;

typedef enum {
    VBUS_FORCE = 0x01,
    VCC_FORCE = 0x02,
    VBAT_FORCE = 0x04
} ASYS_FORCE_VOLTAGE;

/**
 * @brief ASYS寄存器的低功耗功能初始化
 *        包括使能PA0按键唤醒、配置GPIO中断和相关寄存器设置
 */
void hal_asys_lowpower_init(void);

/**
 * @brief 控制ASYS QONEN功能
 *
 * @param en 使能状态:
 *             true: 使能QONEN
 *             false: 禁用QONEN
 */
void hal_asys_qonen_en(bool en);

/**
 * @brief 控制ASYS电源能力
 *
 * @param en 使能状态:
 *             true: 使能电源
 *             false: 禁用电源能力
 */
void hal_asys_pwr_buffer(bool en);

/**
 * @brief 进入ASYS低功耗模式
 *
 * @param mode 低功耗模式:
 *             ACTIVE_MODE: 活动模式
 *             SUSPEND_MODE: 挂起模式
 *             SHIPPING_MODE: 运输模式
 *             GREEN_MODE: 绿色模式
 */
void hal_asys_lowpower_mode_entry(ASYS_LOWPOWER_MODE mode);

/**
 * @brief 复位ASYS模块
 */
void hal_asys_reset(void);

/**
 * @brief 向ASYS缓冲区写入数据
 *
 * @param id 缓冲区索引(0-3)
 * @param val 要写入的值
 */
void hal_asys_buffer_write(uint8_t id, uint8_t val);

/**
 * @brief 从ASYS缓冲区读取数据
 *
 * @param id 缓冲区索引(0-3)
 * @return uint8_t 读取到的值
 */
uint8_t hal_asys_buffer_read(uint8_t id);

/**
 * @brief 获取ASYS状态
 *
 * @return uint8_t ASYS状态值
 */
uint8_t hal_asys_get_st(void);

/**
 * @brief 选择强制电压
 *
 * @param en 使能状态:
 *           true: 使能强制电压
 *           false: 禁用强制电压
 * @param vol 强制电压类型:
 *            VBUS_FORCE: VBUS强制电压
 *            VCC_FORCE: VCC强制电压
 *            VBAT_FORCE: VBAT强制电压
 */
void hal_asys_force_voltage_sel(bool en, ASYS_FORCE_VOLTAGE vol);

#endif
