#ifndef __SC2016_ANALOG_H__
#define __SC2016_ANALOG_H__

#include "types.h"

typedef enum {
    DIS_VBUSM = 0, // 50mA
    DIS_VBUSP      // 1K / 100mA
} DCH_TYPE;

typedef enum {
    DCH_VBUSP_50MA = 0,
    DCH_VBUSP_100MA,
} DCH_VBUSP_CAP;

typedef enum {
    PDO_NONE = 0,
    PDO_NTC0,    /**< NTC0 */
    PDO_NTC1,    /**< SCL */
    PDO_NTC2     /**< VTR */
} PDO_PIN;

typedef enum {
    PDO_DIS = 0,
    PDO_4UA,
    PDO_20UA,
    PDO_100UA,
} PDO_CAPACITY;

typedef enum {
    UVP_DIS = 0,  // disable uvp
    UVP_TH_75,    // uvp threshold 75%
    UVP_TH_85,    // uvp threshold 85%
    UVP_TH_95,    // uvp threshold 95%
} UVP_TH;

typedef enum {
    OVP_TH_6P5V = 0, // 6.5V ovp
    OVP_TH_15V,      // 15V ovp
    OVP_TH_24V,      // 24V ovp
    OVP_TH_30V,      // 30V ovp
} OVP_TH;

typedef enum {
    SCP_TH_100mV = 0, // 100mV/Rsense
    SCP_TH_150mV,     // 150mV/Rsense
    SCP_TH_200mV,     // 200mV/Rsense
    SCP_TH_400mV,     // 400mV/Rsense
} SCP_TH;

/**
 * @brief 初始化模拟模块
 *
 * @param id 模拟模块ID
 */
void hal_analog_init(uint8_t id);

/**
 * @brief 使能或禁用NDRV
 *
 * @param id NDRV ID
 * @param en 使能状态:
 *           ENABLE: 使能
 *           DISABLE: 禁用
 */
void hal_analog_ndrv_en(uint8_t id, STATE en);

/**
 * @brief 配置NDRV上拉和下拉电阻
 *
 * @param id NDRV ID
 * @param pu_en 上拉使能状态:
 *              ENABLE: 使能上拉
 *              DISABLE: 禁用上拉
 * @param pd_en 下拉使能状态:
 *              ENABLE: 使能下拉
 *              DISABLE: 禁用下拉
 */
void hal_analog_ndrv_conf(uint8_t id, STATE pu_en, STATE pd_en);

/**
 * @brief 检查NDRV是否使能
 *
 * @param id NDRV ID
 * @retval bool NDRV使能状态:
 *              true: 已使能
 *              false: 未使能
 */
bool hal_analog_ndrv_is_en(uint8_t id);

/**
 * @brief 检查CSNS是否选择20倍增益
 *
 * @param id CSNS ID
 * @retval bool CSNS增益选择状态:
 *              true: 选择20倍增益
 *              false: 选择其他增益
 */
bool hal_analog_csns_is_sel_20x(uint8_t id);

/**
 * @brief 设置DCH VBUSP参数
 *
 * @param id DCH ID
 * @param cap VBUSP电容选择:
 *            DCH_VBUSP_50MA: 50mA
 *            DCH_VBUSP_100MA: 100mA
 */
void hal_analog_dch_vbusp_set(uint8_t id, DCH_VBUSP_CAP cap);

/**
 * @brief 使能或禁用DCH
 *
 * @param id DCH ID
 * @param en 使能状态:
 *           true: 使能
 *           false: 禁用
 * @param type DCH类型:
 *             DIS_VBUSM: VBUSM类型(50mA)
 *             DIS_VBUSP: VBUSP类型(100mA)
 */
void hal_analog_dch_enable(uint8_t id, bool en, DCH_TYPE type);

/**
 * @brief 检查DCH是否使能
 *
 * @param id DCH ID
 * @retval bool DCH使能状态:
 *              true: 已使能
 *              false: 未使能
 */
bool hal_analog_dch_is_enable(uint8_t id);

/**
 * @brief 初始化PDO模块
 */
void hal_analog_pdo_init(void);

/**
 * @brief 设置PDO参数
 *
 * @param cap PDO电容值:
 *            PDO_DIS: 禁用
 *            PDO_4UA: 4μA
 *            PDO_20UA: 20μA
 *            PDO_100UA: 100μA
 * @param pin PDO引脚:
 *            PDO_NONE: 无引脚
 *            PDO_NTC0: AGPIO0引脚
 *            PDO_NTC1: AGPIO1引脚
 */
void hal_analog_pdo_set(PDO_CAPACITY cap, PDO_PIN pin);

/**
 * @brief 使能或禁用SCP保护
 *
 * @param id 通道ID
 * @param en 使能状态:
 *           true: 使能SCP保护
 *           false: 禁用SCP保护
 * @param th SCP阈值:
 *           SCP_TH_100mV: 100mV/Rsense
 *           SCP_TH_150mV: 150mV/Rsense
 *           SCP_TH_200mV: 200mV/Rsense
 *           SCP_TH_400mV: 400mV/Rsense
 */
void hal_analog_scp_enable(uint8_t id, bool en, SCP_TH th);

/**
 * @brief 使能或禁用UVP保护
 *
 * @param en 使能状态:
 *           true: 使能UVP保护
 *           false: 禁用UVP保护
 * @param th UVP阈值:
 *           UVP_DIS: 禁用UVP
 *           UVP_TH_75: 75%阈值
 *           UVP_TH_85: 85%阈值
 *           UVP_TH_95: 95%阈值
 */
void hal_analog_uvp_enable(bool en, UVP_TH th);

/**
 * @brief 使能或禁用OVP保护
 *
 * @param id 通道ID
 * @param en 使能状态:
 *           true: 使能OVP保护
 *           false: 禁用OVP保护
 * @param th OVP阈值:
 *           OVP_TH_6P5V: 6.5V OVP
 *           OVP_TH_15V: 15V OVP
 *           OVP_TH_24V: 24V OVP
 *           OVP_TH_30V: 30V OVP
 */
void hal_analog_ovp_enable(uint8_t id, bool en, OVP_TH th);

/**
 * @brief 使能或禁用DPDM OVP保护
 *
 * @param id 通道ID
 * @param en 使能状态:
 *           true: 使能DPDM OVP保护
 *           false: 禁用DPDM OVP保护
 */
void hal_analog_dpdm_ovp_enable(uint8_t id, bool en);

/**
 * @brief 使能或禁用CC OVP保护
 *
 * @param id 通道ID
 * @param en 使能状态:
 *           true: 使能CC OVP保护
 *           false: 禁用CC OVP保护
 */
void hal_analog_cc_ovp_enable(uint8_t id, bool en);

/**
 * @brief 使能或禁用CC低功耗模式
 *
 * @param en 使能状态:
 *           0: 禁用
 *           非0: 使能
 */
void hal_analog_cc_lowpower_en(uint8_t en);

/**
 * @brief 使模数混合模块进入睡眠模式
 *        通过清除相关寄存器配置来降低功耗
 */
void hal_analog_sleep(void);

/**
 * @brief 使能或禁用NDRV钳位功能
 *
 * @param id NDRV通道ID
 * @param en 使能状态:
 *           true: 使能NDRV钳位
 *           false: 禁用NDRV钳位
 */
void hal_analog_ndrv_clamp_en(uint8_t id, bool en);

/**
 * @brief 监控模拟寄存器安全状态
 *        如果寄存器状态异常，将触发系统复位
 */
void hal_analog_reg_safe_moniter(void);

/**
 * @brief 初始化模拟寄存器安全监控
 *        设置初始安全标记值
 */
void hal_analog_reg_safe_init(void);

#endif
