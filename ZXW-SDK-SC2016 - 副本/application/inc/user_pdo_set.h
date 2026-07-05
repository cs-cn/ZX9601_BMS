#ifndef __PDO_SET_H
#define __PDO_SET_H

#include "public.h"

typedef enum
{
    PD,QC2, QC3, AFC, FCP, SCP, VOOC, UFCS, APPLE, XIAOMI, BC12, HVDCP
} FastChargeProtocol;

typedef enum
{
    TYPEC, AFC_12V, FCP_12V
} FeatureType;

typedef enum
{
    DEF_MODE,
    APPLE_SELECT,
    QC2_MAX_VOLT,
    SCP_MAX_VOLT,
    DEF_5V_CURR,
    DPDM_MAX_CURR,
    QC3_MIN_VOLT,
    QC3_MAX_VOLT,
    DPDM_MAX_WATT,
    QC3_MAX_WATT
} ParamType;


void port_fast_charging_ctrl(uint8_t ch_id, uint8_t enable);
void power_limit_pdo_set(uint8_t id, uint8_t power);
void set_pd_standard_parameters(uint8_t ch_id, uint8_t voltage, uint16_t current_ma,uint8_t enable);
void set_pd_pps_parameters(uint8_t ch_id, uint8_t pps_id, uint16_t min_voltage_mv, uint16_t max_voltage_mv, uint16_t current_ma,uint8_t enable);
void set_fastcharge_protocol_enable(uint8_t ch_id, FastChargeProtocol protocol, uint8_t enable);
void set_dpdm_feature_enable(uint8_t ch_id, FeatureType feature, uint8_t enable);
void set_dpdm_parameters(uint8_t ch_id, ParamType param_type, uint16_t value);
void set_qc2_current(uint8_t ch_id, uint8_t voltage, uint16_t current_ma);
void set_dpdm_phy_path(uint8_t path_id, uint8_t enable);
void port_fast_charging_ctrl(uint8_t ch_id, uint8_t enable);
void set_ufcs_parameters(uint8_t ch_id,uint8_t pdo_id,uint16_t min_voltage_mv,uint16_t max_voltage_mv,uint16_t min_current_ma,uint16_t max_current_ma,uint8_t enable);
void print_fast_charging_state(void);
void set_pd_avs_parameters(uint8_t id,uint8_t avs_id,uint16_t vol_5_15_cur,uint16_t vol_15_20_cur,uint8_t enable); 

#endif
