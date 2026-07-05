#ifndef __SC2016_DPDM_H__
#define __SC2016_DPDM_H__

#include "types_dpdm.h"

#define DPDM_NUM        (4)

#define VH_0P325(x)     (((x) >> 0))
#define VL_0P325(x)     (!((x) >> 0))
#define VH_0P425(x)     (((x) >> 1))
#define VL_0P425(x)     (!((x) >> 1))
#define VH_1p0(x)       (((x) >> 2))
#define VL_1P0(x)       (!((x) >> 2))
#define VH_1P35(x)      (((x) >> 3))
#define VL_1P35(x)      (!((x) >> 3))
#define VH_2P2(x)       (((x) >> 4))
#define VL_2P2(x)       (!((x) >> 4))
#define VH_3P0(x)       (((x) >> 5))
#define VL_3P0(x)       (!((x) >> 5))

typedef enum {
    DPDM_SEL_DPDM = BIT(0),
    DPDM_SEL_AFCP = BIT(1),
    DPDM_SEL_REV0 = BIT(2),
    DPDM_SEL_REV1 = BIT(3),
    DPDM_SEL_REV2 = BIT(4),
    DPDM_SEL_UART = BIT(5),
    DPDM_SEL_REV3 = BIT(6),
    DPDM_SEL_IIC_M = BIT(7)
} DPDM_SEL;

typedef enum {
    DPDM_CH_DPDM = 8,
    DPDM_CH_AFCP = 9,
    DPDM_CH_UART = 13,
    DPDM_CH_IIC_M = 15,
} DPDM_CH_SEL;

typedef enum {
    DPDM_DP = 0,
    DPDM_DM,
} DPDM_PIN;

typedef enum {
    DPDM_SRC_DIS = 0,
    DPDM_SRC_250uA,
    DPDM_SRC_30K,
    DPDM_SRC_10uA
} DPDM_BUF_SRC;

typedef enum {
    DPDM_BUF_DIS = 0,
    DPDM_BUF_0P6,
    DPDM_BUF_2P7,
    DPDM_BUF_3P3
} DPDM_BUF_LEVEL;

typedef enum {
    DPDM_PIN_MODE_INPUT = 0,
    DPDM_PIN_MODE_OUTPUT,
} DPDM_PIN_MODE;

typedef enum {
    DPDM_BB = 0,    // ADPDM_B与DDPDM_B 连接
    DPDM_CB,        // ADPDM_C与DDPDM_B 连接
} DPDM_PATH;

// COMMON

/**
 * @brief 获取DPDM其他选择配置
 *
 * @param id DPDM模块ID
 * @return uint8_t 其他选择配置值
 */
uint8_t __hal_dpdm_get_oth_sel(uint8_t id);

/**
 * @brief 声明DPDM其他选择配置
 *
 * @param id DPDM模块ID
 * @param oth_sel 其他选择配置
 */
void __hal_dpdm_claim_oth_sel(uint8_t id, DPDM_SEL oth_sel);

/**
 * @brief 仅声明DPDM其他选择配置
 *
 * @param id DPDM模块ID
 * @param oth_sel 其他选择配置
 */
void __hal_dpdm_claim_oth_sel_only(uint8_t id, DPDM_SEL oth_sel);

/**
 * @brief 释放DPDM其他选择配置
 *
 * @param id DPDM模块ID
 */
void __hal_dpdm_release_oth_sel(uint8_t id);

/**
 * @brief 使能或禁用DPDM过压保护
 *
 * @param id DPDM模块ID
 * @param en 使能标志:
 *           true: 使能过压保护
 *           false: 禁用过压保护
 */
void __hal_dpdm_ovp_enable(uint8_t id, bool en);

/**
 * @brief 设置DP LDO使能状态
 *
 * @param id DPDM模块ID
 * @param en 使能标志:
 *           true: 使能DP LDO
 *           false: 禁用DP LDO
 */
void __hal_dpdm_set_dp_ldo_en(uint8_t id, bool en);

/**
 * @brief 设置DM LDO输出使能状态
 *
 * @param id DPDM模块ID
 * @param en 使能标志:
 *           true: 使能DM LDO输出
 *           false: 禁用DM LDO输出
 */
void __hal_dpdm_set_dm_ldo_oen(uint8_t id, bool en);

/**
 * @brief 设置DP输出使能状态
 *
 * @param id DPDM模块ID
 * @param en 使能标志:
 *           true: 使能DP输出
 *           false: 禁用DP输出
 */
void __hal_dpdm_set_dp_oen(uint8_t id, bool en);

/**
 * @brief 设置DM输出使能状态
 *
 * @param id DPDM模块ID
 * @param en 使能标志:
 *           true: 使能DM输出
 *           false: 禁用DM输出
 */
void __hal_dpdm_set_dm_oen(uint8_t id, bool en);

/**
 * @brief 设置DP数据输出状态
 *
 * @param id DPDM模块ID
 * @param en 数据输出状态:
 *           true: 输出高电平
 *           false: 输出低电平
 */
void __hal_dpdm_set_dp_data(uint8_t id, bool en);

/**
 * @brief 设置DM数据输出状态
 *
 * @param id DPDM模块ID
 * @param en 数据输出状态:
 *           true: 输出高电平
 *           false: 输出低电平
 */
void __hal_dpdm_set_dm_data(uint8_t id, bool en);

/**
 * @brief 获取DP数据输入状态
 *
 * @param id DPDM模块ID
 * @retval bool DP数据输入状态:
 *              true: 输入高电平
 *              false: 输入低电平
 */
bool __hal_dpdm_get_dp_data(uint8_t id);

/**
 * @brief 获取DM数据输入状态
 *
 * @param id DPDM模块ID
 * @retval bool DM数据输入状态:
 *              true: 输入高电平
 *              false: 输入低电平
 */
bool __hal_dpdm_get_dm_data(uint8_t id);

/**
 * @brief 获取DPDM唤醒中断标志
 *
 * @param id DPDM模块ID
 * @retval bool 唤醒中断标志状态:
 *              true: 有唤醒中断
 *              false: 无唤醒中断
 */
bool __hal_dpdm_get_wic_flag(uint8_t id);

/**
 * @brief 清除DPDM唤醒中断标志
 *
 * @param id DPDM模块ID
 */
void __hal_dpdm_clear_wic_flag(uint8_t id);

/**
 * @brief 获取DPDM路径映射ID
 *
 * @param id DPDM模块ID
 * @return uint8_t 路径映射ID
 */
uint8_t __hal_dpdm_get_path_map_id(uint8_t id);

/**
 * @brief 设置DPDM短路状态
 *
 * @param id DPDM模块ID
 * @param pm_short 短路使能标志:
 *                 true: 使能短路
 *                 false: 禁用短路
 */
void __hal_dpdm_set_short(uint8_t id, bool pm_short);

/**
 * @brief 获取DP电压阈值
 *
 * @param id DPDM模块ID
 * @return uint8_t DP电压阈值
 */
uint8_t __hal_dpdm_get_dp_vth(uint8_t id);

/**
 * @brief 获取DM电压阈值
 *
 * @param id DPDM模块ID
 * @return uint8_t DM电压阈值
 */
uint8_t __hal_dpdm_get_dm_vth(uint8_t id);

/**
 * @brief 获取DPDM中断标志
 *
 * @param id DPDM模块ID
 * @param die_id DIE ID
 * @return uint32_t 中断标志值
 */
uint32_t __hal_dpdm_get_intr_flag(uint8_t id, uint8_t die_id);

/**
 * @brief 检查是否为DP超时中断
 *
 * @param id DPDM模块ID
 * @param flag 中断标志
 * @retval bool 检查结果:
 *              true: 是DP超时中断
 *              false: 不是DP超时中断
 */
bool __hal_dpdm_is_dp_timeout(uint8_t id, uint32_t flag);

/**
 * @brief 检查是否为QC3增加中断
 *
 * @param id DPDM模块ID
 * @param flag 中断标志
 * @retval bool 检查结果:
 *              true: 是QC3增加中断
 *              false: 不是QC3增加中断
 */
bool __hal_dpdm_is_qc3_inc(uint8_t id, uint32_t flag);

/**
 * @brief 检查是否为QC3减少中断
 *
 * @param id DPDM模块ID
 * @param flag 中断标志
 * @retval bool 检查结果:
 *              true: 是QC3减少中断
 *              false: 不是QC3减少中断
 */
bool __hal_dpdm_is_qc3_dec(uint8_t id, uint32_t flag);

/**
 * @brief 检查是否为电压阈值变化中断
 *
 * @param id DPDM模块ID
 * @param flag 中断标志
 * @retval bool 检查结果:
 *              true: 是电压阈值变化中断
 *              false: 不是电压阈值变化中断
 */
bool __hal_dpdm_is_vth_change(uint8_t id, uint32_t flag);

/**
 * @brief 检查是否为DP数据上升沿中断
 *
 * @param id DPDM模块ID
 * @param flag 中断标志
 * @retval bool 检查结果:
 *              true: 是DP数据上升沿中断
 *              false: 不是DP数据上升沿中断
 */
bool __hal_dpdm_is_dp_data_rasing(uint8_t id, uint32_t flag);

/**
 * @brief 检查是否为DP数据下降沿中断
 *
 * @param id DPDM模块ID
 * @param flag 中断标志
 * @retval bool 检查结果:
 *              true: 是DP数据下降沿中断
 *              false: 不是DP数据下降沿中断
 */
bool __hal_dpdm_is_dp_data_falling(uint8_t id, uint32_t flag);

/**
 * @brief 检查是否为DM数据上升沿中断
 *
 * @param id DPDM模块ID
 * @param flag 中断标志
 * @retval bool 检查结果:
 *              true: 是DM数据上升沿中断
 *              false: 不是DM数据上升沿中断
 */
bool __hal_dpdm_is_dm_data_rasing(uint8_t id, uint32_t flag);

/**
 * @brief 检查是否为DM数据下降沿中断
 *
 * @param id DPDM模块ID
 * @param flag 中断标志
 * @retval bool 检查结果:
 *              true: 是DM数据下降沿中断
 *              false: 不是DM数据下降沿中断
 */
bool __hal_dpdm_is_dm_data_falling(uint8_t id, uint32_t flag);

/**
 * @brief 清除DPDM中断标志
 *
 * @param id DPDM模块ID
 * @param flag 中断标志
 */
void __hal_dpdm_clear_intr_flag(uint8_t id, uint32_t flag);

/**
 * @brief 获取DPDM使能的中断
 *
 * @param id DPDM模块ID
 * @return uint32_t 使能的中断值
 */
uint32_t __hal_dpdm_get_enable_intr(uint8_t id);

/**
 * @brief 使能或禁用DPDM中断
 *
 * @param id DPDM模块ID
 * @param intr 中断类型
 * @param en 使能标志:
 *           true: 使能中断
 *           false: 禁用中断
 */
void __hal_dpdm_enable_intr(uint8_t id, uint32_t intr, bool en);

/**
 * @brief 更新DPDM电压阈值
 *
 * @param id DPDM通道ID
 * @param dpdm_vth DPDM电压阈值
 */
void hal_dpdm_update_vth(uint8_t id);

/**
 * @brief 初始化苹果设备检测功能
 *
 * @param id DPDM通道ID
 */
void hal_dpdm_apple_det_init(uint8_t id);

/**
 * @brief 设置苹果设备输出模式
 *
 * @param id DPDM通道ID
 * @param mode 苹果设备模式:
 *             0: APPLE_1A模式
 *             1: APPLE_2P1A模式
 *             2: APPLE_2P4A模式
 *             3: APPLE_3A模式
 */
void hal_dpdm_out_apple_mode_set(uint8_t id, uint8_t mode);

/**
 * @brief 打开DPDM输出数据的功能并配置相应能力
 *
 * @param id DPDM通道ID
 * @param pin DP/DM引脚选择:
 *            DPDM_DP: DP引脚
 *            DPDM_DM: DM引脚
 * @param src 缓冲器源选择
 * @param lv 缓冲器电平选择
 */
void hal_dpdm_buf_open(uint8_t id, DPDM_PIN pin, DPDM_BUF_SRC src, DPDM_BUF_LEVEL lv);

/**
 * @brief 关闭DPDM数据输出功能
 *
 * @param id DPDM通道ID
 * @param pin DP/DM引脚选择:
 *            DPDM_DP: DP引脚
 *            DPDM_DM: DM引脚
 */
void hal_dpdm_buf_close(uint8_t id, DPDM_PIN pin);

/**
 * @brief 设置DPDM引脚模式
 *
 * @param id DPDM通道ID
 * @param pin DP/DM引脚选择:
 *            DPDM_DP: DP引脚
 *            DPDM_DM: DM引脚
 * @param mode 引脚模式:
 *             DPDM_PIN_MODE_INPUT:  输入模式
 *             DPDM_PIN_MODE_OUTPUT: 输出模式
 */
void hal_dpdm_pin_mode(uint8_t id, DPDM_PIN pin, DPDM_PIN_MODE mode);

/**
 * @brief 设置DPDM引脚输出状态
 *
 * @param id DPDM通道ID
 * @param pin DP/DM引脚选择:
 *            DPDM_DP: DP引脚
 *            DPDM_DM: DM引脚
 * @param status 输出状态:
 *               ENABLE:  输出高电平
 *               DISABLE: 输出低电平
 */
void hal_dpdm_pin_output(uint8_t id, DPDM_PIN pin, STATE status);

/**
 * @brief 获取DPDM引脚输入状态
 *
 * @param id DPDM通道ID
 * @param pin DP/DM引脚选择:
 *            DPDM_DP: DP引脚
 *            DPDM_DM: DM引脚
 * @retval bool 输入状态:
 *              true:  输入高电平
 *              false: 输入低电平
 */
bool hal_dpdm_pin_get_input(uint8_t id, DPDM_PIN pin);

/**
 * @brief 选择DPDM通道路径
 *
 * @param id DPDM通道ID
 * @param path DPDM路径选择:
 *             DPDM_PATH_A: 选择路径A
 *             DPDM_PATH_B: 选择路径B
 *             DPDM_PATH_C: 选择路径C
 */
void hal_dpdm_sel_path(uint8_t id, DPDM_PATH path);

/**
 * @brief 初始化DPDM模块
 *
 * @param id DPDM通道ID
 */
void hal_dpdm_init(uint8_t id);

/**
 * @brief 使能或禁用DPDM模拟功能
 *
 * @param id DPDM通道ID
 * @param en 使能状态:
 *           ENABLE:  使能DPDM模拟功能
 *           DISABLE: 禁用DPDM模拟功能
 */
void hal_dpdm_analog_en(uint8_t id, STATE en);

/**
 * @brief 使能或禁用DPDM比较器输入
 *
 * @param id DPDM通道ID
 * @param en 使能状态:
 *           ENABLE:  使能比较器输入
 *           DISABLE: 禁用比较器输入
 */
void hal_dpdm_comp_in_en(uint8_t id, STATE en);

/**
 * @brief 初始化DPDM数字部分
 *
 * @param id DPDM通道ID
 */
void hal_dpdm_dig_init(uint8_t id);

/**
 * @brief 去初始化DPDM模块
 *
 * @param id DPDM通道ID
 */
void hal_dpdm_deinit(uint8_t id);

/**
 * @brief 配置DPDM输出寄存器状态
 *
 * @param id DPDM通道ID
 * @param state DPDM输出状态
 */
void hal_dpdm_out_register_config(uint8_t id, enum dpdm_out_state state);

/**
 * @brief 配置DPDM输入寄存器状态
 *
 * @param id DPDM通道ID
 * @param state DPDM输入状态
 */
void hal_dpdm_in_register_config(uint8_t id, enum dpdm_in_state state);

#endif
