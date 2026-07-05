#ifndef __AFCP_API_H__
#define __AFCP_API_H__

#include "types.h"
#include "afcp.h"

enum afcp_info_write {
    AFCP_INFO_AFC_DEFAULT_REG,
    AFCP_INFO_FCP_DEFAULT_REG,
    AFCP_INFO_SCP_DEFAULT_REG,
    AFCP_INFO_SRC_POWER_CHANGE,
    AFCP_INFO_SNK_SET_REQUEST,
    AFCP_INFO_MAX,
};

enum afcp_info_read {
    AFCP_INFO_GET_HANDSHAKE,
    AFCP_INFO_GET_READY,
    AFCP_INFO_GET_SCP_ADAPTER,
    AFCP_INFO_GET_DP_PROTECT,
    AFCP_INFO_GET_PDO_MAX,
};

enum afcp_power_change_rate {
    AFCP_POUT_DEFAULT,
    AFCP_POUT_1_8,
    AFCP_POUT_2_8,
    AFCP_POUT_3_8,
    AFCP_POUT_4_8,
    AFCP_POUT_5_8,
    AFCP_POUT_6_8,
    AFCP_POUT_7_8,
};

struct afcp_set_imon_s {
    uint16_t value;
};

struct afcp_dev_request_s {
    uint16_t cur;//低位
    uint16_t vol;
};

union afcp_api_data {
    struct scp_adap_info *src_cap;
    struct afcp_dev_request_s set_request;
    uint16_t data;
    enum afcp_power_change_rate rate;
};

/**
 * @brief 写入AFCP协议信息
 * 
 * @param dpdm_id DPDM ID
 * @param cmd 命令类型
 * @param data 数据指针
 * @return bool 操作是否成功
 */
bool afcp_info_write(uint8_t dpdm_id,uint8_t cmd, union afcp_api_data *data);

/**
 * @brief 读取AFCP协议信息
 * 
 * @param dpdm_id DPDM ID
 * @param cmd 命令类型
 * @param data 数据指针
 * @return bool 操作是否成功
 */
bool afcp_info_read(uint8_t dpdm_id,uint8_t cmd, union afcp_api_data *data);

//source
/**
 * @brief 设置AFC默认寄存器
 * 
 * @param dpdm_id DPDM ID
 */
static inline void afcp_api_src_afc_default_reg(uint8_t dpdm_id) {
    afcp_info_write(dpdm_id,AFCP_INFO_AFC_DEFAULT_REG,0);
}

/**
 * @brief 设置FCP默认寄存器
 * 
 * @param dpdm_id DPDM ID
 */
static inline void afcp_api_src_fcp_default_reg(uint8_t dpdm_id) {
    afcp_info_write(dpdm_id,AFCP_INFO_FCP_DEFAULT_REG,0);
}

/**
 * @brief 设置SCP默认寄存器
 * 
 * @param dpdm_id DPDM ID
 */
static inline void afcp_api_src_scp_default_reg(uint8_t dpdm_id) {
    afcp_info_write(dpdm_id,AFCP_INFO_SCP_DEFAULT_REG,0);
}

/**
 * @brief 获取DP保护状态
 * 
 * @param dpdm_id DPDM ID
 * @param dp_protect DP保护状态指针
 * @return bool 操作是否成功
 */
static inline bool afcp_api_src_get_dp_protect(uint8_t dpdm_id,uint16_t *dp_protect) {
    return afcp_info_read(dpdm_id,AFCP_INFO_GET_DP_PROTECT,(union afcp_api_data *)dp_protect);
}

/**
 * @brief 源端电源功率变化
 * 
 * @param dpdm_id DPDM ID
 * @param rate 功率变化率
 * @return bool 操作是否成功
 */
static inline bool afcp_api_src_pwr_change(uint8_t dpdm_id,enum afcp_power_change_rate rate) {
    return afcp_info_write(dpdm_id,AFCP_INFO_SRC_POWER_CHANGE,(union afcp_api_data *)&rate);
}

//sink
/**
 * @brief 获取接收端就绪状态
 * 
 * @param dpdm_id DPDM ID
 * @return bool 接收端是否就绪
 */
static inline bool afcp_api_snk_get_ready(uint8_t dpdm_id) {
    return afcp_info_read(dpdm_id,AFCP_INFO_GET_READY,0);
}
 
/**
 * @brief 接收端发送设置请求
 * 
 * @param dpdm_id DPDM ID
 * @param vol 电压值
 * @param curr 电流值
 * @return bool 操作是否成功
 */
static inline bool afcp_api_snk_set_request(uint8_t dpdm_id,uint16_t vol,uint16_t curr) {
    struct afcp_dev_request_s request = {0};
    request.vol = vol;
    request.cur = curr;
    return afcp_info_write(dpdm_id,AFCP_INFO_SNK_SET_REQUEST,(union afcp_api_data *)&request);
}

/**
 * @brief 获取源端能力信息
 * 
 * @param dpdm_id DPDM ID
 * @param src_cap 源端能力信息结构体指针
 * @return bool 操作是否成功
 */
static inline bool afcp_api_snk_get_src_cap(uint8_t dpdm_id,struct scp_adap_info *src_cap) {
    return afcp_info_read(dpdm_id,AFCP_INFO_GET_SCP_ADAPTER,(union afcp_api_data *)src_cap);
}

//common
/**
 * @brief 获取握手状态
 * 
 * @param dpdm_id DPDM ID
 * @return bool 握手是否完成
 */
static inline bool afcp_api_get_handshake(uint8_t dpdm_id) {
    return afcp_info_read(dpdm_id,AFCP_INFO_GET_HANDSHAKE,0);
}

#endif
