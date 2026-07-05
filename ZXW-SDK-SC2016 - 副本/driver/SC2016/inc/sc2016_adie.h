#ifndef __SC2016_ADIE_H__
#define __SC2016_ADIE_H__

#include "types.h"

#define ADIE_BANK_NUM      3
#define ADIE_BANK_SIZE     256
#define ANA_ADIE_TRIGGER   BIT(31)

#define ASYS_ADDR(X)       ((uint32_t) & ASYS->X)
#define AWDT_ADDR(X)       ((uint32_t) & AWDT->X)
#define AGPIO_ADDR(X)      ((uint32_t) & AGPIO->X)
#define INDET_ADDR(X)      ((uint32_t) & INDET->X)
#define ANA_ADDR(X)        ((uint32_t) & ANA->X)
#define PROTECT_ADDR(X)    ((uint32_t) & PROTECT->X)
#define QDET_ADDR(X)       ((uint32_t) & QDET->X)
#define ADC_ADDR(X)        ((uint32_t) & ADC->X)
#define ADPDM_ADDR(X, id)  ((uint32_t) & ADPDM0->X + id * 0x10)
#define ADPDM_PATH_ADDR(X) ((uint32_t) & ADPDM_PATH->X)
#define ACC_ADDR(X, id)    ((uint32_t) & ACC0->X + id * 0x10)
#define ACHRG_ADDR(X)      ((uint32_t) & ACHRG->X)
#define AVBAT_ADDR(X)      ((uint32_t) & AVBAT->X)
#define ADMUX_ADDR(X)      ((uint32_t) & ADMUX->X)
#define AIIC_ADDR(X)       ((uint32_t) & AIIC->X)
#define ADUMMY_ADDR(X)     ((uint32_t) & ADUMMY->X)
#define ADIG_TM_ADDR(X)    ((uint32_t) & ADIG_TM->X)
#define TRIM_ADDR(X)       ((uint32_t) & TRIM->X)
#define TRIM2_ADDR(X)      ((uint32_t) & TRIM2->X)
#define SCAN_ADDR(X)       ((uint32_t) & SCAN->X)

typedef enum {
    ASYS_INT_DPDMA              = 0,
    ASYS_INT_DPDMB              = 1,
    ASYS_INT_DPDMC              = 2,
    ASYS_INT_DPDMD              = 3,
    ASYS_INT_CC_A               = 4,
    ASYS_INT_CC_B               = 5,
    ASYS_INT_PROTECT            = 8,
    ASYS_INT_AGPIO              = 9,
    ASYS_INT_ADC                = 10,
    ASYS_INT_CRC                = 11,
    ASYS_INT_CHARGE             = 12,
    ASYS_INT_INDET_WAKEUP       = 13,
    ASYS_INT_AGPIO0_WAKEUP      = 14,
    ASYS_INT_VBUS_UVLO_WAKEUP   = 15
} ASYS_INT_TYPE;

typedef enum {
    DDIE,
    ADIE,
    ALL_DIE
} DIE_MOD;

extern uint8_t adie_regmap[ADIE_BANK_NUM][ADIE_BANK_SIZE];

/**
 * @brief 复位所有Ddie和Adie接口的寄存器
 *        通过设置ASYS控制寄存器的RST_ADIE位来复位ADIE寄存器
 */
void hal_adie_reset_regmap(void);

/**
 * @brief 更新模拟模块接口的寄存器映射
 *
 * @param bank 寄存器组编号
 * @param reg 寄存器数据指针
 * @param addr 寄存器地址
 * @param len 数据长度
 * @retval bool 更新结果:
 *              true: 更新成功
 *              false: 更新失败(地址越界)
 */
bool hal_adie_update_regmap(uint8_t bank, uint8_t *reg, uint8_t addr, uint8_t len);

/**
 * @brief 设置ADIE寄存器数据
 *
 * @param addr 寄存器地址(包含组号和地址)
 * @param reg 数据缓冲区指针
 * @param len 数据长度
 * @retval bool 设置结果:
 *              true: 设置成功
 *              false: 设置失败(地址越界)
 */
bool hal_adie_set_regmap_data(uint16_t addr, uint8_t *reg, uint8_t len);

/**
 * @brief 获取ADIE寄存器数据
 *
 * @param addr 寄存器地址(包含组号和地址)
 * @param reg 数据缓冲区指针
 * @param len 数据长度
 * @retval bool 获取结果:
 *              true: 获取成功
 *              false: 获取失败(地址越界)
 */
bool hal_adie_get_regmap_data(uint16_t addr, uint8_t *reg, uint8_t len);

/**
 * @brief 以块方式设置ADIE寄存器数据
 *
 * @param addr 寄存器地址(包含组号和地址)
 * @param reg 数据缓冲区指针
 * @param len 数据长度
 * @retval bool 设置结果:
 *              true: 设置成功
 *              false: 设置失败(地址越界)
 */
bool hal_adie_set_regmap_data_block(uint16_t addr, uint8_t *reg, uint8_t len);

/**
 * @brief 以块方式获取ADIE寄存器数据
 *
 * @param addr 寄存器地址(包含组号和地址)
 * @param reg 数据缓冲区指针
 * @param len 数据长度
 * @retval bool 获取结果:
 *              true: 获取成功
 *              false: 获取失败
 */
bool hal_adie_get_regmap_data_block(uint16_t addr, uint8_t *reg, uint8_t len);

/**
 * @brief 在中断服务程序中设置ADIE寄存器数据
 *
 * @param addr 寄存器地址(包含组号和地址)
 * @param reg 数据缓冲区指针
 * @param len 数据长度
 * @retval bool 设置结果:
 *              true: 设置成功
 *              false: 设置失败(地址越界)
 */
bool hal_adie_set_regmap_data_isr(uint16_t addr, uint8_t *reg, uint8_t len);

/**
 * @brief 在中断服务程序中获取ADIE寄存器数据
 *
 * @param addr 寄存器地址(包含组号和地址)
 * @param reg 数据缓冲区指针
 * @param len 数据长度
 * @retval bool 获取结果:
 *              true: 获取成功
 *              false: 获取失败(地址越界)
 */
bool hal_adie_get_regmap_data_isr(uint16_t addr, uint8_t *reg, uint8_t len);

/**
 * @brief 转储ADIE寄存器数据
 *
 * @param addr 寄存器起始地址(包含组号和地址)
 * @param len 数据长度
 * @retval bool 转储结果:
 *              true: 转储成功
 *              false: 转储失败(地址越界)
 */
bool hal_adie_dump_regmap_data(uint16_t addr, uint16_t len);

/**
 * @brief 触发ADIE中断
 *
 * @param intr 中断类型位图
 */
void hal_adie_intr_trigger(uint32_t intr);

/**
 * @brief 处理ADIE中断
 */
void hal_adie_intr_process(void);

#endif
