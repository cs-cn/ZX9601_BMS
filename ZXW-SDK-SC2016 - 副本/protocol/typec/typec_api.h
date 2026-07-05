#ifndef __TYPEC_API_H__
#define __TYPEC_API_H__

#include "types.h"
#include "typec.h"
#include "pd.h"

enum typec_info_write {
    TYPEC_INFO_INIT,
    TYPEC_INFO_DEINIT,
    TYPEC_INFO_CONFIG_ROLE,
    TYPEC_INFO_CONFIG_RP_SRC,
    TYPEC_INFO_CONFIG_TOGGLE,
};

struct typec_drp_period {
    uint8_t period :4;
    uint8_t duty :4;
};

union typec_api_data {
    enum cc_role role;
    uint16_t drp_toggle;
    uint16_t rp_value;
    int reserve; 
};

bool typec_info_write(uint8_t typec_id,uint8_t cmd, uint32_t data);

/**
 * @brief 初始化指定 Type-C 端口的控制/状态数据
 *
 * @param typec_id Type-C 端口编号
 * @return true    初始化成功
 * @return false   初始化失败
 */
static inline bool typec_api_port_init(uint8_t typec_id) {
    return typec_info_write(typec_id,TYPEC_INFO_INIT,0);
}

/**
 * @brief 去初始化指定 Type-C 端口
 *
 * @param typec_id Type-C 端口编号
 * @return true    去初始化成功
 * @return false   去初始化失败
 */
static inline bool typec_api_port_deinit(uint8_t typec_id) {
    return typec_info_write(typec_id,TYPEC_INFO_DEINIT,0);
}

/**
 * @brief Type-C 子系统的周期性轮询函数，需在主循环中调用
 *
 * @param typec_id Type-C 端口编号
 */
static inline void typec_api_loop(uint8_t typec_id) {
    typec_contract_loop(typec_id);
    pd_contract_loop(typec_id);// PD 协议的loop 不要直接暴漏在应用层
}

/**
 * @brief 设置 Type-C 端口的数据/电源角色
 *
 * @param typec_id Type-C 端口编号
 * @param role     要设置的 cc 角色（enum cc_role）
 * @return true    设置成功
 * @return false   设置失败或参数错误
 */
static inline bool typec_api_config_role(uint8_t typec_id,enum cc_role role) {
    return typec_info_write(typec_id,TYPEC_INFO_CONFIG_ROLE,role);
}

/**
 * @brief 配置源端 Rp 值（用于模拟特定电流源能力）
 *
 * @param typec_id Type-C 端口编号
 * @param rp_value Rp 的数值（单位依据实现，通常 mA 或寄存器值）
 * @return true    配置成功
 * @return false   配置失败
 */
static inline bool typec_api_config_rp_src(uint8_t typec_id,uint16_t rp_value) {
    return typec_info_write(typec_id,TYPEC_INFO_CONFIG_RP_SRC,rp_value);
}

/**
 * @brief 设置 DRP 切换的周期与占空比
 *
 * @param typec_id Type-C 端口编号
 * @param period   切换周期（单位/值根据实现）
 * @param duty     占空比（0-15）
 * @return true    配置成功
 * @return false   配置失败
 */
static inline bool typec_api_config_toggle(uint8_t typec_id,uint8_t period,uint8_t duty) {
    uint32_t drp_toggle = period << 4 | duty;
    return typec_info_write(typec_id,TYPEC_INFO_CONFIG_TOGGLE,drp_toggle);
}

#endif
