#ifndef __UFCS_PROTOCOL_H_
#define __UFCS_PROTOCOL_H_

#include "ufcs_phy.h"

#define UFCS_VERIFY_REQUEST_MSG_LEN 17
#define UFCS_VERIFY_RESPONSE_MSG_LEN 48
#define UFCS_SINK_RAMDON_BYTE_CNT 8
#define UFCS_SINK_RAMDON_WORD_CNT 2
#define UFCS_SRC_RAMDON_WORD_CNT 2
#define UFCS_ENCRYPT_WORD_CNT 4 //4 * 8 = 32byte

#define UFCS_EVT_LIST_MAX       5

#define UFCS_SETTING_PDO_NUM_MAX    3

enum src_cap_step_cur {
    STEP_CUR_10MA,
    STEP_CUR_20MA,
    STEP_CUR_30MA,
    STEP_CUR_40MA,
    STEP_CUR_50MA
};

enum src_cap_step_vol {
    STEP_VOL_10MV,
    STEP_VOL_20MV,
};

enum src_vol_index {
    PDO_IDX_5V,
    PDO_IDX_10V,
    PDO_IDX_20V,
    PDO_IDX_21V,
    PDO_IDX_30V,
    PDO_IDX_MAX,
};

// Output_Capabilities
struct src_cap_s {
    uint64_t min_cur  : 8;
    uint64_t max_cur  : 16;
    uint64_t min_vol  : 16;
    uint64_t max_vol  : 16;
    uint64_t vol_step : 1;
    uint64_t cur_step : 3;
    uint64_t id       : 4;
};

// request
struct request_s {
    uint64_t cur     : 16; // 请输出的电流 10mA
    uint64_t vol     : 16; // 请求输出的电压 10mV
    uint64_t reserve : 28;
    uint64_t type    : 4; // 输出模式编号
};

// source Information
struct src_info_s {
    uint64_t cur      : 16; // 当前电压,单位10mA
    uint64_t vol      : 16; // 当前电流,单位10mV
    uint64_t usb_temp : 8;  // USB 接口的温度,默认0
    uint64_t dev_temp : 8;  // src设备温度,默认0
    uint64_t reserve  : 16;
};

// sink Information
struct sink_info_s {
    uint64_t cur       : 16; // sink端当前电流
    uint64_t vol       : 16; // sink端当前电压
    uint64_t usb_temp  : 8;  // USB接口的温度,默认0
    uint64_t cell_temp : 8;  // 电池温度,默认0
    uint64_t reserve   : 16;
};

// Cable_Information
#if 1
struct cable_info_s {
    uint16_t max_cur; // 线缆最大承载电流 uint:A
    uint16_t max_vol; // 线缆最大承载电压 uint:V
    uint16_t ohm;     // 线缆阻抗 unit:om
    uint16_t cid;     // 0x0000
    uint16_t vid;     // 0x0000
};
#else
struct cable_info_s {
    union {
        struct {
            uint16_t max_cur;  //*1A 线缆最大承载电流
            uint16_t max_vol;  //*1v 线缆最大承载电压
            uint16_t ohm;      // om 线缆阻抗
            uint16_t cid;      // 0x0000
            uint16_t vid;      // 0x0000
        };
        uint8_t cable_info_byte[10];
    };
};
#endif

// Device_Information
struct device_info_s {
    uint64_t software_ver : 16; // 软件版本
    uint64_t hardware_ver : 16; // 硬件版本
    uint64_t vid_cust     : 16; // 0x0000
    uint64_t vid          : 16; // 0x0000
};

// Error_Information
struct error_info_s {
    uint32_t reserve1 : 5;
    uint32_t ccovp : 1;
    uint32_t dm_ovp : 1;
    uint32_t dp_ovp : 1;
};

// Config_Watchdog
struct config_watchdog_s {
    uint16_t timer; // 看门狗超时时间
};

// Refuse 原因
enum refuse_reason {
    REASON_NULL,
    REASON_CMD_NOT_RECOGNIZE, // 不在ctrl/data/vender_id 枚举里面的命令,dog 长度错误
    REASON_ID_NOT_SUPPORT,
    REASON_DEVICE_BUSY, // 设备忙，暂时无法响应
    REASON_OVER_LIMIT,  // 充电设备请求的输出电压或者电流或者功率超时范围
    REASON_OTHER,
    REASON_MAX,
};

// Refuse
struct refuse_s {
    uint32_t reason   : 8; // 拒绝的原因,参考 REFUSE_REASON_E
    uint32_t cmd      : 8; // 命令编号
    uint32_t msg_type : 3; // 消息类型
    uint32_t reserve2 : 5;
    uint32_t msg_id   : 4; // 消息编号
    uint32_t reserve1 : 4;
};

// verify request
struct verify_request_s {
    uint8_t id;         // 密钥编号
    uint8_t random[16]; // sink发送的16字节随机数
};

// verify response
struct verify_response_s {
    uint32_t sink_random[2];
    uint32_t src_random[2];
    uint32_t resp_encrypt[8]; // 32byte加密数据+重复的src_ramdom
    uint32_t resp_src_random[4];
    uint8_t key_id;
} __attribute__((aligned(4)));

// power change
struct power_change_s {
    uint16_t max_cur;        //最大电流
    uint8_t reserve1:3;
    uint8_t powe_mode:1;
    uint8_t cap_type:4;         //输出模式编号
}__attribute__((packed)) ;

// test req
struct test_mode_s {
    uint16_t cmd           : 8;
    uint16_t msg_type      : 3; // control/data/factory
    uint16_t addr          : 3;
    uint16_t vol_precision : 1; // 使能|关闭电压测试精度
    uint16_t test_mode     : 1; // 使能|关闭测试模式
};

enum ufcs_event {
    UFCS_EVENT_NULL,

    // ctrl msg
    UFCS_EVENT_CTRL_START,//reserve
    UFCS_EVENT_SEND_PING,
    UFCS_EVENT_SEND_ACCEPT,
    UFCS_EVENT_SET_SOFT_RESET,
    UFCS_EVENT_SET_CABLE_SOFT_RESET,
    UFCS_EVENT_SEND_POWER_READY,
    UFCS_EVENT_GET_SRC_CAP,
    UFCS_EVENT_GET_SRC_INFO,
    UFCS_EVENT_GET_SNK_INFO,
    UFCS_EVENT_GET_CABLE_INFO,
    UFCS_EVENT_GET_DEV_INFO,
    UFCS_EVENT_GET_ERROR_INFO,
    UFCS_EVENT_DETECT_CABLE_INFO,//sink端无法识别到线缆时发起让适配器线缆检测流程
    UFCS_EVENT_START_CABLE_DETECT,//sink端主动开始线缆检测
    UFCS_EVENT_END_CABLE_DETECT,//线缆检测结束
    UFCS_EVENT_EXIT_UFCS_MODE,
    UFCS_EVENT_GET_SNK_INFO_EXT,//only src

    // data msg
    UFCS_EVENT_DATA_START,//reserve
    UFCS_EVENT_SEND_SRC_CAP,
    UFCS_EVENT_SEND_REQUEST,
    UFCS_EVENT_SEND_CONFIG_DOG,
    UFCS_EVENT_SEND_SRC_INFO,
    UFCS_EVENT_SEND_SNK_INFO,
    UFCS_EVENT_SEND_CABLE_INFO,
    UFCS_EVENT_SEND_DEV_INFO,
    UFCS_EVENT_SEND_ERROR_INFO,
    UFCS_EVENT_SEND_REFUSE, // 回复对方refuse+reason
    UFCS_EVENT_SEND_VERIFY_REQ,
    UFCS_EVENT_SEND_VERIFY_RESP,
    UFCS_EVENT_SEND_POWER_CHANGE,
    UFCS_EVENT_SEND_SNK_INFO_EXT,//请求扩展消息 only src
    UFCS_EVENT_SEND_TEST_REQ,

    // vdm msg
    UFCS_EVENT_VDM_START,//reserve
    UFCS_EVENT_REPLY_VDM_INFO,

    // common wait packet
    UFCS_EVENT_WAIT_PING,
    UFCS_EVENT_WAIT_ACCEPT,
    UFCS_EVENT_WAIT_PS_READY,
    UFCS_EVENT_WAIT_END_CABLE_DETECT,
    UFCS_EVENT_WAIT_SRC_CAP,
    UFCS_EVENT_WAIT_SRC_INFO,
    UFCS_EVENT_WAIT_SNK_INFO,
    UFCS_EVENT_WAIT_DEV_INFO,
    UFCS_EVENT_WAIT_CABLE_INFO,
    UFCS_EVENT_WAIT_SNK_INFO_EXT,//等待扩展信息

    // policy
    UFCS_EVENT_SEND_SOFT_RESET, // 通知sink端软件复位后适配器也进行软件复位
    UFCS_EVENT_SEND_SRC_SNK_HARD_RESET,   // 发送硬件复位命令
    UFCS_EVENT_SEND_CABLE_HARD_RESET, // 发送硬件复位命令

    UFCS_EVENT_DEV_SOFT_RESET,  // 适配器软件复位
    UFCS_EVENT_DEV_HARD_RESET,  // 适配器硬件复位
    UFCS_EVENT_SNK_EXIT_UFCS,   // sink主动退出协议

    UFCS_EVENT_TRANSITION_POWER, // 调压

    UFCS_EVENT_VENDER_FLOW,      // 私有协议
    UFCS_EVENT_VERIFY_RESP_FLOW, // 加密
    
    UFCS_EVENT_WAIT_CABLE_DETECT, // 等待对端线缆识别
    UFCS_EVENT_SRC_CABLE_DETECT, // 设备自己进行线缆识别
    UFCS_EVENT_SNK_CABLE_DETECT, // 设备自己进行线缆识别

    UFCS_EVENT_SNK_COMMON_FLOW,
    UFCS_EVENT_SNK_TEST_REQUEST,
    UFCS_EVENT_MAX,
};

enum ufcs_loop_state {
    UFCS_LOOP_TX_HIGH,
    UFCS_LOOP_SNK_INIT,
    UFCS_LOOP_RUNING,
};

enum power_change_evt_state {
    POWER_CHANGE_IDLE,
    POWER_CHANGE_CMD_SEND,
    POWER_CHANGE_CMD_SYNC,
    POWER_CHANGE_CMD_DELAY,
};

enum ufcs_test_mode_type {
    UFCS_TEST_MODE_NULL,
    UFCS_TEST_MODE_CUR_EXPAND,
    UFCS_TEST_MODE_EXEC_CMD,
};

struct msg_wait_context {
    enum ufcs_msg_type set_msg_type;
    uint8_t set_msg_idx;

    bool get_msg_notify;             // 是否收到数据帧
    enum ufcs_msg_type get_msg_type; // 收到数据帧的数据类型
    uint8_t get_msg_idx;             // 收到数据帧的cmd idx
    // uint8_t get_refuse_reason;
};

struct wait_msg_signal {
    enum ufcs_msg_type msg_type;
    uint8_t msg_idx;
    uint8_t next_state;
};

struct request_req {
    struct wait_msg_signal wait_signal[2];
    uint8_t wait_msg_cnt;
    uint32_t wait_timeout;
};

struct ufcs_flag {
    // config
    uint16_t watch_dog_enable        : 1;
    uint16_t send_src_cap            : 1;
    uint16_t test_mode_enable        : 1;
    // if
    uint16_t recv_power_change       : 1;
    uint16_t src_dev_info            : 1; // 是否收到了sink的设备信息
    uint16_t recv_power_ready        : 1; // 是否收到ps_ready
    uint16_t cable_info_ready        : 1; // 是否获取了cable的设备信息
    uint16_t sink_dev_info_ready     : 1;
    uint16_t board_check_error       : 1; // 是否检测到电路板异常
    uint16_t recv_exit_cable_timeout : 1;
    uint16_t recv_exit_ufcs          : 1;
};

struct ufcs_evt_context {
    uint8_t evt_state;             // 用于事件切换时保存状态机的当前状态
    enum ufcs_event curr_evt_type; // 当前事件的类型
} __attribute__((packed));

// ufcs port global variable
struct ufcs_protocol_s {
    // basic
    bool enable;
    bool is_src;
    uint8_t dpdm_id;
    bool req_ready;
    enum ufcs_loop_state loop;
    uint32_t tick;
    // common
    volatile enum ufcs_trigger_type last_type;
    // msg
    volatile bool msg_analysis; //是否调用过ufcs_src_recv()

    // flag
    volatile struct ufcs_flag flag;
    // evt
    volatile uint8_t evt_state;                // 当前正在进行的任务状态,临时变量,会被事件切换更新
    volatile uint8_t evt_priority;             // 当前正在进行的任务优先级
    volatile enum ufcs_event evt_type_transit; // 正在运行的事件类型
    volatile enum ret_status evt_error_code;
    volatile uint8_t evt_mask;
    volatile struct ufcs_evt_context evt_list[UFCS_EVT_LIST_MAX];

    // common reply
    reply_msg_callback packaging_func;
    // common msg reply
    uint16_t ctrl_msg_type;
    // common timeout 
    uint16_t wait_packet_timeout;
    volatile uint16_t wait_packet_tick;
    // power adjust 
    uint16_t power_transit_tick;
    // ams retry
    uint8_t retry_count_max;

    // event
    volatile struct msg_wait_context wait_context;

    // source
    uint16_t src_pdo_num;
    // struct src_cap_s src_cap;
    struct src_info_s src_info;
    struct config_watchdog_s dog;
    // sink
    struct request_s request;
    struct sink_info_s sink_info;
    // cable
    struct cable_info_s cable_info;
    // common
    struct device_info_s dev_info; // src的dev info
    // struct error_info_s error_info;

    // verify sink端随机数+src随机数+密钥存放在一起便于sh256计算
    struct verify_response_s verify_resp;

    // 拒绝原因,src和snk都会用到
    struct refuse_s refuse;

    // power_change
    bool power_change_enable;
    enum power_change_evt_state change_state;
    uint32_t power_change_tick;
    struct power_change_s power_change[PDO_IDX_MAX];//做src有3组，做sink需要考虑最多5组

    // test mode
    struct test_mode_s test_mode;
    enum ufcs_test_mode_type test_mode_type;

    uint32_t sys_adjust_mv_ma;
};

extern struct ufcs_protocol_s ufcs_port[UFCS_PHY_PORT_MAX];
extern struct src_cap_s ufcs_src_pdo[UFCS_PHY_PORT_MAX][PDO_IDX_MAX];

/**
 * @brief 初始化 UFCS 协议实例
 *
 * @param dpdm_id UFCS 端口 id
 * @param src_en  是否作为源端启用（true 表示源端）
 */
void ufcs_init(uint8_t dpdm_id,bool src_en);

/**
 * @brief 去初始化 UFCS 协议实例
 *
 * @param dpdm_id UFCS 端口 id
 */
void ufcs_deinit(uint8_t dpdm_id);

/**
 * @brief UFCS 的主循环函数（需周期调用）
 *
 * @param dpdm_id UFCS 端口 id
 */
void ufcs_main_loop(uint8_t dpdm_id);

/**
 * @brief 检测和执行 UFCS 握手流程
 *
 * @param dpdm_id UFCS 端口 id
 * @return enum handshake_result 握手检测结果
 */
enum handshake_result ufcs_handshake_detect(uint8_t dpdm_id);

/**
 * @brief 发送 ACK/NACK 控制消息
 *
 * @param id   UFCS 端口 id
 * @param ctrl 控制消息类型（enum ufcs_ctrl_msg）
 */
void ufcs_send_ack_nck_msg(uint8_t id,enum ufcs_ctrl_msg ctrl);

/**
 * @brief 处理接收到的 UFCS 消息（入口）
 *
 * @param id   UFCS 端口 id
 * @param type 触发类型（enum ufcs_trigger_type）
 */
void ufcs_rx_msg_process(uint8_t id,enum ufcs_trigger_type type);

/**
 * @brief 生成并返回控制类型的回复消息对象
 *
 * @param id   UFCS 端口 id
 * @param ctrl 控制消息数据或结构体指针
 * @return union ufcs_comm_msg* 返回分配/填充好的消息对象指针
 */
union ufcs_comm_msg* reply_ctrl_msg(uint8_t id,void* ctrl);

/**
 * @brief 构建并返回 source cap 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数或数据指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_source_cap(uint8_t id,void* args);

/**
 * @brief 构建并返回 request 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 请求参数结构体指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_request(uint8_t id,void* args);

/**
 * @brief 构建并返回 request watchdog（监控）类型的回复
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_request_wathc_dog(uint8_t id,void* args);

/**
 * @brief 构建并返回 source info 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_source_info(uint8_t id,void* args);

/**
 * @brief 构建并返回 sink info 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_sink_info(uint8_t id,void* args);

/**
 * @brief 构建并返回 cable info 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_cable_info(uint8_t id,void* args);

/**
 * @brief 构建并返回 device info 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_device_info(uint8_t id,void* args);

/**
 * @brief 构建并返回 error info 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_error_info(uint8_t id,void* args);

/**
 * @brief 构建并返回拒绝（refuse）消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_refuse(uint8_t id,void* args);

/**
 * @brief 构建并返回 verify request 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_verify_request(uint8_t id,void* args);

/**
 * @brief 构建并返回 verify response 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_verify_response(uint8_t id,void* args);

/**
 * @brief 构建并返回 power change 回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_power_change(uint8_t id,void* args);

/**
 * @brief 构建并返回 test mode 请求的回复消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_test_mode_request(uint8_t id,void* args);

/**
 * @brief 构建并发送厂商（vender）消息
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回消息对象指针
 */
union ufcs_comm_msg* reply_vender_msg(uint8_t id,void* args);

/**
 * @brief 发送厂商自定义消息（非阻塞/直接发送）
 *
 * @param id   UFCS 端口 id
 * @param args 参数指针
 * @return union ufcs_comm_msg* 返回发送使用的消息对象
 */
union ufcs_comm_msg *send_vender_msg(uint8_t id, void *args);

/**
 * @brief 退出 UFCS 模式（由 sink 或 src 触发）
 *
 * @param id UFCS 端口 id
 */
void ufcs_exit_mode(uint8_t id);

/**
 * @brief sink 端选择指定 PDO
 *
 * @param id  UFCS 端口 id
 * @param vol 请求电压（mV）
 * @param cur 请求电流（mA）
 * @return true  选择成功
 * @return false 选择失败或不支持
 */
bool ufcs_sink_select_pdo(uint8_t id,uint16_t vol,uint16_t cur);

/**
 * @brief 设置 UFCS 的目标输出电压（用于源端调压）
 *
 * @param id        UFCS 端口 id
 * @param target_mv 目标电压（mV）
 */
void ufcs_set_target_voltage(uint8_t id, uint16_t target_mv);

#endif
