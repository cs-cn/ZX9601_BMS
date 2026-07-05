#ifndef __USER_PORT_ACTUAL_POWER_H__
#define __USER_PORT_ACTUAL_POWER_H__

#include "public.h"
#include "all.h"


void handle_port_role_changes(void);

/**
 * @brief 端口电压电流采样初始化
 * @param None
 * @retval None
 */
void port_power_actual_init(void);

/**
 * @brief 功率计算器
 * @param voltage_mv 电压值(mV)
 * @param current_ma 电流值(mA)
 * @retval 计算后的功率值
 */
uint32_t calculate_port_power_fast(uint32_t voltage_mv, uint32_t current_ma);

/**
 * @brief 计算端口实际功率
 * @param port_id 端口ID
 * @retval 端口实际功率值(W)，如果端口MOS未使能则返回0
 */
uint8_t calculate_port_power(uint8_t port_id);

/**
 * @brief 端口实际功率计算处理函数
 * @param None
 * @retval None
 */
void port_actual_power_Calculated(void);

#endif /* __USER_PORT_ACTUAL_POWER_H__ */
