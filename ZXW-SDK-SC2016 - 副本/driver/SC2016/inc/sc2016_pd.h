#ifndef __SC2016_PD_H__
#define __SC2016_PD_H__

#include "types_pd.h"

#define PD_NUM        (2)

#define PD_TX_FIFO_TH (7)
#define PD_RX_FIFO_TH (7)

enum cc_pin_path {
    PD_CCB = 0,
    PD_CCC
};

void __hal_pd_cnt_rcr(uint8_t id, uint16_t rcr);

void __hal_pd_cnt_tcr1(uint8_t id, uint16_t tcr1);

void __hal_pd_bmc_set_one_max(uint8_t id, uint8_t one_max);

void __hal_pd_bmc_set_one_min(uint8_t id, uint8_t one_min);

void __hal_pd_bmc_set_half_max(uint8_t id, uint8_t half_max);

void __hal_pd_bmc_set_half_min(uint8_t id, uint8_t half_min);

void __hal_pd_en_sop(uint8_t id, enum sop_sel sel);

void __hal_pd_set_retry_num(uint8_t id, uint32_t num);

void __hal_pd_send_hardreset(uint8_t id);

void __hal_pd_ctrl_en(uint8_t id, bool en);

void __hal_pd_dis_send_bist(uint8_t id);

void __hal_pd_ctrl_clear_rx_wakeup(uint8_t id);

bool __hal_pd_tx_success(uint8_t id, uint32_t pd_if);

bool __hal_pd_rx_success(uint8_t id, uint32_t pd_if);

bool __hal_pd_tx_fail(uint8_t id, uint32_t pd_if);

bool __hal_pd_rx_hardreset(uint8_t id, uint32_t pd_if);

bool __hal_pd_rx_gc_tmo(uint8_t id, uint32_t pd_if);

bool __hal_pd_tx_tmo(uint8_t id, uint32_t pd_if);

bool __hal_pd_rx_fr_swap(uint8_t id);

uint32_t __hal_pd_get_if(uint8_t id, uint32_t val);

void __hal_pd_clear_if(uint8_t id, uint32_t val);

void __hal_pd_write_tx_buf(uint8_t id, uint32_t value);

void __hal_pd_send_str(uint8_t id);

void __hal_pd_send_bist(uint8_t id, bool start);

uint16_t __hal_read_rx_msg_header(uint8_t id, uint32_t msg_header);

uint32_t __hal_pd_read_rx_buf(uint8_t id);

void __hal_pd_en_sop_dbg(uint8_t id, uint8_t enable);

void __hal_pd_clear_tx_buf(uint8_t id);

void __hal_pd_clear_rx_buf(uint8_t id);

void __hal_pd_set_sop_data_role(uint8_t id, bool en);

void __hal_pd_set_sop_power_role(uint8_t id, bool en);

void __hal_pd_set_sopn_data_role(uint8_t id, bool en);

void __hal_pd_set_sopn_power_role(uint8_t id, bool en);

bool __hal_pd_get_cc_idle(uint8_t id);
bool __hal_pd_is_en(uint8_t id);
/**
 * @brief
 *
 * @param msg_header
 * @return uint32_t
 */
uint32_t hal_pd_get_rx_sop_type(uint8_t id, uint32_t msg_header);

/**
 * @brief
 *
 * @return uint32_t
 */
uint32_t hal_pd_get_rx_header(uint8_t id);

/**
 * @brief
 *
 * @return uint32_t
 */
uint32_t hal_pd_get_tx_header(uint8_t id);

/**
 * @brief
 *
 * @param header
 * @param sop
 */
void hal_pd_write_tx_header(uint8_t id, uint32_t header, enum sop_type sop);

/**
 * @brief
 *
 * @param header
 * @param sop
 */
void hal_pd_sel_cc(enum cc_pin_path pin);

/**
 * @brief
 *
 */
void hal_pd_init(uint8_t id);

/**
 * @brief
 *
 */
void hal_pd_deinit(uint8_t id);

#endif
