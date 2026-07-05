#ifndef __SC2016_IIC_M_H__
#define __SC2016_IIC_M_H__

#include "sc2016.h"
#include "sc2016_d_registers.h"

#define IIC_M_NUM     (2)
#define IIC_M_BASE    ((uint32_t)IIC_M0)
#define IIC_M(id)     ((IIC_M_TypeDef*)(IIC_M_BASE + (id) * 0x1000))

#define IIC_TIMEOUT   5 // ms

#define READCOMMAND   0x01
#define READPROCESS   0x02
#define IICNACK       0x04
#define IICPROCESSING 0x08
#define IICTIMEOUT    0x10
#define DATAREADING   0x20
#define DATAWRITING   0x40
#define IICCOMPLETE   0x80

typedef enum {
    IIC_MST,
    IIC_SLV
} IIC_ROLE;

//IIC回调函数的定义
typedef uint8_t (* IICMFunc) (bool is_write, uint8_t reg_addr, uint8_t rx_data, uint8_t rx_num);

/**
 * @brief IIC模式初始化
 *
 * @param id IIC模块的ID, 0 或 1
 * @param role IIC的工作模式:
 *             IIC_MST: 主机模式
 *             IIC_SLV: 从机模式
 * @param slv_addr 从机地址 (仅在从机模式下使用)
 * @param clk 时钟频率:
 *            100000: 100KHz
 *            400000: 400KHz
 *            其他值: 对应的频率值
 */
void hal_iic_m_init(uint8_t id, IIC_ROLE role, uint8_t slv_addr, uint32_t clk);

/**
 * @brief IIC模块去初始化
 *
 * @param id IIC模块的ID, 0 或 1
 */
void hal_iic_m_deinit(uint8_t id);

/**
 * @brief 选择IIC引脚
 *
 * @param id IIC模块的ID, 0 或 1
 * @param is_dpdm 引脚选择标志:
 *                true: 使用DP/DM引脚
 *                false: 使用普通IO引脚
 */
void hal_iic_m_select_pin(uint8_t id, bool is_dpdm);

/**
 * @brief 设置DP/DM引脚角色
 *
 * @param id IIC模块的ID, 0 或 1
 * @param is_dm_scl 引脚角色设置:
 *                  true: DM作为SCL引脚, DP作为SDA引脚
 *                  false: DP作为SCL引脚, DM作为SDA引脚
 */
void hal_iic_m_set_dpdm_role(uint8_t id, bool is_dm_scl);

/**
 * @brief 更改IIC从机地址
 *
 * @param id IIC模块的ID, 0 或 1
 * @param slv_addr 新的从机地址
 */
void hal_iic_m_change_addr(uint8_t id, uint8_t slv_addr);

/**
 * @brief IIC数据传输函数（主机模式）
 *        支持写入后读取的操作，常用于I2C设备的寄存器读写
 *
 * @param id IIC模块的ID, 0 或 1
 * @param write 待写入的数据缓冲区指针（通常包含寄存器地址）
 * @param w_len 待写入的数据长度
 * @param read 用于读取的数据缓冲区指针
 * @param r_len 待读取的数据长度
 * @retval bool 传输结果:
 *              true: 传输成功
 *              false: 传输失败（NACK或超时）
 */
bool hal_iic_m_transfer(uint8_t id, uint8_t * write, uint8_t w_len, uint8_t * read, uint8_t r_len);

/**
 * @brief 映射从机寄存器区域
 *        用于设置从机模式下可访问的寄存器区域
 *
 * @param id IIC模块的ID, 0 或 1
 * @param reg_start 寄存器起始地址
 * @param reg_region 寄存器区域指针
 * @param reg_size 寄存器区域大小
 */
void hal_iic_m_slave_buffer_map(uint8_t id, uint8_t reg_start, uint8_t *reg_region, const uint8_t reg_size);

/**
 * @brief 注册从机模式回调函数
 *
 * @param id IIC模块的ID, 0 或 1
 * @param cb 回调函数指针，用于处理从机模式下的读写请求
 */
void hal_iic_m_slave_register_callback(uint8_t id, IICMFunc cb);

#endif
