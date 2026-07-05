#ifndef __UFCS_API_H__
#define __UFCS_API_H__

#include "types.h"
#include "ufcs_protocol.h"
#include "ufcs_event.h"

#define VENDER_CODE                         0x311C
#define SOFT_VERSION                        0x1223
#define HARD_VERSION                        0x4212

enum ufcs_info_write {
    UFCS_INFO_SRC_SET_DEFAULT_PDO,
    UFCS_INFO_SRC_SET_PRIVATE_PDO, // ufcs verify process and dev ID is 0x22D9
    UFCS_INFO_SNK_SET_REQUEST,
    UFCS_INFO_SNK_SET_CONFIG_DOG,
    UFCS_INFO_SRC_SET_PDO_CHANGE,
    UFCS_INFO_SRC_SET_EXIT_UFCS,
    UFCS_INFO_SRC_SET_TEST_REQ,
    UFCS_INFO_MAX,
};

enum ufcs_info_read {
    UFCS_INFO_GET_READY,
    UFCS_INFO_GET_PORT_DATA,
    UFCS_INFO_GET_SRC_CAP,
    UFCS_INFO_GET_PDO_CHANGE,
    UFCS_INFO_GET_ENABLE,
    UFCS_INFO_GET_HANDSHAKE,
    UFCS_INFO_GET_VBUS_IBUS,
    UFCS_INFO_GET_PS_READY,
};

enum ufcs_api_trigger {
    UFCS_POLICY_NULL,
    UFCS_POLICY_POWER_CHNAGE,//power change
    UFCS_POLICY_CONFIG_DOG,//watch dog
};

enum ufcs_vdm_match { 
    UFCS_VDM_MATCH_ERROR,
    UFCS_VDM_MATCH_RESP_ACK,
    UFCS_VDM_MATCH_RESP_DATA,
};

struct ufcs_dev_request_s {
    uint16_t cur;
    uint16_t vol;
};

struct ufcs_vender_msg_s {
    uint8_t msg_type;
};

union ufcs_api_data {
    //buffer
    struct src_cap_s *src_cap_ptr;
    struct power_change_s *power_change_ptr;
    struct ufcs_protocol_s *port_data_ptr;
    //struct
    struct ufcs_dev_request_s set_request;
    uint32_t get_request;//struct ufcs_dev_request_s
    struct request_s request;
    struct config_watchdog_s watchdog;
    struct device_info_s dev_info;
    struct src_info_s src_info;
    struct sink_info_s snk_info;
    struct cable_info_s cable_info;
    //common
    uint32_t reserve;
};

bool ufcs_info_write(uint8_t dpdm_id,uint8_t cmd, union ufcs_api_data *data);
bool ufcs_info_read(uint8_t dpdm_id,uint8_t cmd, union ufcs_api_data *data);

//sink 

/**
 * @brief 检查 UFCS sink 侧是否就绪
 *
 * @param dpdm_id UFCS 对应的 dp/dm 端口 id
 * @return true   sink 已就绪
 * @return false  sink 未就绪
 */
static inline bool ufcs_api_snk_get_ready(uint8_t dpdm_id) {
    return ufcs_info_read(dpdm_id,UFCS_INFO_GET_READY,0);
}

/**
 * @brief sink 端发送电压/电流请求（请求适配器输出）
 *
 * @param dpdm_id UFCS 对应的 dp/dm 端口 id
 * @param vol     请求电压（mV）
 * @param curr    请求电流（mA）
 * @return true   请求发送成功
 * @return false  请求失败
 */
static inline bool ufcs_api_snk_request(uint8_t dpdm_id,uint16_t vol,uint16_t curr) {
    struct ufcs_dev_request_s request = {0};
    request.vol = vol;
    request.cur = curr;
    return ufcs_info_write(dpdm_id,UFCS_INFO_SNK_SET_REQUEST,(union ufcs_api_data *)&request);
}

/**
 * @brief sink 获取源端的 src_cap 能力信息
 *
 * @param dpdm_id UFCS 对应的 dp/dm 端口 id
 * @param src_cap 输出参数，保存源端能力信息
 * @return true   获取成功
 * @return false  失败或参数错误
 */
static inline bool ufcs_api_snk_get_src_cap(uint8_t dpdm_id,struct src_cap_s *src_cap) {
    return ufcs_info_read(dpdm_id,UFCS_INFO_GET_SRC_CAP,(union ufcs_api_data *)src_cap);
}

/**
 * @brief sink 主动退出UFCS协议
 *
 * @param dpdm_id UFCS 对应的 dp/dm 端口 id
 * @return true   获取成功
 * @return false  失败或参数错误
 */
static inline bool ufcs_api_snk_exit_ufcs(uint8_t dpdm_id) { 
    return ufcs_info_write(dpdm_id,UFCS_INFO_SRC_SET_EXIT_UFCS,0);
}

//source

/**
 * @brief src 主动降低功率

 * @param dpdm_id      UFCS 对应的 dp/dm 端口 id
 * @param power_change 指向 power_change_s 结构，包含目标电压/电流等信息
 * @return true        处理成功
 * @return false       处理失败
 */
static inline bool ufcs_api_src_power_change(uint8_t dpdm_id,struct power_change_s *power_change) {
    return ufcs_info_write(dpdm_id,UFCS_INFO_SRC_SET_PDO_CHANGE,(union ufcs_api_data *)&power_change);
}

//common

/**
 * @brief 查询 UFCS 功能是否已启用
 *
 * @param dpdm_id UFCS 对应的 dp/dm 端口 id
 * @return true   已启用
 * @return false  未启用
 */
static inline bool ufcs_api_get_enable(uint8_t dpdm_id) {
    return ufcs_info_read(dpdm_id,UFCS_INFO_GET_ENABLE,0);
}

/**
 * @brief 查询 UFCS 握手/认证是否完成
 *
 * @param dpdm_id UFCS 对应的 dp/dm 端口 id
 * @return true   握手完成
 * @return false  尚未完成
 */
static inline bool ufcs_api_get_handshake(uint8_t dpdm_id) {
    return ufcs_info_read(dpdm_id,UFCS_INFO_GET_HANDSHAKE,0);
}

/**
 * @brief 获取 UFCS 端口的详细协议数据结构
 *
 * @param dpdm_id  UFCS 对应的 dp/dm 端口 id
 * @param port_data 输出参数，用于保存端口的协议状态信息
 * @return true    获取成功
 * @return false   获取失败或参数错误
 */
static inline bool ufcs_api_get_port_data(uint8_t dpdm_id,struct ufcs_protocol_s *port_data) {
    return ufcs_info_read(dpdm_id,UFCS_INFO_GET_PORT_DATA,(union ufcs_api_data *)port_data);
}

//other

/**
 * @brief 等待 UFCS 端口完成电源调整操作（非阻塞实现）
 *
 * @param id UFCS 端口 id
 * @return true  已完成或无需等待
 * @return false 尚未完成，需要继续等待
 */
bool ufcs_api_wait_power_adjust(uint8_t id);

/**
 * @brief 处理 厂商VDM（私有协议）流程
 *
 * @param id    UFCS 端口 id
 * @param reset 指示是否需要重置厂商VDM流程
 * @return enum ret_status 返回处理结果状态
 */
enum ret_status ufcs_api_factory_vdm_process(uint8_t id,bool reset);

/**
 * @brief 在厂商VDM流程中检测是否适配厂商类型的 VDM 功能
 *
 * @param id      UFCS 端口 id
 * @param vender  厂商 ID
 * @param payload VDM 负载数据
 * @param len     负载长度
 * @return enum ufcs_vdm_match 匹配结果类型
 */
enum ufcs_vdm_match ufcs_api_vender_type_match_factory(uint8_t id,uint16_t vender, uint8_t* payload, uint8_t len);

/**
 * @brief 处理并发送厂商VDM响应信息
 *
 * @param id UFCS 端口 id
 * @return true  发送或处理成功
 * @return false 失败
 */
bool ufcs_api_vender_resp_factory(uint8_t id);

/**
 * @brief 处理接收到的验证请求载荷
 *
 * @param id      UFCS 端口 id
 * @param payload 输入负载数据（来自 sink）
 */
void ufcs_api_verify_request(uint8_t id,uint8_t* payload);

/**
 * @brief 处理接收到的验证响应载荷
 *
 * @param id      UFCS 端口 id
 * @param payload 输入负载数据（来自源）
 */
void ufcs_api_verify_response(uint8_t id,uint8_t* payload);

#endif

