#ifndef __SC2016_CC_H__
#define __SC2016_CC_H__

#include "types_cc.h"

#define CC_NUM           (2)

#define CC_IF_CC1_CHANGE ACC_IF_CC1_CHANGE /**< CC1 CHANGE interrupt flag */
#define CC_IF_CC2_CHANGE ACC_IF_CC2_CHANGE /**< CC2 CHANGE interrupt flag */

typedef enum {
    CCVTVNone = 0x00,
    CCVTH0p2 = 0x01,
    CCVTH0p4 = 0x02,
    CCVTH0p6 = 0x04,
    CCVTH0p8 = 0x08,
    CCVTH1p2 = 0x10,
    CCVTH1p6 = 0x20,
    CCVTH2p6 = 0x40
} CCVconnTh;

enum {
    RD_WITH_OTHER = BIT(0),
    RD_WITH_80UA = BIT(1),
    RD_WITH_180UA = BIT(2),
    RD_WITH_330UA = BIT(3),
    RP_WITH_OTHER = BIT(4),
    RP_WITH_RA = BIT(5),
    RP_WITH_RD = BIT(6),
};

enum cc_volt {
    VOLT_ZERO,
    OVER_TH0P2,
    OVER_TH0P4,
    OVER_TH0P66,
    OVER_TH0P8,
    OVER_TH1P23,
    OVER_TH1P6,
    OVER_TH2P6,
};

/**
 * @brief
 *
 * @param id
 * @param en
 */
// void __hal_cc_comp_enable(uint8_t id, bool en);

/**
 * @brief
 *
 * @param id
 * @param cc1
 * @param cc2
 */
void hal_cc_get_cmp_vol(uint8_t id, enum cc_volt *cc1, enum cc_volt *cc2);

/**
 * @brief
 *
 * @param id
 * @param cmp_st
 * @param cc1
 * @param cc2
 */
void hal_cc_cmp_to_connect_state(uint8_t id, uint16_t cmp_st, enum cc_state *cc1, enum cc_state *cc2);

/**
 * @brief
 *
 * @param id
 * @param en
 * @param intr
 */
void __hal_cc_enable_intr(uint8_t id, bool en, uint32_t intr);

/**
 * @brief
 *
 * @param id
 * @return uint8_t
 */
uint8_t __hal_cc_get_cmp_vth(uint8_t id);

/**
 * @brief
 *
 * @param id
 * @return uint16_t
 */
uint16_t __hal_cc_get_cmp_status(uint8_t id);

/**
 * @brief
 *
 * @param id
 * @return uint32_t
 */
uint32_t __hal_cc_get_intr_flag(uint8_t id);

/**
 * @brief
 *
 * @param id
 * @param flag
 */
void __hal_cc_clear_intr_flag(uint8_t id, uint32_t flag);

/**
 * @brief
 *
 * @param id
 * @param pin
 */
void hal_cc_turn_on_vconn(uint8_t id, enum bmc_pin pin);

/**
 * @brief
 *
 * @param id
 */
void hal_cc_turn_off_vconn(uint8_t id);

/**
 * @brief
 *
 * @param id
 * @param en
 * @param pin
 */
void hal_cc_vconn_discharge(uint8_t id, bool en, enum bmc_pin pin);

/**
 * @brief
 *
 * @param id
 * @param type
 */
void hal_cc_set_rp(uint8_t id, enum cc_rp type);
enum cc_rp get_rp_lvl(uint8_t conf_l);
/**
 * @brief
 *
 * @param id
 * @param pin
 */
void hal_cc_set_rd(uint8_t id, enum bmc_pin pin);

/**
 * @brief
 *
 * @param id
 * @param type
 */
void hal_cc_start_drp_toggle(uint8_t id, enum cc_rp type);

/**
 * @brief
 *
 * @param id
 * @param period
 * @param duty
 */
void hal_cc_set_drp_toggle_duty(uint8_t id, enum cc_tg_prd period, enum cc_tg_duty duty);

/**
 * @brief
 *
 * @param id
 * @param type
 */
void hal_cc_set_drp_toggle_from_rp(uint8_t id, enum cc_rp type);

/**
 * @brief
 *
 * @param id
 * @param type
 */
void hal_cc_set_drp_toggle_from_rd(uint8_t id, enum cc_rp type);

/**
 * @brief
 *
 * @param id
 * @return uint16_t
 */
// uint16_t hal_cc_get_cmp_status(uint8_t id);

/**
 * @brief
 *
 * @param id
 * @param type
 */
// void hal_cc_set_cmp_vth(uint8_t id, enum cc_rp type);

/**
 * @brief
 *
 * @param id
 * @param status
 */
// void hal_cc_set_cmp_status(uint8_t id, uint16_t status);

/**
 * @brief
 *
 * @param id
 * @param cc_st
 * @return enum bmc_pin
 */
// enum bmc_pin hal_cc_get_pin_rp_attached(uint8_t id, enum cc_state *cc_st);

/**
 * @brief
 *
 * @param id
 * @param cc_st
 * @return enum bmc_pin
 */
// enum bmc_pin hal_cc_get_pin_both_rp_attached(uint8_t id, enum cc_state *cc_st);

/**
 * @brief
 *
 * @param id
 * @param type
 * @return enum bmc_pin
 */
enum bmc_pin hal_cc_get_pin_rd_attached(uint8_t id, enum cc_rp type);

/**
 * @brief
 *
 * @param id
 * @param type
 * @return enum bmc_pin
 */
enum bmc_pin hal_cc_get_pin_ra_attached(uint8_t id, enum cc_rp type);

/**
 * @brief
 *
 * @param id
 * @param bmc_pin
 * @param type
 * @return bool
 */
bool hal_cc_detect_pin_detached(uint8_t id, enum bmc_pin bmc_pin, enum cc_rp type);

/**
 * @brief
 *
 * @param id
 * @param pin
 */
void hal_cc_set_pin_attach(uint8_t id, enum bmc_pin pin);

/**
 * @brief
 *
 * @param id
 * @param cc1
 * @param cc2
 */
void hal_cc_get_cc_state(uint8_t id, enum cc_state *cc1, enum cc_state *cc2);

/**
 * @brief
 *
 * @param id
 * @param type
 */
void hal_cc_set_rp_lvl(uint8_t id, enum cc_rp type);

/**
 * @brief
 *
 * @param id
 */
void hal_cc_init(uint8_t id);

/**
 * @brief
 *
 * @param id
 */
void hal_cc_conf_suspend(uint8_t id);

/**
 * @brief
 *
 * @param id
 */
void hal_cc_conf_resume(uint8_t id);

/**
 * @brief
 *
 * @param id
 */
void hal_cc_deinit(uint8_t id);

/**
 * @brief
 *
 * @param id
 */
void hal_cc_dead_deinit(uint8_t id);

/**
 * @brief
 *
 * @param id
 * @param conf
 */
void hal_cc_toggle_sleep(uint8_t id, uint8_t conf);

#endif
