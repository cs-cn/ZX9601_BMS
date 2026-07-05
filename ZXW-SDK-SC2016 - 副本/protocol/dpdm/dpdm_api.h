#ifndef __DPDM_API_H__
#define __DPDM_API_H__

#include "types.h"
#include "dpdm.h"

enum dpdm_info_write {
    DPDM_INFO_SRC_INIT,
    DPDM_INFO_SNK_INIT,
    DPDM_INFO_SNK_QC2_REQUEST,
    DPDM_INFO_SNK_QC3_REQUEST,
    DPDM_INFO_PROTOCOL_INIT,
    DPDM_INFO_DEINIT,
    DPDM_INFO_MAX,
};

enum dpdm_info_read {
    DPDM_INFO_GET_BC12_READY,
    DPDM_INFO_GET_QC_READY,
};

struct dpdm_dev_request_s {
    uint16_t cur;
    uint16_t vol;
};

struct dpdm_role_config {
    uint16_t role;
};

union dpdm_api_data {
    //buffer
    //struct
    struct dpdm_dev_request_s set_request;
    uint16_t protocol;
};

bool dpdm_info_write(uint8_t dpdm_id,uint8_t cmd, union dpdm_api_data *data);
bool dpdm_info_read(uint8_t dpdm_id,uint8_t cmd, union dpdm_api_data *data);

//sink

/**
 * @brief 初始化 dpdm 端口的 sink 子系统（用于接收端）
 *
 * @param dpdm_id dpdm 端口 id
 * @return true  初始化成功
 * @return false 初始化失败
 */
static inline bool dpdm_api_port_snk_init(uint8_t dpdm_id) {
    return dpdm_info_write(dpdm_id,DPDM_INFO_SNK_INIT,0);
}

/**
 * @brief 检查 QC sink 是否就绪（快速充电协议）
 *
 * @param dpdm_id dpdm 端口 id
 * @return true  已准备好
 * @return false 未准备好
 */
static inline bool qc_api_snk_get_ready(uint8_t dpdm_id) {
    return dpdm_info_read(dpdm_id,DPDM_INFO_GET_QC_READY,0);
}

/**
 * @brief 检查 BC1.2 (BC12) sink 是否就绪
 *
 * @param dpdm_id dpdm 端口 id
 * @return true  已准备好
 * @return false 未准备好
 */
static inline bool bc12_api_snk_get_ready(uint8_t dpdm_id) {
    return dpdm_info_read(dpdm_id,DPDM_INFO_GET_BC12_READY,0);
}

/**
 * @brief 设置 QC sink 目标电压与电流
 *
 * @param dpdm_id dpdm 端口 id
 * @param vol     目标电压（mV）
 * @param curr    目标电流（mA）
 * @return true   设置成功
 * @return false  设置失败或不支持
 */
static inline bool qc_api_snk_set_vol_curr(uint8_t dpdm_id,uint16_t vol,uint16_t curr) {
    struct dpdm_dev_request_s request = {0};
    request.vol = vol;
    request.cur = curr;
    return dpdm_info_write(dpdm_id,DPDM_INFO_SNK_QC2_REQUEST,(union dpdm_api_data *)&request);
}

//source

/**
 * @brief 初始化 dpdm 端口的 source 子系统（用于源端）
 *
 * @param dpdm_id dpdm 端口 id
 * @return true  初始化成功
 * @return false 初始化失败
 */
static inline bool dpdm_api_port_src_init(uint8_t dpdm_id) {
    return dpdm_info_write(dpdm_id,DPDM_INFO_SRC_INIT,0);
}

/**
 * @brief dpdm 源端的周期性轮询函数
 *
 * 供源端逻辑定期调用以维护状态与处理事件。
 *
 * @param dpdm_id dpdm 端口 id
 */
static inline void dpdm_api_src_loop(uint8_t dpdm_id) {
    dpdm_out_loop(dpdm_id);
}

//common

/**
 * @brief 初始化 dpdm 协议栈或特定协议模块
 *
 * @param dpdm_id dpdm 端口 id
 * @param protocol 协议标识
 * @return true  初始化成功
 * @return false 初始化失败
 */
static inline bool dpdm_api_protocol_init(uint8_t dpdm_id,uint16_t protocol) {
    union dpdm_api_data config = {.protocol = protocol};
    return dpdm_info_write(dpdm_id,DPDM_INFO_PROTOCOL_INIT,(union dpdm_api_data *)&config);
}

/**
 * @brief 去初始化 dpdm 端口
 *
 * @param dpdm_id dpdm 端口 id
 * @return true  去初始化成功
 * @return false 失败
 */
static inline bool dpdm_api_port_deinit(uint8_t dpdm_id) {
    return dpdm_info_write(dpdm_id,DPDM_INFO_DEINIT,0);
}

/**
 * @brief dpdm sink 子系统的周期性轮询函数
 *
 * 用于在主循环中处理 sink 端逻辑与事件。
 *
 * @param dpdm_id dpdm 端口 id
 */
static inline void dpdm_api_snk_loop(uint8_t dpdm_id) {
    dpdm_in_loop(dpdm_id);
}

#endif

