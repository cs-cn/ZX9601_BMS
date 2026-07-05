#ifndef __PD_H__
#define __PD_H__

#include "types_pd.h"
#include "typec.h"

// PD feature switch
// #define PD_SUPPORT_GET_STATUS
#define PD_SUPPORT_BATTERY_INFO
// #define PD_SUPPORT_GET_SOURCE_CAP
// #define PD_SUPPORT_POWER_ROLE_SWAP
#define PD_SUPPORT_MANU_GET_SINK_CAP
#define PD_SUPPORT_MANU_GET_SINK_CAP_EXT

// PD protocol switch
#define PD_SUPPORT
#define PPS_SUPPORT
#define EPR_SUPPORT
#define PD_AVS_SUPPORT
#define PD_DRSWAP_SUPPORT
#define PD_PRSWAP_SUPPORT
#define EPR_SINK_EN                 (0)
// #define PD_FRSWAP_SUPPORT
#define AVS_PDP                     (140)

#define KNOWN_EPR_CAPABLE_CABLE_NO_EMARK         ((!settings_in_ram.typec.ch[id].emarker_en) && settings_in_ram.pd.ch[id].pdo_28v_en)
#define MAX_PDP_NO_EMARK                         (60)
#define MAX_PDP_NOT_EPR                          (100)
#define MAX_PDP_EPR                              (140)

// #define PPS_POWER_LIMITED_WATT                   (settings_in_ram.pd.ch[id].pps_power_limited_watt)
#define MAX_CURR_NO_EMARK                        (3000)
#define PPS_SNK_SUPPORT

#define PD_VID                          ((uint16_t)settings_in_ram.pd.comm.vid[0] | (uint16_t)settings_in_ram.pd.comm.vid[1] << 8)
#define PD_PID                          ((uint16_t)settings_in_ram.pd.comm.pid[0] | (uint16_t)settings_in_ram.pd.comm.pid[1] << 8)
#define PD_XID                          ((uint32_t)settings_in_ram.pd.comm.xid[0] | (uint32_t)settings_in_ram.pd.comm.pid[1] << 8 |\
                                                (uint32_t)settings_in_ram.pd.comm.pid[1] << 16 | (uint32_t)settings_in_ram.pd.comm.pid[1] << 24)
#define PD_BCDDevice                    ((uint16_t)settings_in_ram.pd.comm.bcd[0] | (uint16_t)settings_in_ram.pd.comm.bcd[1] << 8)

#define NUM_OF_SNK_SPR_PDO_FIXED    (4)
#define SINK_PDO1           PDO_FIXED(5000, 3000, PDO_FIXED_DUAL_ROLE | PDO_FIXED_EXTERNAL | PDO_FIXED_DATA_SWAP | PDO_FIXED_SINK_Higher_Capability)
#define SINK_PDO2           PDO_FIXED(9000, 3000, 0)
#define SINK_PDO3           PDO_FIXED(15000, 3000, 0)
#define SINK_PDO4           PDO_FIXED(20000, 5000, 0)

//reserved
#define NUM_OF_SNK_SPR_AVS          (0)
#define NUM_OF_SNK_SPR_PPS          (1)
#define SINK_PDO5                   APDO_SPR_PPS(5000, 20000, 3000, 0)

#define NUM_OF_SNK_EPR_PDO_FIXED    (1)
#define SINK_EPR_PDO1               PDO_FIXED(28000, 5000, 0)

#define ATTACH_DEFAULT_MIN_VOLT         4300
#define ATTACH_PPS_MIN_VOLT(vol)        (vol * 0.95)    //计算pps挡位最小安全电压
#define PS_RDY_TMO_V_OFFSET             500    //unit:mv

#define P_FW_Version                    0x10
#define P_HW_Version                    0x10
#define VoltageRegulation               0x00
#define HoldupTime                      0x00
#define Compliance                      0x00
#define TouchCurrent                    0x00
#define PeakCurrent1                    0x00
#define PeakCurrent2                    0x00
#define PeakCurrent3                    0x00
#define TouchTemp                       0x00
#define SourceInputs                    0x00
#define NumberOfBatteries               0x01  //Upper Nibble:Number of Hot Batteries,Lower Nibble:Number of Fixed Batteries
#define SourcePDP                       60
// PDO_MSG
#define PDO_Dual_Role_Power                        29
#define PDO_Dual_Role_Data                         25
#define PDO_Unchunked_Extended_Messages_Supported  24
#define PDO_EPR_Mode_Capable                       23
#define PDO_Reserved                               22

#define nHardResetCount                 2
#define nCapsCount                      50

#ifdef VCONN_SUPPORT
#define MAX_SUPPORTED_SOP_TYPE          6
#else
#define MAX_SUPPORTED_SOP_TYPE          3
#endif

#ifdef EPR_SUPPORT
#define MAX_SRC_CAP_NUM                 11
#define MAX_SINK_CAP_NUM                11
#else
#define MAX_SRC_CAP_NUM                 7
#define MAX_SINK_CAP_NUM                7
#endif

#define T_TIMER_DISABLE                 0xffff
#define T_TIMER_TIMEOUT                 0x0


#define SETTING_FIXED_PDO_CNT           4

enum tx_status {
    txIdle = 0,
    txSending,
    txRetry,
    txSuccess,
    txFail,
    txDiscard
};

typedef enum {
    STATE_REQ_IDLE = 0,
    STATE_REQ_REJECT,
    STATE_REQ_OK,
    STATE_REQ_ERROR,
    STATE_WAIT,
    STATE_NOT_SUPPORT
} VCONN_STATE;

typedef enum {
    PD_PE_STATE = 0,
    PD_NO_RESPONSE,
    PD_PPS_COMM,
    PD_TX_MSG,
    PD_VBUS_DEGLITCH,
    PD_VBUS_VOLTAGE_DEGLITCH,
    PD_VBUS_CURRENT_DEGLITCH,
#ifdef PPS_SUPPORT
    PD_MODE_DETECT_DEGLITCH,
#endif
#ifdef EPR_SUPPORT
    PD_CHUNK_SEND_RESPON,
    PD_CHUNK_SEND_REQ,
    PD_EPR_KEEP_ALIVE,
#endif
    PD_Sink_EPREnter,
    PD_Sink_TX, //The Source Shall wait a minimum tSinkTx after changing Rp from SinkTxOK to SinkTxNG
    PD_TIMER_UPDATE,
    PD_CNT_MAX
} PD_CNT_ID;

union pd_flag {
    uint32_t obj;
    struct {
        uint32_t reserved1                  : 1;
        uint32_t pd_interrupt               : 1;
        uint32_t protocol_msg_rx            : 1; /* protocol notify policy engine that message received */
        uint32_t is_in_pps_mode             : 1;
        uint32_t is_in_bist_test_data       : 1;
        uint32_t is_in_modal_operation      : 1; /* Shall be set to one if the UFP/Cable support Modal Operation (Alternate Modes) */
        uint32_t is_received_hardreset      : 1;
        uint32_t is_wait_hardreset_sent     : 1; /* wait hardreset sent,this will be clear when tPSHardReset Timeout or hardreset sent ok*/

        uint32_t is_support_dr_swap         : 1; /* system will set 'true' if want support DR Swap*/
        uint32_t is_support_pr_swap         : 1; /* system will set 'true' if want support PR Swap*/
        uint32_t is_support_fr_swap         : 1; /* system will set 'true' if want support FR Swap*/
        uint32_t is_support_vconn_swap_to_off   : 1;
        uint32_t is_support_vconn_swap_to_on    : 1;
        uint32_t is_pps_large_step          : 1;
        uint32_t is_pd_connected            : 1;
        uint32_t is_contract_valid          : 1; /* is PD contract valid */

        uint32_t is_pd_previous_connected   : 1;
        uint32_t got_partner_pd_version     : 1;
        uint32_t cfcv_mode                  : 1; /* '0'--CV mode,'1'--CF mode */
        uint32_t req_can_met_later          : 1;
        uint32_t need_get_battery_state     : 1;
        uint32_t drp_try_src                : 1;
        uint32_t drp_try_snk                : 1;
        uint32_t is_drp_connected           : 1;

        uint32_t cable_discover_ok          : 1;
        uint32_t is_received_softreset      : 1;
        uint32_t is_cable_recognized        : 1;
        uint32_t need_send_avs_pdo          : 1;
    };
};

union pd_ams_flag {
    uint32_t obj;
    struct {
        uint32_t is_source_cap_changed      : 1; /* as source,system notify pe that the source capabilities changed,then pe will send a new source capabilities */
        uint32_t is_new_request             : 1;
        uint32_t is_partner_support_epr     : 1;
        uint32_t is_discover_port_partner   : 1;
        uint32_t is_discover_cable          : 1;
        uint32_t need_pr_swap               : 1;
        uint32_t need_dr_swap               : 1;
        uint32_t need_vconn_swap            : 1;

        uint32_t need_get_sink_caps         : 1; /* system will set 'true' when want src port to get the sink caps */
        uint32_t need_get_src_caps          : 1; /* system will set 'true' when want to get the src caps */
        uint32_t need_get_sink_caps_ext     : 1;
        uint32_t need_battery_cap           : 1;
        uint32_t need_battery_status        : 1;
        uint32_t need_send_alert            : 1;
        uint32_t need_soft_reset            : 1;
        uint32_t reserved                   : 1;
    };
};

typedef union {
    uint16_t obj;
    struct {
        uint16_t is_system_support_epr       : 1;
        uint16_t is_in_epr_mode              : 1;
        uint16_t is_epr_mode_cable           : 1;
        uint16_t is_wait_vconn_swap          : 1;
        uint16_t is_wait_send_erp_src_cap    : 1;
        uint16_t need_entry_epr_mode         : 1;
        uint16_t need_exit_epr_mode          : 1;
        uint16_t is_epr_pdo_not_exist        : 1;

        uint16_t is_enter_epr_failed         : 1;
        uint16_t is_in_epr_mode_entry        : 1;
        uint16_t is_epr_alive                : 1;
        uint16_t reserved                    : 1;
    };
} EPR_FLAG;

struct chunk_msg {
    bool is_last_chunk;
    bool is_first_chunked_num_to_send;
    uint8_t chunk_number;
    uint8_t chunk_number_expected;
    uint8_t chunk_number_to_send;
    uint16_t complete_data_size;
    uint16_t num_bytes_received;
    uint16_t chunk_bytes_send;
};

struct msg_id {
    uint8_t send :4;
    uint8_t recv :4;
};

union pd_data_t {
    uint32_t obj[MAX_SRC_CAP_NUM];
    uint8_t bytes[MAX_SRC_CAP_NUM * 4];
};

struct rev_msg {
    uint32_t rx_header;
    uint32_t rx_buf[7];
};

#define PD_STATE(X) \
    X(PE_Disable)\
    X(PE_SRC_Startup)\
    X(PE_SRC_Discovery)\
    X(PE_SRC_Send_Capabilities)\
    X(PE_SRC_Negotiate_Capability)\
    X(PE_SRC_Transition_Supply)\
    X(PE_SRC_Ready)\
    X(PE_Disabled)\
    X(PE_SRC_Capability_Response)\
    X(PE_SRC_Hard_Reset)\
    X(PE_SRC_Hard_Reset_Received)\
    X(PE_SRC_Transition_to_default)\
    X(PE_SRC_Get_Sink_Cap)\
    X(PE_SRC_Give_Sink_Cap)\
    X(PE_SRC_Wait_New_Capabilities)\
    X(PE_SNK_Startup)\
    X(PE_SNK_Discovery)\
    X(PE_SNK_Wait_for_Capabilities)\
    X(PE_SNK_Evaluate_Capability)\
    X(PE_SNK_Select_Capability)\
    X(PE_SNK_Transition_Sink)\
    X(PE_SNK_Ready)\
    X(PE_SNK_Hard_Reset)\
    X(PE_SNK_Transition_to_default)\
    X(PE_SNK_Give_Sink_Cap)\
    X(PE_SNK_Give_Source_Cap)\
    X(PE_SNK_Give_Sink_Cap_Ext)\
    X(PE_SRC_Send_Soft_Reset)\
    X(PE_SRC_Soft_Reset)\
    X(PE_SNK_Send_Soft_Reset)\
    X(PE_SNK_Soft_Reset)\
    X(PE_SRC_Send_Not_Supported)\
    X(PE_SRC_Not_Supported_Received)\
    X(PE_SRC_Chunk_Received)\
    X(PE_SNK_Send_Not_Supported)\
    X(PE_SNK_Not_Supported_Received)\
    X(PE_SNK_Chunk_Received)\
    X(PE_SRC_Ping)\
    X(PE_Send_Alert)\
    X(PE_Alert_Received)\
    X(PE_SNK_Get_Source_Cap_Ext)\
    X(PE_SRC_Give_Source_Cap_Ext)\
    X(PE_SRC_Get_Sink_Cap_Ext)\
    X(PE_SNK_Get_PPS_Status)\
    X(PE_SRC_Give_PPS_Status)\
    X(PE_Get_Battery_Cap)\
    X(PE_Give_Battery_Cap)\
    X(PE_Get_Battery_Status)\
    X(PE_Give_Battery_Status)\
    X(PE_Get_manufacturer_Info)\
    X(PE_Give_Manufacturer_Info)\
    X(PE_Get_Country_Codes)\
    X(PE_Give_Country_Codes)\
    X(PE_Get_Country_Info)\
    X(PE_Give_Country_Info)\
    X(PE_Send_Security_Request)\
    X(PE_Send_Security_Response)\
    X(PE_Security_Response_Received)\
    X(PE_Send_Firmware_Update_Request)\
    X(PE_Send_Firmware_Update_Response)\
    X(PE_Firmware_Update_Response_Received)\
    X(PE_DRS_Evaluate_Swap)\
    X(PE_DRS_Accept_Swap)\
    X(PE_DRS_Change_Data_Role)\
    X(PE_DRS_Send_Swap)\
    X(PE_DRS_Reject_Swap)\
    X(PE_PRS_SNK_SRC_Evaluate_Swap)\
    X(PE_PRS_SNK_SRC_Send_Swap)\
    X(PE_PRS_SNK_SRC_Accept_Swap)\
    X(PE_PRS_SNK_SRC_Reject_Swap)\
    X(PE_PRS_SNK_SRC_Transition_to_off)\
    X(PE_PRS_SRC_SNK_Wait_Source_on)\
    X(PE_PRS_SNK_SRC_Source_on)\
    X(PE_PRS_SNK_SRC_Assert_Rp)\
    X(PE_PRS_SRC_SNK_Assert_Rd)\
    X(PE_FRS_Evaluate_Swap)\
    X(PE_FRS_Accept_Swap)\
    X(PE_FRS_Send_Swap)\
    X(PE_FRS_Start_AMS)\
    X(PE_FRS_Vbus_Applied)\
    X(PE_FRS_Transition_to_off)\
    X(PE_FRS_Wait_Source_on)\
    X(PE_FRS_Source_on)\
    X(PE_FRS_Assert_Rp)\
    X(PE_FRS_Assert_Rd)\
    X(PE_DR_SRC_Get_Source_Cap)\
    X(PE_DR_SRC_Give_Sink_Cap)\
    X(PE_DR_SNK_Get_Sink_Cap)\
    X(PE_DR_SNK_Give_Source_Cap)\
    X(PE_DR_SRC_Get_Source_Cap_Ext)\
    X(PE_DR_SNK_Give_Source_Cap_Ext)\
    X(PE_VCS_Send_Swap)\
    X(PE_VCS_Evaluate_Swap)\
    X(PE_VCS_Accept_Swap)\
    X(PE_VCS_Reject_VCONN_Swap)\
    X(PE_VCS_Wait_For_VCONN)\
    X(PE_VCS_Turn_Off_VCONN)\
    X(PE_VCS_Turn_On_VCONN)\
    X(PE_VCS_Send_Ps_Rdy)\
    X(PE_VCS_Force_VCONN)\
    X(PE_INIT_PORT_VDM_Identity_Request)\
    X(PE_INIT_PORT_VDM_Identity_ACKed)\
    X(PE_INIT_PORT_VDM_Identity_NAKed)\
    X(PE_INIT_VDM_SVIDs_Request)\
    X(PE_INIT_VDM_SVIDs_ACKed)\
    X(PE_INIT_VDM_SVIDs_NAKed)\
    X(PE_INIT_VDM_Modes_Request)\
    X(PE_INIT_VDM_Modes_ACKed)\
    X(PE_INIT_VDM_Modes_NAKed)\
    X(PE_INIT_VDM_Attention_Request)\
    X(PE_RESP_VDM_Get_Identity)\
    X(PE_RESP_VDM_Send_Identity)\
    X(PE_RESP_VDM_Get_Identity_NAK)\
    X(PE_RESP_VDM_Get_SVIDs)\
    X(PE_RESP_VDM_Send_SVIDs)\
    X(PE_RESP_VDM_Get_SVIDs_NAK)\
    X(PE_RESP_VDM_Get_Modes)\
    X(PE_RESP_VDM_Send_Modes)\
    X(PE_RESP_VDM_Get_Modes_NAK)\
    X(PE_RCV_VDM_Attention_Request)\
    X(PE_DFP_VDM_Mode_Entry_Request)\
    X(PE_DFP_VDM_Mode_Entry_ACKed)\
    X(PE_DFP_VDM_Mode_Entry_NAKed)\
    X(PE_DFP_VDM_Mode_Exit_Request)\
    X(PE_DFP_VDM_Mode_Exit_ACKed)\
    X(PE_UFP_VDM_Evaluate_Mode_Entry)\
    X(PE_UFP_VDM_Mode_Entry_ACK)\
    X(PE_UFP_VDM_Mode_Entry_NAK)\
    X(PE_UFP_VDM_Mode_Exit)\
    X(PE_UFP_VDM_Mode_Exit_ACK)\
    X(PE_UFP_VDM_Mode_Exit_NAK)\
    X(PE_SRC_VDM_Identity_Request)\
    X(PE_SRC_VDM_Identity_ACKed)\
    X(PE_SRC_VDM_Identity_NAKed)\
    X(PE_SRC_Xiaomi_Cable_Detect)\
    X(PE_SRC_Xiaomi_Verify_AMS)\
    X(PE_BIST_Carrier_Mode)\
    X(PE_ErrorRecovery)\
    X(PE_SRC_EPR_Keep_Alive)\
    X(PE_SRC_Give_Source_Cap)\
    X(PE_SRC_Give_Source_Info)\
    X(PE_SRC_EPR_Mode_Entry_ACK)\
    X(PE_SRC_EPR_Mode_Entry_Failed)\
    X(PE_SRC_EPR_Mode_Discover_Cable)\
    X(PE_SRC_EPR_Mode_Evaluate_Cable_EPR)\
    X(PE_SRC_EPR_Mode_Entry_Succeeded)\
    X(PE_SRC_Send_EPR_Mode_Exit)\
    X(PE_SNK_Send_EPR_Mode_Entry)\
    X(PE_SNK_EPR_Mode_Entry_Wait_For_Response)\
    X(PE_SNK_Send_EPR_Mode_Exit)\
    X(PE_SNK_EPR_Mode_Exit_Received)\
    X(PE_SNK_EPR_Keep_Alive)\
    X(PE_SNK_EPR_Give_Sink_Cap)\
    X(PE_Send_Reject)\
    X(PE_Send_Revision)\
    X(PE_Give_Status)\
    X(PE_Get_Status)\
    X(PE_Hard_Reset_Received)

// 使用宏定义状态枚举
enum pd_state {
    PD_STATE(GENERATE_ENUM)
    PD_STATE_COUNT // 计算状态数量
};


struct pd_port_s {
    bool enable;
    uint8_t cc_role;
    uint8_t cc_id;
    enum pd_state state;
    enum pd_state prev_state;
    uint8_t state_subindex;
    volatile enum tx_status tx_status;
    volatile uint8_t tx_busy;
    volatile union pd_flag pd_flag;
    volatile union pd_ams_flag pd_ams_flag;

    uint8_t rx_msg_cnt;
    uint8_t curr_msg_cnt;
    enum sop_type tx_sop_type;
    enum sop_type rx_sop_type;
    uint16_t cable_vid;					//线缆vid
    enum cable_current cable_current;	//枚举,非实际线缆电流值
    enum cable_voltage cable_voltage;	//枚举,非实际线缆支持的电压值
    uint8_t cable_xiaomi_current;		//线缆实际电流能力
    enum power_role power_role;			/* power role is source or sink*/
    enum data_role data_role;			/* data role is DFP or UFP*/
    enum pe_powerstate power_state;

    uint8_t pd_rev;             /* the max supported pd version for both partners */
    uint8_t hard_reset_cnt;
    uint8_t src_caps_cnt;       /* numbers of source capability messages sent */
    uint8_t last_req_position;
    uint8_t req_position;
    struct msg_id  msg_id[MAX_SUPPORTED_SOP_TYPE];
    uint16_t transition_delay;

#ifdef PD_SUPPORT_BATTERY_INFO
    uint8_t req_battery_cap_ref;
    uint8_t req_battery_status_ref;
    uint8_t battery_type;
    uint16_t battery_design_cap;
    uint16_t battery_last_full_charge_cap;
    uint32_t battery_status; // = 0xFFFF0200;
#endif

    uint32_t msgHeaderRx;

    uint16_t vSrcValid;
    uint16_t reqVoltage; /* as SRC:requested vbus voltage by sink, as SNK:last requested voltage from source */
    uint16_t reqCurrent; /* as SRC:requested vbus current by sink, as SNK:last requested current from source */

#if defined(UFP_SUPPORT) || defined(DRP_SUPPORT)
    uint16_t vSnkValid;
#endif

#ifdef EPR_SUPPORT
    volatile EPR_FLAG epr_flag;
    uint8_t epr_src_caps_num;     //include src pdo and epr src pdo
    enum epr_entry_fail epr_entry_fail_cause;
    struct chunk_msg chunk;
#endif

    uint8_t max_pdp;//系统最大功率
    uint8_t present_pdp;//根据线缆计算的pdp
    uint8_t reported_pdp;//根据src cap计算的pdp

    union pd_data_t tx_objs;
    union pd_data_t rx_objs;
    uint16_t ext_msg_hdr;
    struct rev_msg tmp_rev_msg[4];
    uint32_t receivedRequest;
    uint32_t src_caps[MAX_SRC_CAP_NUM];
    uint32_t sink_caps[MAX_SINK_CAP_NUM];
    uint8_t src_caps_num;
    uint16_t timer_cnt[PD_CNT_MAX];
    uint8_t received_msg;
};

extern struct pd_port_s pd_ctrl[PD_NUM];

static inline uint8_t pd_path_check(uint8_t id) {
#if defined(SC2006)
    // TYPEC0   <----> PD0
    // TYPEC1/2 <----> PD1
    return (id != 0);
#elif defined(SC2016)
    // TYPEC0 <----> PD0
    // TYPEC1 <----> PD1
    return (id != 0);
#else
    #error "Chip Select Error !!!"
#endif
}

static bool pd_id_check(uint8_t typec_id,uint8_t id) {
    if(pd_ctrl[id].cc_id != typec_id || pd_ctrl[id].enable == false)
        return false;
    else 
        return true;
}

/**
 * @brief 更新 PD 子系统的定时器（以毫秒为单位）
 *
 * 用于在主循环或定时器中驱动 PD 协议的定时更新。
 *
 * @param id   PD 实例或端口的内部 id
 * @param ms   经过的毫秒数，用于累加或检查超时
 * @return true  定时器更新成功或需触发后续处理
 * @return false 定时器参数错误或无法更新
 */
bool pd_timer_update(uint8_t id, uint16_t ms);

/**
 * @brief 启用 PD 协议并配置端口角色
 *
 * 初始化并启用指定 Type-C 端口的 PD 协议处理，同时设置数据/电源角色。
 *
 * @param typec_id Type-C 端口 id
 * @param role     端口角色（enum cc_role）
 */
void pd_enable(uint8_t typec_id, enum cc_role role);

/**
 * @brief 禁用指定端口的 PD 协议
 *
 * 关闭或暂停指定端口的 PD 协议处理，释放相关资源或停止状态机。
 *
 * @param typec_id Type-C 端口 id
 */
void pd_disable(uint8_t typec_id);

/**
 * @brief 初始化 PD 子系统（端口）
 *
 * 对指定的 Type-C 端口进行 PD 子系统的初始化，准备进入可工作状态。
 *
 * @param typec_id Type-C 端口 id
 */
void pd_init(uint8_t typec_id);

/**
 * @brief 去初始化 PD 子系统（端口）
 *
 * 停用并清理指定端口的 PD 子系统状态，通常在停用端口时调用。
 *
 * @param typec_id Type-C 端口 id
 */
void pd_deinit(uint8_t typec_id);


/**
 * @brief PD 协议的主循环入口（持续调用）
 *
 * 在系统主循环中定期调用此函数以让 PD 状态机和合约流程继续运行。
 *
 * @param typec_id Type-C 端口 id
 */
void pd_contract_loop(uint8_t typec_id);


/**
 * @brief 清除 PD 接收缓冲区中的写保护或接收标志
 *
 * 用于在某些异常或重置场景下清理 PD 接收端状态。
 *
 * @param id PD 实例或端口 id
 */
void pd_clear_rx_wp(uint8_t id);


/**
 * @brief 检查系统层是否允许当前的 sink 请求（如由系统策略判断）
 *
 * @param id   PD 实例或端口 id
 * @param pos  PDO 索引或请求位置
 * @param vol  请求电压（mV）
 * @param cur  请求电流（mA）
 * @return true  系统允许该 sink 请求
 * @return false 系统拒绝该请求
 */
bool pd_check_sys_snk_request(uint8_t id, uint8_t pos, uint16_t vol, uint16_t cur);

/**
 * @brief 设置 PD 状态机的当前状态
 *
 * @param id    PD 实例或端口 id
 * @param state 要设置的 pd_state
 */
void pd_set_state(uint8_t id, enum pd_state state);


uint16_t get_snk_curr(uint8_t id);


#endif
