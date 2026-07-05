#ifndef __SC2016_PROTECT_H__
#define __SC2016_PROTECT_H__

#include "types.h"

typedef enum {
    OVP_6p5V = 0,
    OVP_15V,
    OVP_24V,
    OVP_30V
} PROTECT_VBUS_OVP_TH;

typedef enum {
    SCP_150mV = 0,
    SCP_200mV,
    SCP_250mV,
    SCP_300mV
} PROTECT_VBUS_SCP_TH;

typedef enum {
    VBUS_OVP_DG_8us = 0,
    VBUS_OVP_DG_40us = 1
} PROTECT_OVP_DG_SEL;

typedef enum {
    VBUS_SNS_DIV_1DIV10 = 0,
    VBUS_SNS_DIV_1DIV14P5 = 1
} PROTECT_VBUS_SNS_DIV;

typedef enum {
    PEAK_LOAD_300mV = 0,
    PEAK_LOAD_500mV,
    PEAK_LOAD_600mV,
    PEAK_LOAD_1000mV
} PROTECT_PEAK_LOAD_TH;

typedef enum {
    PROTECT_VCONN_OCP_A = BIT(0),
    PROTECT_VCONN_OCP_B = BIT(1),
    PROTECT_VCONN_OCP_C = BIT(2),
    PROTECT_VCONN_OCP_D = BIT(3),
    PROTECT_SCP_VPWR    = BIT(8),
    PROTECT_OVP_VBAT    = BIT(16),
    PROTECT_SCP_VBAT    = BIT(17),
    PROTECT_SHORT_DET   = BIT(18),
} PROTECT_ST;

void hal_protect_vconn_ocp(uint8_t id, bool en);

void hal_protect_vbus_scp(uint8_t id, uint8_t ndrv_id, bool en);

void hal_protect_vbus_ovp(uint8_t id, uint8_t ndrv_id, bool en);

void hal_protect_vbus_ovp_th_sel(uint8_t id, PROTECT_VBUS_OVP_TH ovp_th);

void hal_protect_vbus_scp_th_sel(uint8_t id, PROTECT_VBUS_SCP_TH scp_th);

void hal_protect_vconn_ocp_ie(uint8_t id, bool en);

void hal_protect_vbus_scp_ie(uint8_t id, bool en);

void hal_protect_vbus_ovp_ie(uint8_t id, bool en);

void hal_protect_intr_en(STATE en);

void hal_protect_peak_load_config(uint8_t              id,
                                  STATE                en,
                                  PROTECT_PEAK_LOAD_TH th);

void hal_protect_vbat_ovp(STATE en);

void hal_protect_vbat_scp(STATE en);

void hal_protect_vbat_ovp_ie(STATE en);

void hal_protect_vbat_scp_ie(STATE en);

void hal_protect_vbat_short_det_ie(STATE en);

void hal_protect_restore_if(uint32_t val);

uint32_t hal_protect_get_st(void);

#endif
