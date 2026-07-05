#ifndef __SC2016_IIC_S_H__
#define __SC2016_IIC_S_H__

#include "types.h"
#include "sc2016_d_registers.h"

typedef enum {
    CLEAR = 0x0,
    SET = 0x1
} IIC_S_IC;

typedef enum {
    IIC_S_AMBA = 0x00,
    IIC_S_SRAM = 0x01
} IIC_S_MODE;

static inline void __hal_iic_s_clr_intr_flag(void) {
    IIC_S->IC = IIC_S->IF;
}

static inline uint8_t __hal_iic_s_get_dev_addr(void) {
    return IIC_S->DEV;
}

/**
 * @brief 初始化IIC_S模块
 *
 * @param iic_s_mode IIC_S可访问范围 IIC_S_AMBA/IIC_S_SRAM
 * @param addr 7bit addr(地址配置为IIC_S_SRAM模式时，addr的BIT6要强制为1)
 */
void hal_iic_s_init(IIC_S_MODE iic_s_mode, uint32_t addr);

/**
 * @brief 关闭IIC_S模块
 *
 */
void hal_iic_s_deinit(void);

/**
 * @brief 使能/关闭IIC_S模块中断
 *
 * @param en   true-使能，false-关闭
 * @param intr 对应中断 WR/RD/DEV_MATCH
 */
void hal_iic_enable_intr(bool en, uint32_t intr);

/**
 * @brief 设置SRAM模式下访问的地址范围
 *
 * @param addr   起始SRAM地址
 * @param length 可访问的长度
 * @return true  配置成功
 * @return false 配置失败
 */
bool hal_iic_s_set_sram_addr(uint32_t *addr, uint32_t length);

#endif
