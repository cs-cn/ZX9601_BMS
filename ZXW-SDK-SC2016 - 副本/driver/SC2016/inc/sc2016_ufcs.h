#ifndef __SC2016_UFCS_H__
#define __SC2016_UFCS_H__

#include "types.h"

#define UFCS_NUM    (2)

/**
 * @brief 设置UFCS发送引脚为高阻态
 *
 * @param dpdm_id DPDM通道ID
 * @param is_src 是否为源端:
 *               true:  源端
 *               false: 接收端
 * @param en 使能状态:
 *           true:  设置为高阻态
 *           false: 不设置为高阻态
 */
void hal_ufcs_tx_highz(uint8_t dpdm_id, bool is_src, bool en);

/**
 * @brief 设置UFCS源端发送引脚为高电平
 *
 * @param dpdm_id DPDM通道ID
 * @param en 使能状态:
 *           true:  设置为高电平
 *           false: 不设置为高电平
 */
void hal_ufcs_src_tx_high(uint8_t dpdm_id, bool en);

/**
 * @brief 设置UFCS接收端发送引脚为高电平
 *
 * @param dpdm_id DPDM通道ID
 * @param en 使能状态:
 *           true:  设置为高电平
 *           false: 不设置为高电平
 */
void hal_ufcs_snk_tx_high(uint8_t dpdm_id, bool en);

/**
 * @brief 使能或禁用UFCS DPDM中断
 *
 * @param dpdm_id DPDM通道ID
 * @param is_src 是否为源端:
 *               true:  源端
 *               false: 接收端
 * @param isr_en 中断使能状态:
 *               true:  使能中断
 *               false: 禁用中断
 */
void hal_ufcs_dpdm_isr_en(uint8_t dpdm_id,bool is_src, bool isr_en);

/**
 * @brief 获取UFCS DP引脚电压阈值
 *
 * @param id UFCS通道ID
 * @return uint8_t DP引脚电压阈值
 */
uint8_t hal_ufcs_get_dp_vth(uint8_t id);

/**
 * @brief 获取UFCS DM引脚电压阈值
 *
 * @param id UFCS通道ID
 * @return uint8_t DM引脚电压阈值
 */
uint8_t hal_ufcs_get_dm_vth(uint8_t id);

/**
 * @brief 设置UFCS接收超时时间
 *
 * @param id UFCS通道ID
 * @param time 超时时间值
 */
void hal_ufcs_set_rx_timeout(uint8_t id,uint8_t time);

/**
 * @brief 获取UFCS数据准备完成标志
 *
 * @param id UFCS通道ID
 * @retval bool 数据准备状态:
 *              true:  数据准备完成
 *              false: 数据准备未完成
 */
bool hal_ufcs_get_data_ready_flag(uint8_t id);

/**
 * @brief 获取UFCS波特率计算完成状态
 *
 * @param id UFCS通道ID
 * @retval bool 计算完成状态:
 *              true:  计算完成
 *              false: 计算未完成
 */
bool hal_ufcs_cal_done(uint8_t id);

/**
 * @brief 获取UFCS接收字节完成标志
 *
 * @param id UFCS通道ID
 * @retval bool 接收状态:
 *              true:  接收完成
 *              false: 接收未完成
 */
bool hal_ufcs_rx_byte_done(uint8_t id);

/**
 * @brief 获取UFCS发送字节完成标志
 *
 * @param id UFCS通道ID
 * @retval bool 发送状态:
 *              true:  发送完成
 *              false: 发送未完成
 */
bool hal_ufcs_tx_byte_done(uint8_t id);

/**
 * @brief 获取UFCS发送FIFO空标志
 *
 * @param id UFCS通道ID
 * @retval bool FIFO状态:
 *              true:  FIFO为空
 *              false: FIFO非空
 */
bool hal_ufcs_tx_fifo_empty(uint8_t id);

/**
 * @brief 检查UFCS发送FIFO是否为空
 *
 * @param id UFCS通道ID
 * @retval bool FIFO状态:
 *              true:  FIFO为空
 *              false: FIFO非空
 */
bool hal_ufcs_tx_fifo_is_empty(uint8_t id);

/**
 * @brief 获取UFCS中断标志
 *
 * @param id UFCS通道ID
 * @return uint32_t 中断标志值
 */
uint32_t hal_ufcs_get_flag(uint8_t id);

/**
 * @brief 清除UFCS中断标志
 *
 * @param id UFCS通道ID
 */
void hal_ufcs_clear_flag(uint8_t id);

/**
 * @brief 设置UFCS波特率
 *
 * @param id UFCS通道ID
 * @param baudrate 波特率值
 */
void hal_ufcs_baudrate_set(uint8_t id, uint16_t baudrate);

/**
 * @brief 计算UFCS波特率
 *
 * @param id UFCS通道ID
 * @return uint16_t 计算得到的波特率值
 */
uint16_t hal_ufcs_cal_bdrate(uint8_t id);

/**
 * @brief 获取UFCS接收数据
 *
 * @param id UFCS通道ID
 * @return uint8_t 接收到的数据
 */
uint8_t hal_ufcs_get_rx_data(uint8_t id);

/**
 * @brief
 *o
 * @param id
 * @return bool
 */
bool hal_ufcs_is_rx_fifo_empty(uint8_t id);

/**
 * @brief 发送UFCS硬复位信号
 *
 * @param id UFCS通道ID
 */

void hal_ufcs_send_hard_reset(uint8_t id);

/**
 * @brief 发送UFCS线缆复位信号
 *
 * @param id UFCS通道ID
 */
void hal_ufcs_send_cable_reset(uint8_t id);

/**
 * @brief 同步发送UFCS数据(阻塞式)
 *
 * @param id UFCS通道ID
 * @param buffer 待发送数据缓冲区指针
 * @param len 待发送数据长度
 */
void hal_ufcs_send_data_sync(uint8_t id, uint8_t* buffer, uint8_t len);

/**
 * @brief 异步发送UFCS数据(非阻塞式)
 *
 * @param id UFCS通道ID
 * @param buffer 待发送数据缓冲区指针
 * @param cnt 待发送数据计数
 */
void hal_ufsc_send_data_asyn(uint8_t id, uint8_t* buffer,uint8_t cnt);

/**
 * @brief 接收UFCS数据
 *
 * @param id UFCS通道ID
 * @return uint8_t 接收到的数据
 */
uint8_t hal_ufcs_recv_data(uint8_t id);

/**
 * @brief 获取UFCS接收FIFO中数据计数
 *
 * @param id UFCS通道ID
 * @return uint8_t FIFO中数据计数
 */
uint8_t hal_ufcs_get_rx_fifo_cnt(uint8_t id);

/**
 * @brief 清除UFCS接收FIFO
 *
 * @param id UFCS通道ID
 */
void hal_ufcs_clear_rx_fifo(uint8_t id);

/**
 * @brief 初始化UFCS源端
 *
 * @param id UFCS通道ID
 * @param dpdm_id DPDM通道ID
 * @param uart_en UART使能状态:
 *                true:  使能UART
 *                false: 禁用UART
 */
void hal_ufcs_src_init(uint8_t id, uint8_t dpdm_id, bool uart_en);

/**
 * @brief 初始化UFCS接收端
 *
 * @param id UFCS通道ID
 * @param dpdm_id DPDM通道ID
 */
void hal_ufcs_snk_init(uint8_t id, uint8_t dpdm_id);

/**
 * @brief 去初始化UFCS模块
 *
 * @param id UFCS通道ID
 * @param dpdm_id DPDM通道ID
 */
void hal_ufcs_deinit(uint8_t id,uint8_t dpdm_id);

/**
 * @brief 注册UFCS中断回调函数
 *
 * @param id UFCS通道ID
 * @param cb UFCS中断回调函数指针
 */

void hal_ufcs_register_callback(uint8_t id, pFuncId cb);

#endif
