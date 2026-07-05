#ifndef __SC2016_UART_H__
#define __SC2016_UART_H__

#include "types.h"
#include "sc2016_d_registers.h"

#define UART_NUM                 (3)

#define UART_BASE                ((uint32_t)UART0)
#define UART(id)                 ((UART_TypeDef*)(UART_BASE + (id) * 0x1000))

#define UART_TX_FIFO_TH          (4)
#define UART_RX_FIFO_TH          (4)

#define UART_SEND_TIMEOUT        (500)

/* baudrate = 12M / code */
typedef enum {
    /* baudrate   code */
    UART_9600   = 0x4E2,
    UART_19200  = 0x271,
    UART_38400  = 0x138,
    UART_57600  = 0xD0,
    UART_115200 = 0x68,
    UART_256000 = 0x2F,
    UART_512000 = 0x17,
    UART_1M     = 0x0B,
    UART_2M     = 0x05
} UART_BDRATE;

typedef enum {
    /* baudrate   code */
    UART_BAUDRATE_TO_100US,
    UART_BAUDRATE_TO_200US
} UART_BAUDRATE_TO;

typedef enum {
    UART_TX_GPIO0,
    UART_TX_GPIO2
} UART_TX_PIN;

typedef enum {
    UART_RX_GPIO1,
    UART_RX_GPIO3
} UART_RX_PIN;

/**
 * @brief 设置UART波特率
 *
 * @param id uart端口号
 * @param baudrate 波特率值
 */
static inline void __hal_uart_set_bdrate(uint8_t id, uint16_t baudrate) {
    UART(id)->CTRL = (UART(id)->CTRL & ~UART_CTRL_BAUDRATE_MASK) | (baudrate);
}

/**
 * @brief 设置UART接收超时时间
 *
 * @param id uart端口号
 * @param timeout 超时时间值
 */
static inline void __hal_uart_set_rx_timeout(uint8_t id, uint8_t timeout) {
    UART_TO_RX_TIMEOUT_SET(UART(id), UART_TO_RX_TIMEOUT(timeout));
}

/**
 * @brief 计算UART波特率
 *
 * @param id uart端口号
 * @return uint16_t 计算得到的波特率值
 */
static inline uint16_t __hal_uart_cal_bdrate(uint8_t id) {
    return (uint16_t)(UART(id)->CAL_BAUD >> 16);
}

/**
 * @brief 获取UART波特率计算完成状态
 *
 * @param id uart端口号
 * @retval bool 波特率计算完成状态:
 *              true:  计算完成
 *              false: 计算未完成
 */
static inline bool __hal_uart_get_cal_done(uint8_t id) {
    return (UART(id)->ST & UART_ST_CAL_DONE);
}

/**
 * @brief 设置UART发送数据
 *
 * @param id uart端口号
 * @param ch 待发送的字符数据
 */
static inline void __hal_uart_set_tx_data(uint8_t id, uint8_t ch) {
    UART(id)->SBUF = ch;
}

/**
 * @brief 清除UART发送字节完成标志
 *
 * @param id uart端口号
 */
static inline void __hal_uart_clear_tx_byte_flag(uint8_t id) {
    UART(id)->IC = UART_IC_TX_BYTE_DONE;
}

/**
 * @brief 获取UART发送FIFO空标志
 *
 * @param id uart端口号
 * @retval bool FIFO状态:
 *              true:  FIFO为空
 *              false: FIFO非空
 */
static inline bool __hal_uart_get_tx_fifo_empty_flag(uint8_t id) {
    return (UART(id)->IF & UART_IF_TX_FIFO_EMPTY);
}

//rx
/**
 * @brief 获取UART接收数据
 *
 * @param id uart端口号
 * @return uint8_t 接收到的数据
 */
static inline uint8_t __hal_uart_get_rx_data(uint8_t id) {
    return (uint8_t)(UART(id)->RBUF);
}

/**
 * @brief 获取UART接收字节完成标志
 *
 * @param id uart端口号
 * @retval bool 接收状态:
 *              true:  接收完成
 *              false: 接收未完成
 */
static inline bool __hal_uart_get_rx_byte_flag(uint8_t id) {
    return (UART(id)->IF & UART_IF_RX_BYTE_DONE);
}

/**
 * @brief 获取UART发送字节完成标志
 *
 * @param id uart端口号
 * @retval bool 发送状态:
 *              true:  发送完成
 *              false: 发送未完成
 */
static inline bool __hal_uart_get_tx_byte_done_flag(uint8_t id) {
    return (UART(id)->IF & UART_IF_TX_BYTE_DONE);
}

/**
 * @brief 清除UART接收字节完成标志
 *
 * @param id uart端口号
 */
static inline void __hal_uart_clear_rx_byte_flag(uint8_t id) {
    UART(id)->IC = UART_IC_RX_BYTE_DONE;
}

/**
 * @brief 获取UART接收FIFO空标志
 *
 * @param id uart端口号
 * @retval bool FIFO状态:
 *              true:  FIFO为空
 *              false: FIFO非空
 */
static inline bool __hal_uart_get_rx_fifo_empty_flag(uint8_t id) {
    return (UART(id)->IF & UART_IF_RX_FIFO_EMPTY);
}

/**
 * @brief 检查UART接收FIFO是否为空
 *
 * @param id uart端口号
 * @retval bool FIFO状态:
 *              true:  FIFO为空
 *              false: FIFO非空
 */
static inline bool __hal_uart_is_rx_fifo_empty(uint8_t id) {
    return (UART(id)->ST & UART_ST_RX_FIFO_EMPTY);
}

/**
 * @brief 获取UART波特率计算完成标志
 *
 * @param id uart端口号
 * @retval bool 计算完成状态:
 *              true:  计算完成
 *              false: 计算未完成
 */
static inline bool __hal_uart_get_cal_done_flag(uint8_t id) {
    return (UART(id)->IF & UART_IF_CAL_DONE);
}

/**
 * @brief 清除UART波特率计算完成标志
 *
 * @param id uart端口号
 */
static inline void __hal_uart_clear_cal_done_flag(uint8_t id) {
    UART(id)->IC = UART_IC_CAL_DONE;
}

/**
 * @brief 获取UART中断标志
 *
 * @param id uart端口号
 * @return uint32_t 中断标志值
 */
static inline uint32_t __hal_uart_get_intr_flag(uint8_t id) {
    return UART(id)->IF;
}

/**
 * @brief 清除UART中断标志
 *
 * @param id uart端口号
 * @param intr 需要清除的中断标志
 */
static inline void __hal_uart_clear_intr_flag(uint8_t id, uint32_t intr) {
    UART(id)->IC = intr;
}

/**
 * @brief 检查UART发送传输是否忙
 *
 * @param id uart端口号
 * @retval bool 传输状态:
 *              true:  传输忙
 *              false: 传输空闲
 */
static inline bool __hal_uart_check_tx_transfer_busy(uint8_t id) {
    return UART(id)->ST & UART_ST_TX_BUSY;
}

/**
 * @brief 清除UART缓冲区
 *
 * @param id uart端口号
 */
static inline void __hal_uart_clear_buffer(uint8_t id) {
    UART(id)->CTRL |= UART_CTRL_FIFO_CLEAR;
}

/**
 * @brief 发送一个char数据
 *
 * @param id uart端口号
 * @param c 待发送的数据
 */
void hal_uart_put_char(uint8_t id, char c);

/**
 * @brief 发送一个字符串
 *
 * @param id uart端口号
 * @param s 待发送的字符串指针
 */
void hal_uart_put_string(uint8_t id, char* s);

/**
 * @brief 配置UART是否通过DPDM引脚输入输出
 *
 * @param id      uart端口号
 * @param is_src  true  TX->DP, RX->DM
 *                false TX->DM, RX->DP
 * @param dpdm_en true  UART通过DPDM输入输出
 *                false UART通过GPIO输入输出

 */
void hal_uart_config_dpdm(uint8_t id, bool is_src, bool dpdm_en);

/**
 * @brief 配置UART是否开启波特率自适应功能，需要接收首个字节为0xAA
 *
 * @param id      uart端口号
 * @param calc_en true  打开自适应
 *                false 关闭自适应
 */
void hal_uart_config_bdrate_calc(uint8_t id, bool calc_en);

/**
 * @brief 配置UART发送引脚
 *
 * @param id uart端口号
 * @param pin UART发送引脚选择:
 *            UART_TX_GPIO0: 使用GPIO0作为TX引脚
 *            UART_TX_GPIO2: 使用GPIO2作为TX引脚
 */
void hal_uart_config_tx(uint8_t id, UART_TX_PIN pin);

/**
 * @brief 配置UART接收功能
 *
 * @param id uart端口号
 * @param enable UART接收使能状态:
 *               true: 使能UART接收功能
 *               false: 禁用UART接收功能
 */
void hal_uart_config_rx(uint8_t id, bool enable);

/**
 * @brief 使能UART快速校准模式
 *
 * @param id uart端口号
 * @param enable 快速校准使能状态:
 *               true: 使能快速校准模式
 *               false: 禁用快速校准模式
 */
void hal_uart_enable_fastcal(uint8_t id, bool enable);

/**
 * @brief 配置UART连续发送数据时，每个byte之间的idle间隔，目前支持1.5bit位宽
 *
 * @param id uart端口号
 * @param en 是否打开1.5bit帧间隔
 */
void hal_uart_config_frame_gap(uint8_t id, bool en);

/**
 * @brief 强制等待UART TX FIFO输出完成
 *
 * @param id uart端口号
 */
void hal_uart_wait_tx_empty(uint8_t id);

/**
 * @brief 以指定的波特率打开串口
 *
 * @param id     uart端口号
 * @param bdrate 设定的串口波特率
 */
void hal_uart_open(uint8_t id, uint16_t bdrate);

/**
 * @brief 关闭串口功能
 *
 * @param id uart端口号
 */
void hal_uart_close(uint8_t id);

/**
 * @brief 使能串口中断
 *
 * @param id   uart端口号
 * @param intr 需要使能的中断
 *          UART_IE_CAL_DONE：       波特率自校准计算完成中断
 *          UART_IE_TX_FIFO_EMPTY：  TX FIFO 空中断
 *          UART_IE_TX_FIFO_FULL：   TX FIFO 满中断
 *          UART_IE_TX_BYTE_DONE：   TX 发送字节完成
 *          UART_IE_RX_FIFO_EMPTY：  RX FIFO 空中断
 *          UART_IE_RX_FIFO_FULL：   RX FIFO 满中断
 *          UART_IE_RX_BYTE_DONE：   RX 接收字节完成
 */
void hal_uart_enable_intr(uint8_t id, uint32_t intr);

/**
 * @brief 关闭串口中断
 *
 * @param id   uart端口号
 * @param intr 需要关闭的中断
 *          UART_IE_CAL_DONE：       波特率自校准计算完成中断
 *          UART_IE_TX_FIFO_EMPTY：  TX FIFO 空中断
 *          UART_IE_TX_FIFO_FULL：   TX FIFO 满中断
 *          UART_IE_TX_BYTE_DONE：   TX 发送字节完成
 *          UART_IE_RX_FIFO_EMPTY：  RX FIFO 空中断
 *          UART_IE_RX_FIFO_FULL：   RX FIFO 满中断
 *          UART_IE_RX_BYTE_DONE：   RX 接收字节完成
 */
void hal_uart_disable_intr(uint8_t id, uint32_t intr);

/**
 * @brief 关闭串口rx中断
 *
 * @param id uart端口
 * @param intr 需要关闭的中断
 *          UART_IE_CAL_DONE：       波特率自校准计算完成中断
 *          UART_IE_RX_BYTE_DONE：   RX 接收字节完成
 */
void hal_uart_rx_data_en(uint8_t id, bool en);

/**
 * @brief 检查UART波特率
 *
 * @param id UART通道ID
 * @param cal_baud 计算得到的波特率值
 * @return uint16_t 标准波特率值
 */
uint16_t hal_uart_baudrate_check(uint8_t id, uint16_t cal_baud);

/**
 * @brief 同步发送UART数据(阻塞式)
 *
 * @param id uart端口号
 * @param buffer 待发送数据缓冲区指针
 * @param len 待发送数据长度
 * @param idle 发送字节间的空闲周期数
 */

void hal_uart_send_data_sync(uint8_t id, uint8_t* buffer, uint16_t len, uint16_t idle);

/**
 * @brief 异步发送UART字节(非阻塞式)
 *
 * @param id uart端口号
 * @param data 待发送的字节数据
 */
void hal_uart_send_byte_asyn(uint8_t id, uint8_t data);

/**
 * @brief 注册UART中断回调函数
 *
 * @param id uart端口号
 * @param cb UART中断回调函数指针
 */
void hal_uart_register_callback(uint8_t id, pFuncId cb);

#endif
