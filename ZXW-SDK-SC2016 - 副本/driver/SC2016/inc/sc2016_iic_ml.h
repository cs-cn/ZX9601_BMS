#ifndef __SC2016_IIC_ML_H__
#define __SC2016_IIC_ML_H__

#include "sc2016.h"
#include "kfifo.h"

#define IIC_ML_TX_NUM_TH     8
#define IIC_ML_RX_NUM_TH     8
#define IIC_ML_BUF_SIZE      0x80    // Must be (1UL << n)
#define IIC_ML_DEV_ADDR_BASE 0x20
#define IIC_ML_CRC_DEF       0xFF
#define IIC_ML_CRC_POLY      0x07
#define IIC_ML_MAX_FREQ      2500000 // 2.5M

typedef enum {
    FIFO_EMPTY = 0x00,
    INVALID_DATA = 0x01,
    FIFO_ERR = 0x02,
    TRANS_SUCCESS = 0x04

} IICML_ERR;

typedef struct {
    volatile bool busy;
    volatile uint8_t trans_res;
    volatile uint8_t pendsv_irq_cnt;
    volatile uint8_t iicml_irq_cnt;
    volatile uint8_t crc_cnt;
    volatile uint8_t pendsv_crc_cnt;
    volatile uint8_t iicml_crc_cnt;


    volatile bool is_block;
    volatile uint8_t block_send_index;
    volatile uint8_t block_receive_index;
    volatile bool is_isr;
    volatile uint8_t isr_send_index;
    volatile uint8_t isr_receive_index;

    uint32_t last_fifo_out;

    volatile bool isr_flag;
    volatile bool block_flag;
    volatile bool crc_flag;

    volatile bool iicml_crc_en;

    uint8_t current_priority;
    uint8_t isr_r_crc;
    uint8_t block_r_crc;
    uint8_t r_crc;
    struct kfifo fifo;
    uint8_t buf[IIC_ML_BUF_SIZE];
    // void (*iic_ml_cb)(uint8_t wpos) cb;
} IIC_ML_CTRL;

extern IIC_ML_CTRL ml_ctrl;

/**
 * @brief IIC多线程模式初始化
 *
 * @param slv_addr 从机地址
 * @param clk 时钟频率
 */
void hal_iic_ml_init(uint8_t slv_addr, uint32_t clk);

/**
 * @brief IIC多线程模式去初始化
 */
void hal_iic_ml_deinit(void);

/**
 * @brief 检查是否发生中断
 *
 * @retval bool 中断状态:
 *              true: 发生中断
 *              false: 未发生中断
 */
bool hal_iic_ml_is_intr_occured(void);

/**
 * @brief 检查IIC是否处于忙状态
 *
 * @retval bool 忙状态:
 *              true: 忙
 *              false: 空闲
 */
bool hal_iic_ml_is_busy(void);

/**
 * @brief 检查IIC ML资源状态
 *
 * @retval bool 资源状态:
 *              true: 资源可用
 *              false: 资源不可用
 */
bool hal_iic_ml_res(void);

/**
 * @brief 启用或禁用CRC校验
 *
 * @param en CRC使能标志:
 *           true: 启用CRC校验
 *           false: 禁用CRC校验
 */
void hal_iic_ml_crc_enable(bool en);

/**
 * @brief 检查CRC校验是否完成
 *
 * @retval bool CRC校验状态:
 *              true: CRC校验已完成
 *              false: CRC校验未完成
 */
bool hal_iic_ml_crc_finish(void);

/**
 * @brief 写入数据到指定地址(非阻塞)
 *
 * @param addr 目标地址
 * @param write 待写入的数据缓冲区指针
 * @param w_len 待写入的数据长度
 * @retval bool 写入结果:
 *              true: 写入成功
 *              false: 写入失败
 */
bool hal_iic_ml_write(uint16_t addr, uint8_t *write, uint8_t w_len);

/**
 * @brief 写入数据到指定地址(阻塞)
 *
 * @param addr 目标地址
 * @param write 待写入的数据缓冲区指针
 * @param w_len 待写入的数据长度
 * @retval bool 写入结果:
 *              true: 写入成功
 *              false: 写入失败
 */
bool hal_iic_ml_write_block(uint16_t addr, uint8_t *write, uint8_t w_len);

/**
 * @brief 在ISR中写入数据到指定地址
 *
 * @param addr 目标地址
 * @param write 待写入的数据缓冲区指针
 * @param w_len 待写入的数据长度
 * @retval bool 写入结果:
 *              true: 写入成功
 *              false: 写入失败
 */
bool hal_iic_ml_write_isr(uint16_t addr, uint8_t *write, uint8_t w_len);

/**
 * @brief 从指定地址读取数据(非阻塞)
 *
 * @param addr 目标地址
 * @param r_len 待读取的数据长度
 * @retval bool 读取结果:
 *              true: 读取成功
 *              false: 读取失败
 */
bool hal_iic_ml_read(uint16_t addr, uint8_t r_len);

/**
 * @brief 从指定地址读取数据(阻塞)
 *
 * @param addr 目标地址
 * @param r_len 待读取的数据长度
 * @retval bool 读取结果:
 *              true: 读取成功
 *              false: 读取失败
 */
bool hal_iic_ml_read_block(uint16_t addr, uint8_t r_len);

/**
 * @brief 在ISR中从指定地址读取数据
 *
 * @param addr 目标地址
 * @param r_len 待读取的数据长度
 * @retval bool 读取结果:
 *              true: 读取成功
 *              false: 读取失败
 */
bool hal_iic_ml_read_isr(uint16_t addr, uint8_t r_len);

#endif
