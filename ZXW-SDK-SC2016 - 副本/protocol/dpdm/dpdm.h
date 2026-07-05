#ifndef __DPDM_H__
#define __DPDM_H__

#include "device.h"
#include "types_dpdm.h"

#define QC2_KEEP_MS             35
#define QC3_KEEP_MS             45
#define QC3_AUTHEN              0
#define QC3_PULSE_MS            5
#define QC3_CHECK_CNT           20

// dpdm notify system interface events
#define DPDM_EVENT_DP_TIMEOUT   1
#define DPDM_EVENT_HARDRESET    2
#define DPDM_EVENT_SOFTRESET    3
#define DPDM_EVENT_STATE_CHANGE 4

enum dpdm_info {
    // DPDM_VBUS,
    // DPDM_IBUS,
    // DPDM_VMON,
    // DPDM_IMON,
    // DPDM_STATE,
    // DPDM_APPLE_MODE,
    DPDM_VOOC_CLK_CNT,
    // DPDM_CV_UPDATE,
    // DPDM_MOS,
    // DPDM_PD_DIS,
    // DPDM_RESET,
    DPDM_MAX_POWER,//x
    // DPDM_SUB_PDO,
    DPDM_PHY_PATH//x
};

enum dpdm_state_reset {
    DPDM_STATE_RESET_NULL = 0,
    DPDM_STATE_RESET_VBUS_ON = 1,
    DPDM_STATE_RESET_VBUS_OFF = 2,
};

enum dpdm_cnt_id {
    DPDM_CNT_QC2_5V = 0,
    DPDM_CNT_QC2_9V,
    DPDM_CNT_QC2_12V,
    DPDM_CNT_QC2_20V,
    DPDM_CNT_QC3,
    DPDM_CNT_DP_TMO,
    DPDM_CNT_STATE,
    DPDM_CNT_MAX
};

enum qc3_adjust_state {
    QC3_ADJUST_DEFAULT = 0,
    QC3_ADJUST_ADD_200MV = 1,
    QC3_ADJUST_SUB_200MV = 2,       
};

enum dpdm_in_hvdcp_det_flow {
    DPDM_IN_AFCP_INIT = 0,
    DPDM_IN_AFCP_PING,
    DPDM_IN_AFCP_HANDSHAKE,
    DPDM_IN_QC3_TRY,
    DPDM_IN_QC2_TRY,
    DPDM_IN_TRY_DONE
};

struct dpdm_in_ctrl {
    uint8_t hvdcp_step;
#if (QC2_IN || QC3_IN)
    union {
        struct {
            uint8_t qc2_5v    : 1; // request qc2_5v
            uint8_t qc2_9v    : 1; // request qc2_9v
            uint8_t qc2_12v   : 1; // request qc2_12v
            uint8_t qc2_20v   : 1; // request qc2_20v
            uint8_t qc3       : 1; // request qc3
            uint8_t qc3_inc   : 1; // request qc3_inc
            uint8_t qc3_dec   : 1; // request qc3_dec
            uint8_t reserved2 : 1; // reserved
        };
        uint8_t qc_req;
    };
#endif
#if (QC3_IN)
    union {
        struct {
            uint8_t qc3_check_cnt  : 5; // qc3_in check inc and dec count
            uint8_t qc3_supported  : 1; // 0:not supported; 1:supported
            uint8_t qc3_int_state  : 1; // 0:first eage; 1:second eage
            uint8_t qc35_supported : 1; // 0:not supported; 1:supported
        };
        uint8_t qc3_in;
    };
    volatile uint16_t qc3_tick; // dpdm in qc3 inc/dec interval or dpdm out ipterrupt pulse time
    uint16_t qc3_target_mv;     // dpdm in qc3 target vbus
#endif
    uint16_t max_vol;
};

struct dpdm_out_ctrl {
#if (QC2_OUT)
    uint16_t qc2_max_vol;            // mv
#endif
#if (QC3_OUT)
    union {
        struct {
            uint8_t qc3_vbus_update : 2; // 1:+200; 2:-200; 3:reset to 5V
            uint8_t qc3_int_state   : 1; // 0:first eage; 1:second eage
            uint8_t reserved        : 5;
        };
        uint8_t qc3_out;
    };
#endif
#if (VOOC_OUT)
    volatile uint8_t vooc_dp_pos_cnt;
#endif
};

struct dpdm_port_s {
    bool is_enable;
    uint8_t id;
    uint8_t state;
    union {
        struct {
            uint16_t qc2_en       : 1; // enable QC2
            uint16_t qc3_en       : 1; // enable QC3
            uint16_t afc_en       : 1; // enable AFC
            uint16_t fcp_en       : 1; // enable FCP
            uint16_t scp_en       : 1; // enable SCP
            uint16_t vooc_en      : 1; // enable VOOC
            uint16_t ufcs_en      : 1; // enable UFCS
            uint16_t apple_en     : 1; // enable APLLE

            uint16_t xiaomi_en    : 1; // enable XIAOMI
            uint16_t is_typec     : 1;
            uint16_t bc12_en      : 1;
            uint16_t hvdcp_en     : 1;
            uint16_t default_mode : 2;
            uint16_t apple_select : 2;
        };
        uint16_t dpdm_enable;
    };
    union {
        struct {
            uint16_t apple_0a5  : 1; // apple_0a5  flag
            uint16_t apple_1a0  : 1; // apple_1a0  flag
            uint16_t apple_2a1  : 1; // apple_2a1  flag
            uint16_t apple_2a4  : 1; // apple_2a4  flag
            uint16_t apple_3a0  : 1; // apple_3a0  flag
            uint16_t samsung    : 1; // samsung    flag
            uint16_t lgc_low    : 1; // lgc_low    flag
            uint16_t cfg_ready  : 1; // state stable flag
            uint16_t dp_timeout : 1; // dp<0.325V timeout  flag
            uint16_t cv_update  : 2; // dpdm vbus update flag, 0x01-vbus_update 0x02-ibus_update
            uint16_t mos        : 1; // 0:mos off 1:mos on
            uint16_t pd_dis     : 1; // 0:pd on   1:pd dis
            uint16_t reset      : 3; // reserved
        };
        volatile uint16_t dpdm_flag;
    };
    uint16_t ibus_ma;                // dpdm ibus current
    uint16_t vbus_mv;                // dpdm vbus voltage
    uint16_t imon_ma;                // dpdm ibus monitor current
    uint16_t vmon_mv;                // dpdm vbus monitor voltage
    uint16_t dpdm_cnt[DPDM_CNT_MAX]; // dpdm state counter
    uint16_t dpdm_tick;              // ms

#if (DPDM_IN)
    struct dpdm_in_ctrl in;
#endif
#if (DPDM_OUT)
    struct dpdm_out_ctrl out;
#endif

#if (TFCP_OUT)
    Struct_tfcp_ctrl* tfcp_ctrl;
#endif
};

extern struct dpdm_port_s dpdm_ctrl[DPDM_NUM];

static void dpdm_state_reset(uint8_t id,enum dpdm_state_reset type) {
    dpdm_ctrl[id].reset = type;
}

/**
 * @brief 启用或配置 DPDM 协议栈/功能优先级
 *
 * 使用位掩码 pro_en 开启或关闭 dpdm 的子协议，如 apple/ufcs/vooc/scp/fcp/afc/qc 等。
 * 优先级：apple > ufcs > vooc > vfcp > scp > fcp > afc > qc3 > qc2
 *
 * @param id     dpdm 端口 id
 * @param pro_en 协议使能位掩码（见注释文档）
 *  * BIT | 7        | 6        | 5    | 4   | 3   | 2   | 1   | 0
 *     | apple    | ufcs     | vooc | scp | fcp | afc | qc3 | qc2
 *     | 15 - 14 | 13 - 12  | 11      | 10       | 9    | 8
 *     apple_sel | def_mode | bc12_en | is_typec | vfcp | xiaomi
 */
void dpdm_protocol_enable(uint8_t id, uint16_t pro_en);

/**
 * @brief 初始化 Apple 识别检测模块
 *
 * 用于检测并识别连接的 Apple 专用充电协议或设备类型。
 *
 * @param id dpdm 端口 id
 */
void dpdm_apple_det_init(uint8_t id);

/**
 * @brief 获取 Apple 检测结果
 *
 * @param id dpdm 端口 id
 * @return true  检测到 Apple 兼容设备
 * @return false 未检测到 Apple 兼容设备
 */
bool dpdm_apple_det_result(uint8_t id);


/**
 * @brief 初始化 dpdm 输出（作为源端）功能
 *
 * @param id dpdm 端口 id
 */
void dpdm_out_init(uint8_t id);

/**
 * @brief dpdm 输出侧的周期性轮询（源端逻辑）
 *
 * 在主循环中调用以驱动 dpdm 源端功能。
 *
 * @param id dpdm 端口 id
 */
void dpdm_out_loop(uint8_t id);

/**
 * @brief 对 dpdm 输出侧（源端）执行硬复位操作
 *
 * 常用于协议异常或需要强制复位外设时。
 *
 * @param id dpdm 端口 id
 */
void dpdm_out_hardreset(uint8_t id);

/**
 * @brief 重置 dpdm 状态（内部或外部调用）
 *
 * @param id   dpdm 端口 id
 * @param type 重置类型（枚举 dpdm_state_reset）
 */
void dpdm_state_reset(uint8_t id,enum dpdm_state_reset type);

/**
 * @brief 获取 dpdm 的信息字段
 *
 * 根据 info 类型返回对应信息，例如最大功率/物理路径等。
 *
 * @param id   dpdm 端口 id
 * @param info 要查询的信息类型
 * @return uint32_t 对应信息值（类型和含义由 info 指定）
 */
uint32_t dpdm_get_info(uint8_t id, enum dpdm_info info);

/**
 * @brief 设置 dpdm 的信息字段
 *
 * 用于设置某些可配置的信息，如最大功率或物理路径等。
 *
 * @param id    dpdm 端口 id
 * @param info  要设置的信息类型
 * @param value 要写入的值
 */
void dpdm_set_info(uint8_t id, enum dpdm_info info, uint16_t value);

/**
 * @brief 初始化 dpdm 输入侧（sink）子系统
 *
 * @param id dpdm 端口 id
 */
void dpdm_in_init(uint8_t id);

/**
 * @brief dpdm 输入侧的周期性轮询函数
 *
 * 用于在主循环中处理 dpdm sink 端的逻辑。
 *
 * @param id dpdm 端口 id
 */
void dpdm_in_loop(uint8_t id);

/**
 * @brief 设置 QC (Quick Charge) 输出电压与电流目标
 *
 * 用于输出控制模块在 QC 模式下设置期望电压和电流。
 *
 * @param id        dpdm 端口 id
 * @param target_mv 目标电压（mV）
 * @param curr_ma   目标电流（mA）
 */
 void qc_set_vol_curr(uint8_t id, uint16_t target_mv, uint16_t curr_ma);
 
/**
 * @brief 去初始化 dpdm 子系统并释放资源
 *
 * @param id dpdm 端口 id
 */
void dpdm_deinit(uint8_t id);

#endif
