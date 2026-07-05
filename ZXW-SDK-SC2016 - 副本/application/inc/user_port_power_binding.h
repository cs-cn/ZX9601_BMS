#ifndef _USER_PORT_POWER_BINDING_H_
#define _USER_PORT_POWER_BINDING_H_

#include "all.h"

// 电源信息结构体
typedef struct {
    uint8_t ip_num;                 // 电源的IP号
    bool is_shared;                 // 是否被共享
    uint8_t shared_count;           // 共享该电源的端口数量
} power_supply_info_t;

// 端口电源绑定信息结构体
typedef struct {
    uint8_t port_id;                // 端口ID
    uint8_t bound_power_ip;         // 绑定的电源IP号
    bool is_bound;                  // 是否已绑定电源
} port_binding_info_t;

/**
 * @brief 初始化端口电源绑定管理系统
 */
void port_power_binding_init(void);

/**
 * @brief 将指定端口绑定到指定电源（最多支持POWER_NUM_MAX个电源，IP号为0-(POWER_NUM_MAX-1)）
 * @param port_id 端口ID
 * @param power_ip 电源IP号（0-(POWER_NUM_MAX-1)）
 * @return 绑定是否成功
 */
bool bind_port_to_power(uint8_t port_id, uint8_t power_ip);

/**
 * @brief 解除指定端口的电源绑定
 * @param port_id 端口ID
 * @return 解绑是否成功
 */
bool unbind_port_from_power(uint8_t port_id);

/**
 * @brief 获取指定端口绑定的电源IP号
 * @param port_id 端口ID
 * @return 电源IP号，如果未绑定则返回0xFF
 */
uint8_t get_port_bound_power_ip(uint8_t port_id);

/**
 * @brief 检查指定电源是否被共享（多个端口使用）
 * @param power_ip 电源IP号（0-(POWER_NUM_MAX-1)）
 * @return 是否被共享
 */
bool is_power_supply_shared(uint8_t power_ip);

/**
 * @brief 获取绑定到指定电源的端口数量
 * @param power_ip 电源IP号（0-(POWER_NUM_MAX-1)）
 * @return 绑定的端口数量
 */
uint8_t get_power_shared_count(uint8_t power_ip);

/**
 * @brief 获取指定端口的绑定状态
 * @param port_id 端口ID
 * @return 是否已绑定电源
 */
bool is_port_bound_to_power(uint8_t port_id);

/**
 * @brief 定时打印端口绑定的电源以及电源上的共享状态
 */
void port_power_binding_print_timed(void);

void port_power_manager(void);

#endif
