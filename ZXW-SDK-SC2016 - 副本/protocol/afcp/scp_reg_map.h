#ifndef __SCP_REG_MAP__
#define __SCP_REG_MAP__

#include "types.h"

#define AFCP_PORT_NUM           2


#define SCP_FULL_MAP

#define SCP_VER_H               0x02
#define SCP_VER_L               0x03

#define SCP_A                   1
#define SCP_B                   2

#define SCP_LV                  0x01
#define SCP_HV                  0x02
#define SCP_HLV                 0x03

#define FCP_REG_MAP_NUM         30
#define SCP_DEF_REG_START       0x7C
#define SCP_DEF_REG_END         0xDF
#define SCP_OP_REG_START        0xA0
#define SCP_OP_REG_END          0xCF
#define SCP_AUT_REG_START       0x7C
#define SCP_AUT_REG_END         0xEF

#define SCP_REG_AUT_NUM         (SCP_AUT_REG_END - SCP_AUT_REG_START + 1) // 116
#define SCP_REG_DEF_NUM         (SCP_DEF_REG_END - SCP_DEF_REG_START + 1) // 84
#define SCP_OP_REG_MAP_NUM      (SCP_OP_REG_END - SCP_OP_REG_START + 1)   // 48

#define SCP_REG_OFFSET(addr)    (addr - SCP_DEF_REG_START)
#define SCP_REG_ADDR(offset)    (offset + SCP_DEF_REG_START)
#define SCP_OP_REG_OFFSET(addr) (addr - SCP_OP_REG_START)


// SCP_CFG_5P5V
#define SCP_5V_MAX_VBUS_MV  5500
#define SCP_5V_MIN_VBUS_MV  3400
#define SCP_5V_MAX_IBUS_MA  5000
#define SCP_5V_MIN_IBUS_MA  500
// SCP_CFG_10V
#define SCP_10V_MAX_VBUS_MV 10000
#define SCP_10V_MIN_VBUS_MV 5500
#define SCP_10V_MAX_IBUS_MA 2200
#define SCP_10V_MIN_IBUS_MA 300
// SCP_CFG_12V
#define SCP_12V_MAX_VBUS_MV 12000
#define SCP_12V_MIN_VBUS_MV 3400
#define SCP_12V_MAX_IBUS_MA 5000
#define SCP_12V_MIN_IBUS_MA 300

//SCP_CFG_20V
#define SCP_20V_MAX_VBUS_MV 20000
#define SCP_20V_MIN_VBUS_MV 5500
#define SCP_20V_MAX_IBUS_MA 6600
#define SCP_20V_MIN_IBUS_MA 300


typedef struct {
    uint8_t addr;
    // uint8_t data;
    uint8_t access;
} SCP_SLAVE_REG;

struct scp_vboundary_s {
    uint16_t min_vbus_mv;
    uint16_t max_vbus_mv;
    uint16_t min_ibus_ma;
    uint16_t max_ibus_ma;
    uint16_t vboundary_mv;
    uint16_t iboundary_ma;
    uint16_t vin_vboundary_mv;
    uint16_t vin_iboundary_ma;
};

extern const SCP_SLAVE_REG fcp_reg_default_addr_access[];
extern const uint8_t scp_reg_default_access[];

/**
 * @brief 获取默认的 SCP 电压边界配置
 *
 * 返回指向指定 scp 实例默认电压/电流边界配置的指针，可用于初始化或比较。
 *
 * @param id SCP 实例 id
 * @return struct scp_vboundary_s* 指向默认边界结构体，若不存在返回 NULL
 */
struct scp_vboundary_s *scp_vboundary_default(uint8_t id);

/**
 * @brief 获取 SCP 寄存器映射基地址指针
 *
 * 根据 scp 类型与电源类型返回对应寄存器默认表的基地址。
 *
 * @param id SCP 实例 id
 * @param scp_type scp 类型标识
 * @param pwr_type 电源类型或模式
 * @return const uint8_t* 指向寄存器映射表基地址，若不存在返回 NULL
 */
const uint8_t* scp_get_reg_map_base(uint8_t id, uint8_t scp_type, uint8_t pwr_type);

#endif
