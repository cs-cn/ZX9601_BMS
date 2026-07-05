#ifndef __SC2016_AFCP_H__
#define __SC2016_AFCP_H__

#include "types.h"
#include "sc2016_d_registers.h"

#define AFCP_NUM             (2)

#define AFCP_IF_TRANS_DONE   BIT(0)  /**< TRANS_DONE interrupt flag */
#define AFCP_IF_RX_PKT       BIT(1)  /**< RX_PKT_DONE interrupt flag */
#define AFCP_IF_RX_FULL      BIT(2)  /**< RX_FIFO_FULL interrupt flag */
#define AFCP_IF_TX_EMPTY     BIT(3)  /**< TX_FIFO_EMPTY interrupt flag */
#define AFCP_IF_RX_RESET     BIT(4)  /**< RX_RESET_DONE interrupt flag */
#define AFCP_IF_RX_PING      BIT(5)  /**< RX_PING_DONE interrupt flag */
#define AFCP_IF_WDT          BIT(6)  /**< WDT interrupt flag */
#define AFCP_IF_TX_PKT       BIT(7)  /**< TX_PKT_DONE interrupt flag */
#define AFCP_IF_TX_PING      BIT(8)  /**< TX_PING_DONE interrupt flag */
#define AFCP_IF_SYNC_SEQ_DET BIT(11) /**< SYNC_SEQ_DET interrupt flag */

#define AFCP_RX_FIFO_TH      (5)
#define AFCP_TX_FIFO_TH      (5)

bool __hal_afcp_get_enable(uint8_t id);

uint8_t __hal_afcp_get_rx_fifo_cnt(uint8_t id);

uint8_t __hal_afcp_get_rx_data(uint8_t id);

void __hal_afcp_set_tx_data(uint8_t id, uint8_t data);

bool __hal_afcp_rx_par_err(uint8_t id);

bool __hal_afcp_rx_crc_err(uint8_t id);

uint32_t __hal_afcp_get_status(uint8_t id);

void __hal_afcp_send_reset(uint8_t id);

void __hal_afcp_soft_reset(uint8_t id);

uint32_t __hal_afcp_get_intr_flag(uint8_t id);

void __hal_afcp_clear_intr_flag(uint8_t id, uint32_t flag);

// COMMON
void hal_afcp_send_data             (uint8_t id, uint8_t *data, uint8_t length, bool crc_en);
void hal_afcp_deinit                (uint8_t id);

// OUT
void hal_afcp_out_init              (uint8_t id);

// IN
void hal_afcp_in_init               (uint8_t id);

#endif
