#ifndef __SC2016_VFCP_H__
#define __SC2016_VFCP_H__

#include "types.h"

#define hal_vfcp_set_tx_highz(id, en)             hal_ufcs_set_tx_highz(id, en)
#define hal_vfcp_get_dp_vth(id)                   hal_ufcs_get_dp_vth(id)
#define hal_vfcp_get_dm_vth(id)                   hal_ufcs_get_dm_vth(id)
#define hal_vfcp_set_rx_timeout(id,timeout)       hal_ufcs_set_rx_timeout(id,timeout)
#define hal_vfcp_get_data_ready_flag(id)          hal_ufcs_get_data_ready_flag(id)
#define hal_vfcp_get_cal_done(id)                 hal_ufcs_get_cal_done(id)
#define hal_vfcp_get_rx_byte(id)                  hal_ufcs_get_rx_byte(id)
#define hal_vfcp_get_flag(id)                     hal_ufcs_get_flag(id)
#define hal_vfcp_clear_flag(id)                   hal_ufcs_clear_flag(id)
#define hal_vfcp_set_baudrate(id, baudrate)       hal_ufcs_set_baudrate(id, baudrate)
#define hal_vfcp_get_cal_bdrate(id)               hal_ufcs_get_cal_bdrate(id)
#define hal_vfcp_get_rx_data(id)                  hal_ufcs_get_rx_data(id)
#define hal_vfcp_send_data(id, buffer, len, idle) hal_ufcs_send_data_sync(id, buffer, len)
#define hal_vfcp_deinit(id)                       hal_ufcs_deinit(id)

/**
 * @brief
 *
 * @param id
 * @param en
 */
void hal_vfcp_cal_en(uint8_t id, bool en);

/**
 * @brief
 *
 * @param id
 */
void hal_vfcp_init(uint8_t id);



#endif
