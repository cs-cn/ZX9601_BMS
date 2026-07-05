#ifndef __SC2016_ATE_H__
#define __SC2016_ATE_H__

#include "types.h"

typedef enum {
    SEL_ALL_DIS,
    SEL_GPIO,
    SEL_DPDM,
    SEL_ALL
} T_IIC_SEL;

typedef enum {
    AIIC_PIN_AGPIO = 0,
    AIIC_PIN_DPDM
} AIIC_PIN;

typedef enum {
    BOOT_FLASH,
    BOOT_SRAM
} BOOT_ADDR;

/**
 * @brief 配置系统启动的区域和地址
 *
 * @param area BOOT_FLASH: 从FLASH启动
 *             BOOT_SRAM : 从SRAM启动
 * @param addr 启动地址 (byte地址)
 */
void hal_ate_boot_addr_set(BOOT_ADDR area, uint32_t addr);

/**
 * @brief 配置T_IIC使能的引脚
 *
 * @param sel T_IIC引脚选择:
 *            SEL_ALL_DIS : 全关闭
 *            SEL_GPIO    : 仅打开GPIO通道
 *            SEL_DPDM    : 仅打开DPDM通道
 *            SEL_ALL     : GPIO和DPDM通道都打开
 */
void hal_ate_config_test_iic(T_IIC_SEL sel);

/**
 * @brief 配置SWD功能
 *
 * @param en SWD功能使能状态:
 *           true: 使能SWD功能
 *           false: 禁用SWD功能
 */
void hal_ate_config_swd(bool en);

/**
 * @brief 配置IIC_S对应的GPIO
 *
 * @param en IIC_S GPIO选择:
 *           true : 使用DGPIO2/3作为SDA/SCL
 *           false: 使用DGPIO6/7作为SDA/SCL
 */
void hal_ate_config_test_iic_io(bool en);

/**
 * @brief 配置ADIE的TIIC pin
 *
 * @param pin AIIC引脚选择:
 *            AIIC_PIN_AGPIO: AGPIO4作为SCL, AGPIO3作为SDA
 *            AIIC_PIN_DPDM:  DP作为SCL, DM作为SDA
 * @param en  引脚功能使能状态:
 *            true:  使能引脚功能
 *            false: 关闭引脚功能
 */
void hal_ate_aiic_pin_sel(AIIC_PIN pin, bool en);
/**
 * @brief 配置ADIE的TIIC的输出延时
 *
 * @param en 输出延时使能状态:
 *           true: 使能输出延时
 *           false: 禁用输出延时
 */
void hal_ate_aiic_delay(bool en);

#endif
