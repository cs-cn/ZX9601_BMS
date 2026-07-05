#ifndef __PD_API_H__
#define __PD_API_H__

#include "types.h"
#include "pd.h"

#define XIAOMI_PD_VID   0x2717

enum pd_info_write {
    //common
    PD_INFO_ENABLE_PD = 1,
    PD_INFO_DISABLE_PD,
    PD_INFO_SEND_SOFTRESET,
    PD_INFO_SEND_HARDRESET,
    PD_INFO_POWER_SWAP,
    PD_INFO_DATA_SWAP,
    PD_INFO_VCOON_SWAP,
    //src
    PD_INFO_SRC_SET_PDO,
    PD_INFO_SEND_SRC_CAP,
    PD_INFO_SEND_AVS_PDO,
    //snk
    PD_INFO_REQUEST_PDO,
    PD_INFO_GET_SNK_CAP_EXT,
    PD_INFO_GET_SNK_BATTERY_CAP,
    PD_INFO_GET_SNK_BATTERY_STATUS,
    PD_INFO_SNK_SET_EPR_MODE,
    //other
    PD_INFO_SET_CC_PATH,
};

union pd_api_data {
    uint32_t pdo;
    uint8_t path;
    bool enable;
    int reserve; 
};

bool pd_info_write(uint8_t typec_id,uint8_t cmd, uint32_t data);

//common

/**
 * @brief 启用或禁用指定 Type-C 端口的 PD 协议处理
 *
 * @param typec_id Type-C 端口编号
 * @param enable   true: 启用 PD; false: 禁用 PD
 * @return true    操作成功
 * @return false   操作失败
 */
static inline bool pd_api_enable(uint8_t typec_id, bool enable) {
    if(enable) {
        return pd_info_write(typec_id, PD_INFO_ENABLE_PD, 0);
    } else {
        return pd_info_write(typec_id, PD_INFO_DISABLE_PD, 0);
    }
}

/**
 * @brief 对指定端口发起电源角色交换（Power Role Swap）请求
 *
 * @param typec_id Type-C 端口编号
 * @return true    请求发起成功
 * @return false   请求发起失败
 */
static inline bool pd_api_pwr_swap(uint8_t typec_id) {
    return pd_info_write(typec_id, PD_INFO_POWER_SWAP, 0);
}

/**
 * @brief 对指定端口发起数据角色交换（Data Role Swap）请求
 *
 * @param typec_id Type-C 端口编号
 * @return true    请求发起成功
 * @return false   请求发起失败
 */
static inline bool pd_api_data_swap(uint8_t typec_id) {
    return pd_info_write(typec_id, PD_INFO_DATA_SWAP, 0);
}

/**
 * @brief 对指定端口发起 VCONN 角色切换请求
 *
 * @param typec_id Type-C 端口编号
 * @return true    请求发起成功
 * @return false   请求发起失败
 */
static inline bool pd_api_vconn_swap(uint8_t typec_id) {
    return pd_info_write(typec_id, PD_INFO_VCOON_SWAP, 0);
}

/**
 * @brief 对指定端口发送软件复位命令消息
 *
 * @param typec_id Type-C 端口编号
 */
static inline void pd_api_send_soft_reset(uint8_t typec_id) {
    pd_info_write(typec_id, PD_INFO_SEND_SOFTRESET, 0);
}

/**
 * @brief 对指定端口发送硬件复位命令消息
 *
 * @param typec_id Type-C 端口编号
 */
static inline void pd_api_send_hard_reset(uint8_t typec_id) {
    pd_info_write(typec_id, PD_INFO_SEND_HARDRESET, 0);
}

//src

/**
 * @brief 初始化指定端口的源端 PDO 配置（用于作为 PD 源）
 *
 * @param typec_id Type-C 端口编号
 */
static inline void pd_api_src_pdo_init(uint8_t typec_id) {
    pd_info_write(typec_id, PD_INFO_SRC_SET_PDO, 0);
}

/**
 * @brief 发送源端能力（Source Capabilities）到对端
 *
 * @param typec_id Type-C 端口编号
 */
static inline void pd_api_src_send_src_cap(uint8_t typec_id) {
    pd_info_write(typec_id, PD_INFO_SEND_SRC_CAP, 0);
}

/**
 * @brief 获取扩展的 Sink PDO信息（如果支持）
 *
 * @param typec_id Type-C 端口编号
 */
static inline void pd_api_get_sink_cap_ext(uint8_t typec_id) {
    pd_info_write(typec_id, PD_INFO_GET_SNK_CAP_EXT,0);
}

/**
 * @brief 获取扩展的 Sink 端电池支持的供电能力（如果支持）
 *
 * @param typec_id Type-C 端口编号
 */
static inline void pd_api_get_sink_battery_cap(uint8_t typec_id) {
    pd_info_write(typec_id, PD_INFO_GET_SNK_BATTERY_CAP,0);
}

/**
 * @brief 获取扩展的 Sink 能力（如果支持）
 *
 * @param typec_id Type-C 端口编号
 */
static inline void pd_api_get_sink_battery_status(uint8_t typec_id) {
    pd_info_write(typec_id, PD_INFO_GET_SNK_BATTERY_STATUS,0);
}

static inline void pd_api_src_send_avs_pdo(uint8_t typec_id,bool en) {
    pd_info_write(typec_id, PD_INFO_SEND_AVS_PDO, en);
}

//sink

/**
 * @brief 检测到src的pdo中存在epr的PDO,则应用层可以选择性进入EPR的模式
 *
 * @param typec_id Type-C 端口编号
 * @param enable   true: 启用 EPR sink; false: 禁用
 */
static inline void pd_api_snk_epr_enable(uint8_t typec_id, bool enable) {
    pd_info_write(typec_id, PD_INFO_SNK_SET_EPR_MODE, enable);
}

/**
 * @brief sink 向上位源请求指定的 PDO
 *
 * @param typec_id Type-C 端口编号
 * @param pdo      要请求的 PDO 值（32 位表示）
 * @return true    请求发送成功
 * @return false   请求发送失败或参数错误
 */
static inline bool pd_api_snk_request_pdo(uint8_t typec_id, uint32_t pdo) {
    return pd_info_write(typec_id, PD_INFO_REQUEST_PDO, pdo);
}


#endif
