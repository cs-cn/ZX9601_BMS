#ifndef __AFCP_H__
#define __AFCP_H__

#include "types.h"

#include "scp_reg_map.h"

#define OUTPUT_MODE_SCP          0x02
#define OUTPUT_MODE_NORMAL       0x04

/**************************** AFCP Definition ****************************/
#define AFCP_PING_CNT       15
#define AFCP_TRY_CNT        12    // SCP-6, FCP-3, AFC-3
#define AFCP_DEF_VOL        5000  // 5V
#define AFCP_DEF_CUR        3000  // 3A
#define AFCP_MAX_CUR        6600  // 3A
#define AFCP_PING_INTERVAL  2000  // 2ms
#define AFCP_FRAME_INTERVAL 50000 // 10ms


#define SCP_SW_EN           BIT(4)
#define FCP_SW_EN           BIT(3)
#define AFC_SW_EN           BIT(2)


#define AFC_REG_MAP_NUM 4
#define AFCP_SEG_MAX_CNT 5

// #define afcp_port mem_ctrl.afcp_port

enum afcp_out_stage {
    OUT_STAGE_NONE = 0,
    OUT_STAGE_SCP = 1,
    OUT_STAGE_FCP = 2,
    OUT_STAGE_AFC = 3,
};

enum afcp_retry_ping {
    IN_TRY_PING_PENDING,
    IN_TRY_PING_SUCCESS,
    IN_TRY_PING_FAIL,
};

enum afcp_in_stage {
    IN_STAGE_PENDING = 0,
    IN_STAGE_SCP_TRY = 1,
    IN_STAGE_FCP_TRY = 2,
    IN_STAGE_AFC_TRY = 3,
    IN_STAGE_SCP = 4,
    IN_STAGE_FCP = 5,
    IN_STAGE_AFC = 6,
    IN_STAGE_ERROR = 7,
};

// scp in state
enum scp_in_state {
    SCP_IN_DEFAULT               = 0x00,
    SCP_IN_RD_INFO               = 0x01,
    SCP_IN_ENTER                 = 0x02,
    SCP_IN_SET_BUNDRY            = 0x03,
    SCP_IN_REQ_PDO               = 0x04,
    SCP_IN_MON_ADPT              = 0x05,
    SCP_IN_QUIT                  = 0x06,
    SCP_IN_HRD_RST               = 0x07,
    SCP_IN_RD_PDO                = 0x08
};

// fcp in state
enum fcp_in_state {
    FCP_IN_DEFAULT               = 0x00,
    FCP_IN_CAPABILITIES          = 0x20,
    FCP_IN_DISCRETE_CAPABILITIES = 0x21,
    FCP_IN_MAX_PWR               = 0x22,
    FCP_IN_ADAPTER_STATUS        = 0x28,
    FCP_IN_VOUT_STATUS           = 0x29,
    FCP_IN_OUTPUT_CONTROL        = 0x2B,
    FCP_IN_VOUT_CONFIG           = 0x2C,
    FCP_IN_DISCRETE_VOUT_BASE    = 0x30,
    FCP_IN_OUTPUT_STABLE         = 0xFF
};

// afc in state
enum afc_in_state {
    AFC_IN_DEFAULT = 0x00,
    AFC_IN_CONFIG = 0x01,
    AFC_IN_OUTPUT_STABLE = 0xFF
};

struct scp_adap_info {
    uint16_t max_power;   // W
    uint16_t cnt_power;   // W
    uint16_t max_vout_mv; // mV
    uint16_t min_vout_mv; // mV
    uint16_t max_iout_ma; // mA
    uint16_t min_iout_ma; // mA
    uint16_t vstep_mv;    // mV
    uint16_t istep_ma;    // mA
    uint16_t max_verr_mv; // mV
    uint16_t max_ierr_ma; // mA
    uint16_t max_stime;   // mS
    uint16_t max_rsptime; // mS
    uint16_t seg[AFCP_SEG_MAX_CNT][2];   // 记录最大5个曲线的数据
    uint8_t seg_num;
    uint8_t seg_a5;
};

union afcp_flag {
    struct {
        uint16_t afc_en      : 1;
        uint16_t fcp_en      : 1;
        uint16_t scp_en      : 1;
        uint16_t trans       : 1;
        uint16_t rx_pkt      : 1;
        uint16_t rx_full     : 1;
        uint16_t rx_ping     : 1;
        uint16_t rx_crc      : 1;
        uint16_t rx_par      : 1;
        uint16_t tx_full     : 1;
        uint16_t ping_recved : 1;
        uint16_t tx_remain   : 5;
    };
    uint16_t data16;
};

struct afcp_protocol_s {
    bool enable;
    uint8_t dpdm_id;
    bool is_src;
    uint8_t stage;
    bool req_ready;
    volatile union afcp_flag flag;
    uint8_t rx_num;
    uint8_t tx_num;
    uint8_t rx_data[12]; // R/W + addr + (len) + DATA(x 8) + CRC
    uint8_t tx_data[17];  // ACK + (DATA x 8)
    uint16_t vbus_mv;
    uint16_t ibus_ma;
    // uint16_t* vmon_mv;
    // uint16_t* imon_ma;

#if (FSCP_OUT)
    uint8_t crc_err_cnt;
    uint8_t ack_ctrl;
    uint8_t dp_protect;
    uint8_t scp_output_mode;
    uint8_t fcp_hv_enable;
    uint16_t protect_tick;
#endif

#if (SCP_OUT)
    struct scp_vboundary_s *vboundary;
    uint16_t scp_comm_tick;
    uint16_t scp_comm_timer_th; // ms
    uint8_t scp_comm_timer_en;
    uint8_t scp_authen_flag;
    /**
     * 为了减少SRAM的使用量，将SCP默认表scp_reg_default置于text段，
     * 对于其中需要写操作的部分(0xA0 ~ 0xCF)，单独定义scp_op_reg_map来存储实时值
     */
    uint8_t scp_op_reg_map[SCP_OP_REG_MAP_NUM]; // 0xA0 ~ 0xCF
    const uint8_t* scp_reg_default;
#endif

#if (FCP_OUT)
    uint8_t fcp_reg_map[FCP_REG_MAP_NUM];
    const uint8_t* fcp_reg_default;
#endif

#if (AFCP_IN)
    uint8_t in_state;
    uint8_t ping_cnt;
    uint8_t try_cnt;
    int8_t timer_id;
    uint16_t max_pdo;
#endif

#if (AFC_IN || AFC_OUT)
    uint8_t afc_config_cnt;
    uint8_t afc_last_config;
    uint8_t afc_reg_map[AFC_REG_MAP_NUM];
#endif

#if (FCP_IN)
    uint8_t fcp_val;
#endif

#if (SCP_IN)
    struct scp_adap_info scp_adapter;
    uint8_t scp_op_type; // 0:write; 1:read
    uint8_t scp_op_addr;
    uint8_t scp_op_data;
    uint8_t scp_inside_tmp;
    uint8_t scp_pending_status;
    uint8_t scp_pending_op;
    uint8_t scp_pending_data[2];
    uint8_t scp_reg_map[SCP_REG_DEF_NUM];
    uint16_t scp_vset_mv;
    uint16_t scp_iset_ma;
#endif
};

extern struct afcp_protocol_s afcp_ctrl[AFCP_NUM];

/**
 * @brief 根据 vbus 电压计算对应的最大 ibus（mA）值
 *
 * @param id       SCP 实例 id
 * @param vbus_mv  当前 vbus 电压（mV）
 * @return uint16_t 最大允许的 ibus（mA）
 */
uint16_t scp_get_max_ibus_ma(uint8_t id,uint16_t vbus_mv);

static inline uint8_t afcp_path_check(uint8_t dpdm_id) {
#if defined(SC2006)
    // DPDM0   <----> AFCP0
    // DPDM1/2 <----> AFCP1
    return (dpdm_id != 0);
#elif defined(SC2016)
    // DPDM0/3 <----> AFCP0
    // DPDM1/2 <----> AFCP1
    return (dpdm_id != 0) && (dpdm_id != 3);
#else
    #error "Chip Select Error !!!"
#endif
}

static inline bool afcp_id_check(uint8_t dpdm_id,uint8_t id) {
    if(afcp_ctrl[id].dpdm_id != dpdm_id || afcp_ctrl[id].enable == false)
        return false;
    else
        return true;
}

typedef enum {
    AFCP_BUS,
    AFCP_VMON,
    AFCP_IMON,
    AFCP_SCP_TYPE,
    AFCP_DP_PROTECT,
    AFCP_MAX_PDO,
    // AFCP_SET_VOLT_CURR,
} AFCP_INFO;

/**
 * @brief 初始化 AFCP 输出端（源端）逻辑
 *
 * @param id       AFCP 控制实例 id
 * @param afcp_on  是否启用 AFCP 输出
 */
void afcp_out_init(uint8_t id, uint8_t afcp_on);

/**
 * @brief 检测 AFCP 输出阶段（判断当前输出协议类型，如 SCP/FCP/AFC）
 *
 * @param dpdm_id 对应的 dpdm 端口 id
 * @return enum afcp_out_stage 当前输出阶段
 */
enum afcp_out_stage afcp_out_detect(uint8_t dpdm_id);

/**
 * @brief AFCP 输出主处理函数
 *
 * 在主循环中调用以处理 AFCP 输出相关事件与状态机逻辑。
 *
 * @param dpdm_id 对应的 dpdm 端口 id
 */
void afcp_out_main(uint8_t dpdm_id);

/**
 * @brief 初始化 AFCP 输入端（sink）逻辑
 *
 * @param dpdm_id  对应的 dpdm 端口 id
 * @param afcp_on  是否启用 AFCP 输入
 */
void afcp_in_init(uint8_t dpdm_id, uint8_t afcp_on);

/**
 * @brief 尝试对远端进行 ping 操作并返回结果
 *
 * @param dpdm_id 对应的 dpdm 端口 id
 * @return enum afcp_retry_ping ping 结果（成功/失败/进行中）
 */
enum afcp_retry_ping afcp_try_ping(uint8_t dpdm_id);

/**
 * @brief 执行 AFCP 握手流程状态机（输入侧）
 *
 * @param dpdm_id 对应的 dpdm 端口 id
 * @return enum afcp_in_stage 当前握手阶段
 */
enum afcp_in_stage afcp_handshake(uint8_t dpdm_id);

/**
 * @brief 设置目标输出电压与电流（用于 sink 请求或源端调节）
 *
 * @param id           AFCP 控制实例 id
 * @param target_mv    目标电压（mV）
 * @param target_curr  目标电流（mA）
 * @return true 成功设置
 * @return false 设置失败或参数不合法
 */
bool afcp_set_target_voltage(uint8_t id, uint16_t target_mv, uint16_t target_curr);

/**
 * @brief AFCP 输入主处理函数（周期调用）
 *
 * @param dpdm_id 对应的 dpdm 端口 id
 */
void afcp_in_main(uint8_t dpdm_id);

/**
 * @brief 去初始化 AFCP 实例并清理状态
 *
 * @param dpdm_id 对应的 dpdm 端口 id
 */
void afcp_deinit(uint8_t dpdm_id);


/**
 * @brief 重置 SCP 操作寄存器映射（保留 a2_keep 指示）
 *
 * @param id      AFCP 实例 id
 * @param a2_keep 是否保留某些寄存器值（A2 保持标志）
 */
void scp_op_reg_map_reset(uint8_t id, bool a2_keep);

/**
 * @brief 重置 FCP 寄存器映射到默认值
 *
 * @param id AFCP 实例 id
 */
void fcp_reg_map_reset(uint8_t id);

#endif
