#ifndef __USER_MIDDLEWARE_API_H
#define __USER_MIDDLEWARE_API_H

#include "public.h"



uint8_t get_port_type(uint8_t id);

/**
 * @brief 获取指定端口的协议类型
 * @param id 端口ID
 * @return 协议状态值
 */
uint8_t get_port_protocol(uint8_t id);

/**
 * @brief 获取指定端口当前角色
 * @param id 端口ID
 * @return 端口角色值
 */
uint8_t get_port_role(uint8_t id);

/**
 * @brief 获取指定端口的稳定角色
 * @param id 端口ID
 * @return 稳定角色值
 */
uint8_t get_port_steady_role(uint8_t id);

/**
 * @brief 获取指定端口的协议电压
 * @param id 端口ID
 * @return 电压值(mV)
 */
uint16_t get_port_protocol_voltage(uint8_t id);

/**
 * @brief 获取指定端口的协议电流
 * @param id 端口ID
 * @return 电流值(mA)
 */
uint16_t get_port_protocol_current(uint8_t id);

/**
 * @brief 获取指定端口的目标电压
 * @param id 端口ID
 * @return 目标电压值(mV)
 */
uint16_t get_port_target_voltage(uint8_t id);

/**
 * @brief 获取指定端口的目标电流
 * @param id 端口ID
 * @return 目标电流值(mA)
 */
uint16_t get_port_target_current(uint8_t id);

/**
 * @brief 获取指定端口的实际电压
 * @param id 端口ID
 * @return 实际电压值(mV)
 */
uint16_t get_port_actual_voltage(uint8_t id);

/**
 * @brief 获取指定端口的实际电流
 * @param id 端口ID
 * @return 实际电流值(mA)
 */
uint16_t get_port_actual_current(uint8_t id);

int8_t get_sys_bat_temp(void);



uint8_t get_port_project_trig(uint8_t id);

uint8_t get_port_project_flag(uint8_t id);

/**
 * @brief 设置PSTOP使能
 * @param state 状态
 */
void set_power_pstop(uint8_t ip ,uint8_t state);    


/**
 * @brief 获取指定通道的 PSTOP 状态
 * @param ip 通道索引
 * @return 1: 使能  0: 禁止
 */
uint8_t get_power_pstop(uint8_t ip);

uint16_t get_battery_capacity_percent(void);

uint16_t get_battery_voltage(void);

int8_t get_sys_pcb_temp(void);  

#endif
