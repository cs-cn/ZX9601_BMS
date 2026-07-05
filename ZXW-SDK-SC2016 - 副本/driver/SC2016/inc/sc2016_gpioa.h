#ifndef __SC2016_GPIOA_H__
#define __SC2016_GPIOA_H__

#include "types.h"

/**
 * @brief 配置模拟IO的工作模式
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param mode GPIO工作模式:
 *             GPIO_MODE_INPUT:  输入模式
 *             GPIO_MODE_OUTPUT: 输出模式
 */
void hal_gpio_a_mode(uint32_t pin, GPIO_MODE mode);

/**
 * @brief 配置模拟IO的工作模式（原始接口）
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param mode GPIO工作模式:
 *             0: 输入模式
 *             1: 输出模式
 */
void hal_gpio_a_mode_raw(uint32_t pin, uint32_t mode);

/**
 * @brief 配置模拟IO的上下拉电阻
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param res 上下拉电阻配置:
 *            GPIO_RES_PU:   上拉电阻
 *            GPIO_RES_PD:   下拉电阻
 *            GPIO_RES_NONE: 无上下拉电阻
 */
void hal_gpio_a_res(uint32_t pin, GPIO_RES res);

/**
 * @brief 使能模拟IO中断
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param intr 中断触发方式:
 *             GPIO_INT_RISING:  上升沿触发
 *             GPIO_INT_FALLING: 下降沿触发
 *             GPIO_INT_EDGE:    双边沿触发
 */
void hal_gpio_a_enable_intr(uint32_t pin, GPIO_INT intr);

/**
 * @brief 禁用模拟IO中断
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 */
void hal_gpio_a_disable_intr(uint32_t pin);

/**
 * @brief 设置模拟IO输出电平
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param status 输出状态:
 *               ENABLE:  输出高电平
 *               DISABLE: 输出低电平
 */
void hal_gpio_a_output(uint32_t pin, STATE status);

/**
 * @brief 设置模拟IO输出电平（原始接口）
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param status 输出状态:
 *               0: 输出低电平
 *               1: 输出高电平
 */
void hal_gpio_a_output_raw(uint32_t pin, uint32_t status);

/**
 * @brief 切换模拟IO输出电平状态
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 */
void hal_gpio_a_output_toggle(uint32_t pin);

/**
 * @brief 获取模拟IO当前输出电平状态
 *
 * @param pin GPIO引脚编号 (单个GPIO操作)
 * @retval bool 当前输出状态:
 *              true:  输出高电平
 *              false: 输出低电平
 */
bool hal_gpio_a_get_output(uint32_t pin);

/**
 * @brief 获取模拟IO当前输入电平状态
 *
 * @param pin GPIO引脚编号 (单个GPIO操作)
 * @retval bool 当前输入状态:
 *              true:  输入高电平
 *              false: 输入低电平
 */
bool hal_gpio_a_get_input(uint32_t pin);

/**
 * @brief 清除模拟IO中断标志
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 */
void hal_gpio_a_clr_intr_flag(uint32_t pin);

/**
 * @brief 获取模拟IO中断标志
 *
 * @return uint16_t 中断标志值
 */
uint16_t hal_gpio_a_get_intr_flag(void);

#endif
