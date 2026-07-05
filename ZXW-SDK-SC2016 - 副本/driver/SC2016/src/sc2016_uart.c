#include "sc2016.h"
#include "sc2016_driver.h"

#ifdef DRIVER_UART_EN

pFuncId uart_cb[UART_NUM] = {0};

/**
 * @brief 发送一个char数据
 *
 * @param id uart端口
 * @param c 待发送的数据
 */
void hal_uart_put_char(uint8_t id, char c) {
    UART_TypeDef* uart = UART(id);
    while (uart->ST & UART_ST_TX_FIFO_FULL)
            ;
    uart->SBUF = c;
}

/**
 * @brief 发送一个字符串
 *
 * @param id uart端口
 * @param s 待发送的字符串指针
 */
void hal_uart_put_string(uint8_t id, char* s) {
    while (*s != '\0') {
        hal_uart_put_char(id, *s++);
    }
}

/**
 * @brief 配置UART是否通过DPDM引脚输入输出
 *
 * @param id uart端口
 * @param is_src  true  TX->DP, RX->DM
 *                false TX->DM, RX->DP
 * @param dpdm_en true  UART通过DPDM输入输出
 *                false UART通过GPIO输入输出
 */
void hal_uart_config_dpdm(uint8_t id,bool is_src, bool dpdm_en) {
    UART_TypeDef* uart = UART(id);
    if (dpdm_en) {
        uart->CTRL |= (UART_CTRL_DPDM_EN | (is_src ? (UART_CTRL_ROLE) : 0));
    } else {
        uart->CTRL &= ~(UART_CTRL_DPDM_EN | (is_src ? (UART_CTRL_ROLE) : 0));
    }
}

/**
 * @brief 配置UART是否开启波特率自适应功能，需要接收首个字节为0xAA
 *
 * @param id uart端口
 * @param calc_en true  打开自适应
 *                false 关闭自适应
 */
void hal_uart_config_bdrate_calc(uint8_t id, bool calc_en) {
    UART_TypeDef* uart = UART(id);
    if (calc_en) {
        uart->CTRL |= (UART_CTRL_CAL_EN | UART_CTRL_RX_BAUDRATE_SEL);
    } else {
        uart->CTRL &= ~(UART_CTRL_CAL_EN | UART_CTRL_RX_BAUDRATE_SEL);
    }
}

/**
 * @brief
 *
 * @param id uart端口
 * @param pin uart输出pin
 */
void hal_uart_config_tx(uint8_t id, UART_TX_PIN pin) {
    UART_TypeDef* uart = UART(id);
    uart->CTRL |= UART_CTRL_TX_IO_EN;
    (UART_TX_GPIO2 == pin) ? (uart->CTRL |= UART_CTRL_TX_IO_SEL) : (uart->CTRL &= ~UART_CTRL_TX_IO_SEL);
}

/**
 * @brief
 *
 * @param id uart端口
 * @param enable
 */
void hal_uart_config_rx(uint8_t id, bool enable) {
    UART_TypeDef* uart = UART(id);
    if (enable) {
        uart->CTRL |= UART_CTRL_RX_IO_EN;
    } else {
        uart->CTRL &= ~UART_CTRL_RX_IO_EN;
    }
}

/**
 * @brief
 *
 * @param id uart端口
 * @param en
 */
void hal_uart_enable_fastcal(uint8_t id, bool en) {
    (en) ? (UART(id)->CTRL |= UART_CTRL_FAST_CAL_MODE) : (UART(id)->CTRL &= ~UART_CTRL_FAST_CAL_MODE);
}

/**
 * @brief
 *
 * @param id uart端口
 * @param TO
 */
void hal_uart_set_baudrate_timeout(uint8_t id, UART_BAUDRATE_TO tmo) {
    (tmo == UART_BAUDRATE_TO_200US) ? (UART(id)->CTRL |= UART_CTRL_BAUDARATE_TIMEOUT_SET)
                                    : (UART(id)->CTRL &= ~UART_CTRL_BAUDARATE_TIMEOUT_SET);
}

/**
 * @brief 配置UART连续发送数据时，每个byte之间的idle间隔，目前支持1.5bit位宽
 *
 * @param en 是否打开1.5bit帧间隔
 */
void hal_uart_config_frame_gap(uint8_t id, bool en) {
    (en) ? (UART(id)->CTRL |= UART_CTRL_STOP_BIT_1p5) : (UART(id)->CTRL &= ~UART_CTRL_STOP_BIT_1p5);
}

/**
 * @brief 等待uart tx fifo输出完成
 *
 * @param id uart端口
 */
void hal_uart_wait_tx_empty(uint8_t id) {
    UART_TypeDef* uart = UART(id);
    while (!(uart->ST & UART_ST_TX_FIFO_EMPTY)) {
    }
    udelay(50);
}

/**
 * @brief 以指定的波特率打开串口
 *
 * @param id uart端口
 * @param bdrate 设定的串口波特率
 */
void hal_uart_open(uint8_t id, uint16_t bdrate) {
    UART_TypeDef* uart = UART(id);
    hal_pmu_set_clock((PMU_CLOCK)(UART0_CLK + id), ENABLE);
    uart->CTRL = UART_CTRL_EN | bdrate;
    uart->IE = 0;
    uart->IC = uart->IF;
    // uart_config_tx(UART_TX_P0);
    // uart_config_rx(UART_RX_NULL);
}

/**
 * @brief 关闭串口功能
 *
 * @param id uart端口
 */
void hal_uart_close(uint8_t id) {
    UART_TypeDef* uart = UART(id);
    uart->CTRL = 0;
    uart->IE = 0;
    uart->IC = uart->IF;
    hal_pmu_set_clock((PMU_CLOCK)(UART0_CLK + id), DISABLE);
    NVIC_DisableIRQ((IRQn_Type)(UART0_IRQn + id));
}

/**
 * @brief 使能串口中断
 *
 * @param id uart端口
 * @param intr 需要使能的中断
 *          UART_IE_CAL_DONE：       波特率自校准计算完成中断
 *          UART_IE_TX_FIFO_EMPTY：  TX FIFO 空中断
 *          UART_IE_TX_FIFO_FULL：   TX FIFO 满中断
 *          UART_IE_TX_BYTE_DONE：   TX 发送字节完成
 *          UART_IE_RX_FIFO_EMPTY：  RX FIFO 空中断
 *          UART_IE_RX_FIFO_FULL：   RX FIFO 满中断
 *          UART_IE_RX_BYTE_DONE：   RX 接收字节完成
 */
void hal_uart_enable_intr(uint8_t id, uint32_t intr) {
    UART_TypeDef* uart = UART(id);
    uart->CTRL |= UART_CTRL_IE;
    uart->IE |= intr;
    NVIC_SetPriority((IRQn_Type)(UART0_IRQn + id), UART0_IRQ_PRIORITY);
    NVIC_EnableIRQ((IRQn_Type)(UART0_IRQn + id));
}

/**
 * @brief 关闭串口中断
 *
 * @param id uart端口
 * @param intr 需要关闭的中断
 *          UART_IE_CAL_DONE：       波特率自校准计算完成中断
 *          UART_IE_TX_FIFO_EMPTY：  TX FIFO 空中断
 *          UART_IE_TX_FIFO_FULL：   TX FIFO 满中断
 *          UART_IE_TX_BYTE_DONE：   TX 发送字节完成
 *          UART_IE_RX_FIFO_EMPTY：  RX FIFO 空中断
 *          UART_IE_RX_FIFO_FULL：   RX FIFO 满中断
 *          UART_IE_RX_BYTE_DONE：   RX 接收字节完成
 */
void hal_uart_disable_intr(uint8_t id, uint32_t intr) {
    UART_TypeDef* uart = UART(id);
    uart->IE &= ~(intr);
    NVIC_DisableIRQ((IRQn_Type)(UART0_IRQn + id));
}

/**
 * @brief 关闭串口rx中断
 *
 * @param id uart端口
 * @param intr 需要关闭的中断
 *          UART_IE_CAL_DONE：       波特率自校准计算完成中断
 *          UART_IE_RX_BYTE_DONE：   RX 接收字节完成
 */
void hal_uart_rx_data_en(uint8_t id, bool en) {
    UART_TypeDef* uart = UART(id);
    if(en) {
        uart->IE |= (UART_IE_CAL_DONE | UART_IE_RX_BYTE_DONE);
    } else {
        uart->IE &= ~(UART_IE_CAL_DONE | UART_IE_RX_BYTE_DONE);
    }
}

uint16_t hal_uart_baudrate_check(uint8_t id, uint16_t cal_baud) {
    uint16_t ret_baud;

    if ((UART_115200 * 83 / 100) < cal_baud && cal_baud < (UART_115200 * 59 / 50)) // 115200±17%
        ret_baud = UART_115200;
    else if ((UART_57600 * 41 / 50) < cal_baud && cal_baud < (UART_57600 * 59 / 50)) // 57600±17%
        ret_baud = UART_57600;
    else if ((UART_38400 * 41 / 50) < cal_baud && cal_baud < (UART_38400 * 59 / 50)) // 38400±17%
        ret_baud = UART_38400;
    else
        ret_baud = 0;

    return ret_baud;
}

/**
 * @brief
 *
 * @param id uart端口
 * @param buffer
 * @param len
 * @param idle
 */
void hal_uart_send_data_sync(uint8_t id, uint8_t* buffer, uint16_t len, uint16_t idle) {
    UART_TypeDef* uart = UART(id);
    volatile uint16_t timeout_cnt = 0;

    for (uint16_t i = 0; i < len; i++) {
        timeout_cnt = 0;
        uart->SBUF = buffer[i];
        while (!(uart->IF & UART_IF_TX_BYTE_DONE)) {
            timeout_cnt++;
            if (timeout_cnt > UART_SEND_TIMEOUT)
                break;
        }
        uart->IC = UART_IC_TX_BYTE_DONE;
        for (volatile uint16_t delay = 0; delay < idle; delay++) {
            __NOP();
        }
    }
}

/**
 * @brief
 *
 * @param id
 * @param data
 */
void hal_uart_send_byte_asyn(uint8_t id,uint8_t data) {
    UART_TypeDef* uart = UART(id);
    uart->SBUF = data;
}

/**
 * @brief
 *
 * @param id uart端口
 * @param cb
 */
void hal_uart_register_callback(uint8_t id, pFuncId cb) {
    uart_cb[id] = cb;
}

void UART_IRQHandler(uint8_t id) {
    int_wakeup_flag |= BIT((IRQn_Type)(UART0_IRQn + id));
    if (uart_cb[id]) {
        uart_cb[id](id);
    }
}

ATTRIBUTE_ISR void UART0_IRQHandler(void) {
    UART_IRQHandler(0);
}

ATTRIBUTE_ISR void UART1_IRQHandler(void) {
    UART_IRQHandler(1);
}

ATTRIBUTE_ISR void UART2_IRQHandler(void) {
    UART_IRQHandler(2);
}

#endif
