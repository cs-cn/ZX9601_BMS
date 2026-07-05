#ifndef __TYPEC_H__
#define __TYPEC_H__

#include "types_cc.h"

#define VCONN_SUPPORT
// #define DFP_SUPPORT
// #define UFP_SUPPORT
#define DRP_SUPPORT

#ifdef DRP_SUPPORT
#define TRY_SRC_SUPPORT
// #define TRY_SNK_SUPPORT
#endif

//system control pd interface events
#define SYS_EVENT_CONFIG_TYPEC_ROLE     1
#define SYS_EVENT_CONFIG_RP_SRC         2
#define SYS_EVENT_CONFIG_TOGGLE         3

#define tcpm_cc_is_sink(cc) \
	((cc) == CC_RP_USB || (cc) == CC_RP_1P5 || \
	 (cc) == CC_RP_3P0)

#define tcpm_port_is_sink(cc1, cc2) \
	((tcpm_cc_is_sink(cc1) && !tcpm_cc_is_sink(cc2)) || \
	 (tcpm_cc_is_sink(cc2) && !tcpm_cc_is_sink(cc1)))

#define tcpm_port_is_sink_dbg(cc1, cc2) \
    (tcpm_cc_is_sink(cc1) && tcpm_cc_is_sink(cc2))

#define tcpm_port_is_custom_snk(cc1, cc2) \
    (tcpm_port_is_sink_dbg(cc1, cc2) && (cc1 == cc2))

#define tcpm_cc_is_source(cc) ((cc) == CC_RD)
#define tcpm_cc_is_audio(cc) ((cc) == CC_RA)
#define tcpm_cc_is_open(cc) ((cc) == CC_OPEN)

#define tcpm_port_is_open(cc1, cc2) \
    (tcpm_cc_is_open(cc1) && tcpm_cc_is_open(cc2))

#define tcpm_port_is_source(cc1, cc2) \
	((tcpm_cc_is_source(cc1) && \
	 !tcpm_cc_is_source(cc2)) || \
	 (tcpm_cc_is_source(cc2) && \
	  !tcpm_cc_is_source(cc1)))

#define tcpm_port_is_debug(cc1, cc2) \
	(tcpm_cc_is_source(cc1) && tcpm_cc_is_source(cc2))

#define tcpm_port_is_audio(cc1, cc2) \
	(tcpm_cc_is_audio(cc1) && tcpm_cc_is_audio(cc2))

#define tcpm_port_is_audio_detached(cc1, cc2) \
	((tcpm_cc_is_audio(cc1) && tcpm_cc_is_open(cc2)) || \
	 (tcpm_cc_is_audio(cc2) && tcpm_cc_is_open(cc1)))


#define typec_cc_state(cc1,cc2) (cc1 << 4 | cc2)

enum typec_timer {
    TYPEC_STATE_CHANGE = 0,
    TYPEC_VCONN_DISCHARGE,
    TYPEC_DETACH_CC,
    TYPEC_DETACH_VBUS,
    TYPEC_Vsafe0V,
    TYPEC_TRYSNK,
    TYPEC_CNT_MAX
};

enum {
    TYPEC_FLAG_ENABLE        = BIT(0),
    TYPEC_FLAG_SUPPORT_VCONN = BIT(1),
    TYPEC_FLAG_NEED_VCONN    = BIT(2),
    TYPEC_FLAG_PRESENT_VCONN = BIT(3),
    TYPEC_FLAG_TRY_SRC       = BIT(4),
    TYPEC_FLAG_PR_SWAP       = BIT(5),
    TYPEC_FLAG_IGNORE_VBUS_CHANGE = BIT(6),
};

union typec_flag {
    struct {
        uint8_t is_typec_enable             : 1;
        uint8_t is_support_vconn_swap_to_on : 1;
        uint8_t is_need_vconn               : 1;
        uint8_t is_vconn_on                 : 1;

        uint8_t is_drp_try_src              : 1;
        uint8_t is_in_pr_swap               : 1;
        uint8_t is_ignore_vbus_change       : 1;
        uint8_t is_vconn_src                : 1;
    };
    uint8_t obj;
};

// 定义状态列表
#define TYPEC_STATE(X) \
    X(Disabled) \
    X(UnattachedDRP) \
    X(UnattachedSRC) \
    X(UnattachedSNK) \
    X(TryWaitSRC) \
    X(TryWaitSNK) \
    X(TrySRC) \
    X(TrySNK) \
    X(AttachWaitSRC) \
    X(AttachWaitSNK) \
    X(AttachedSRC) \
    X(AttachedSNK) \
    X(UnattachedWaitSRC) \
    X(TypecDisable) \
    X(ErrorRecovery) \
    X(AudioAccessory) \
    X(DebugAccessorySNK) \
    X(AttachedCustomerSNK) \
    X(UnorientedDebugAccessorySRC) \
    X(OrientedDebugAccessorySRC) \
    X(AttachedCustomSNK) \
    X(NoRpSNK)

// 使用宏定义状态枚举
enum typec_state {
    TYPEC_STATE(GENERATE_ENUM)
    TYPEC_STATE_COUNT // 计算状态数量
};

#define INIT_TYPEC_STATE_HANDLERS(state) state##State,

struct typec_port_s {
    enum typec_state state;
    uint8_t state_subindex;
    volatile uint8_t cc_change;
    enum cc_rp cc_rp;
    enum cc_role cc_role;
#ifdef DRP_SUPPORT
    // enum cc_state cc_st;
    enum cc_tg_prd drp_period;
    enum cc_tg_duty drp_duty;
#endif
    enum bmc_pin bmc_pin;
    union typec_flag flag;
    enum cc_state cc1_st;
    enum cc_state cc2_st;
    uint16_t timer_cnt[TYPEC_CNT_MAX];
    bool attached;
    bool sink_removed;
};

extern struct typec_port_s typec_ctrl[CC_NUM];
extern volatile bool typec_cc_int;

/**
 * @brief 打开指定端口的 VCONN 电源
 *
 * 在支持 VCONN 的场景下为指定端口打开 VCONN 供电。
 *
 * @param id Type-C 端口 id
 */
void typec_vconn_on(uint8_t id);

/**
 * @brief 关闭指定端口的 VCONN 电源
 *
 * 关闭指定端口的 VCONN，停止向对端供电。
 *
 * @param id Type-C 端口 id
 */
void typec_vconn_off(uint8_t id);

/**
 * @brief 查询端口 VCONN 状态
 *
 * @param id Type-C 端口 id
 * @return true  VCONN 已开启
 * @return false VCONN 未开启
 */
bool typec_is_vconn_on(uint8_t id);

/**
 * @brief 判断端口是否检测到 RA（音频接入）
 *
 * @param id Type-C 端口 id
 * @return true  已检测到 RA
 * @return false 未检测到 RA
 */
bool typec_is_ra_attached(uint8_t id);

/**
 * @brief 判断端口是否支持 VCONN
 *
 * @param id Type-C 端口 id
 * @return true  支持 VCONN
 * @return false 不支持 VCONN
 */
bool typec_is_support_vconn(uint8_t id);

/**
 * @brief 在端口上断言 Rp（源端电阻/标识）
 *
 * 用于将端口配置为源端并断言相应的 Rp 状态。
 *
 * @param id Type-C 端口 id
 */
void typec_assert_rp(uint8_t id);

/**
 * @brief 在端口上断言 Rd（下游/接收侧电阻）
 *
 * 将端口配置为接收端并断言 Rd 标识。
 *
 * @param id Type-C 端口 id
 */
void typec_assert_rd(uint8_t id);

/**
 * @brief 获取指定端口的当前 Type-C 状态
 *
 * @param id Type-C 端口 id
 * @return enum typec_state 当前状态值
 */
enum typec_state typec_get_state(uint8_t id);

/**
 * @brief 设置指定端口的 Type-C 状态
 *
 * @param id    Type-C 端口 id
 * @param state 目标状态（enum typec_state）
 */
void typec_set_state(uint8_t id, enum typec_state state);

/**
 * @brief 设置或清除端口的 flag 位
 *
 * @param id   Type-C 端口 id
 * @param flag 要设置/清除的标志位
 * @param en   true: 设置标志; false: 清除标志
 */
void typec_set_flag(uint8_t id, uint8_t flag, bool en);

/**
 * @brief 获取端口标志位状态
 *
 * @param id   Type-C 端口 id
 * @param flag 要查询的标志位
 * @return true  标志为已设置
 * @return false 标志未设置
 */
bool typec_get_flag(uint8_t id, uint8_t flag);

/**
 * @brief Type-C 协议的合约/状态机主循环
 *
 * 该函数应在定期轮询中调用以维护端口的连接/协商流程。
 *
 * @param id Type-C 端口 id
 */
void typec_contract_loop(uint8_t id);

/**
 * @brief 检查端口是否处于忙态（正在处理任务/协商）
 *
 * @param id Type-C 端口 id
 * @return true  端口忙碌
 * @return false 端口空闲
 */
bool typec_check_busy(uint8_t id);

/**
 * @brief 检测端口 CC 状态是否发生变化
 *
 * @param id Type-C 端口 id
 * @return true  CC 状态有变化
 * @return false CC 状态未变化
 */
bool typec_is_cc_changed(uint8_t id);

/**
 * @brief 初始化指定 Type-C 端口（状态初始化）
 *
 * @param id Type-C 端口 id
 */
void typec_init(uint8_t id);

/**
 * @brief 暂停指定端口的状态机（进入低功耗/挂起）
 *
 * @param id Type-C 端口 id
 */
void typec_state_suspend(uint8_t id);

/**
 * @brief 暂停所有 Type-C 端口的状态机
 */
void typec_state_suspend_all(void);

/**
 * @brief 恢复指定端口的状态机（从挂起返回）
 *
 * @param id Type-C 端口 id
 */
void typec_state_resume(uint8_t id);

/**
 * @brief 恢复所有 Type-C 端口的状态机
 */
void typec_state_resume_all(void);

/**
 * @brief 去初始化指定端口的 Type-C 子系统
 *
 * @param id Type-C 端口 id
 */
void typec_deinit(uint8_t id);

/**
 * @brief 启用 Type-C 端口（设置运行标志）
 *
 * @param id Type-C 端口 id
 */
void typec_enable(uint8_t id);



#endif
