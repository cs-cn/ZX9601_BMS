#ifndef __PROTOCOL_APP_H
#define __PROTOCOL_APP_H

#include "public.h"


#define DPDM_IN_EN_QC20  BIT(0)
#define DPDM_IN_EN_QC30  BIT(1)
#define DPDM_IN_EN_AFC  BIT(2)
#define DPDM_IN_EN_FCP  BIT(3)
#define DPDM_IN_EN_SCP  BIT(4)
#define DPDM_IN_EN_VOOC  BIT(5)
#define DPDM_IN_EN_UFCS  BIT(6)
#define DPDM_IN_EN_APPLE  BIT(7)
#define DPDM_IN_EN_BC12  BIT(10)

#define DEFAULT_PD_RESET_VOLT   5000
#define DEFAULT_PD_RESET_CURR   3000

typedef enum {
    PD_none = 0,
    PD_pd_flag,
    PD_pps_flag,
    PD_voltage_mv,
    PD_current_ma,
    PD_volt_or_curr_update,
    PD_sink_pdo0,
    PD_sink_pdo_count,
    PD_received_source_cap,
    PD_mi_flag,
    PD_req_pdo_type,
    PD_data_role,
    PD_is_pd_en,
    PD_sink_not_suport_dr_swap,

    TYPEC_role,
    TYPEC_gate,
    TYPEC_set_role,
} PROTOCOL_PD_E;

typedef enum {
    PROTOCOL_NONE,
    PROTOCOL_SRC_PD,
    PROTOCOL_SRC_PPS,
    PROTOCOL_SRC_UFCS,
    PROTOCOL_SRC_DCP,
    PROTOCOL_SRC_APPLE,
    PROTOCOL_SRC_HVDCP,
    PROTOCOL_SRC_AFC,
    PROTOCOL_SRC_FCP,
    PROTOCOL_SRC_SCP,
    PROTOCOL_SRC_XM,
    PROTOCOL_SRC_VOOC,
    PROTOCOL_SRC_VFCP,
    PROTOCOL_SRC_DETECTING,
    PROTOCOL_SINK_PD,
    PROTOCOL_SINK_PPS,
    PROTOCOL_SINK_UFCS,
    PROTOCOL_SINK_DCP,
    PROTOCOL_SINK_APPLE,
    PROTOCOL_SINK_HVDCP,
    PROTOCOL_SINK_AFC,
    PROTOCOL_SINK_FCP,
    PROTOCOL_SINK_SCP,
    PROTOCOL_SINK_XM,
    PROTOCOL_SINK_VOOC,
    PROTOCOL_SINK_VFCP,
    PROTOCOL_SINK_DETECTING,
} PROTOCOL_TYPE_ENTERED;

typedef struct {
    // common
    uint8_t pd_support;
    uint8_t data_role;
    // source
    uint8_t req_pos;
    uint8_t xiaomi_verify;
    uint8_t req_pdo_type;
    uint8_t cv_update;
    uint16_t voltage_mv;
    uint16_t current_ma;
    // sink data
    uint8_t recv_src_pdo_count;
    uint8_t recv_source_cap;
    
    //sink info
    uint16_t sink_pid;
    uint16_t sink_vid;
    uint16_t sink_battery_cap;
    uint16_t sink_battery_status;
    uint32_t message_update_flag;
    uint32_t recv_src_pdo[8];

    //cable info
    uint32_t cable_id_header_vdo;
    uint32_t cable_id_header_xid;
    uint32_t cable_product_vdo;
    uint32_t cable_product_type_vdo;

    uint8_t hardreset_softreset_count;
} STRUCT_PROTOCOL_PD_OUT;

typedef struct {
    uint8_t pd_en;
    uint8_t power_swap_role;

    uint8_t pd_en_temp;
} STRUCT_PROTOCOL_PD_SET;

typedef struct {
} STRUCT_PROTOCOL_PD_IN;

typedef struct {
    STRUCT_PROTOCOL_PD_SET set;
    STRUCT_PROTOCOL_PD_OUT out;
    STRUCT_PROTOCOL_PD_IN in;
} STRUCT_PROTOCOL_PD;

typedef struct {
    uint8_t role;
    uint8_t rp;
    uint8_t not_dead_battery;

    uint8_t rp_temp;
    uint8_t role_temp;
} STRUCT_PROTOCOL_TYPEC_SET;

typedef struct {
    uint8_t role;
    uint8_t gate;
    uint8_t cc1_cc2_status;
    uint8_t cc1_cc2_status_steady;
    uint8_t bmc_pin;
} STRUCT_PROTOCOL_TYPEC_OUT;

typedef struct {
} STRUCT_PROTOCOL_TYPEC_IN;

typedef struct {
    STRUCT_PROTOCOL_TYPEC_SET set;
    STRUCT_PROTOCOL_TYPEC_OUT out;
    STRUCT_PROTOCOL_TYPEC_IN in;
} STRUCT_PROTOCOL_TYPEC;

typedef struct {

} STRUCT_PROTOCOL_DPDM_IN;

typedef struct {
    // uint8_t dpdm_en;
    // uint8_t dpdm_dir;
    // uint16_t dpdm_protocol_en;
    // uint8_t dpdm_indet_en;
} STRUCT_PROTOCOL_DPDM_SET;

typedef struct {
    uint8_t state;
    uint8_t apple_mode;
    uint16_t vbus;
    uint16_t ibus;
    uint8_t mos;
    uint8_t pd_dis;
    uint8_t cv_update;
} STRUCT_PROTOCOL_DPDM_OUT;

typedef struct {
    STRUCT_PROTOCOL_DPDM_IN in;
    STRUCT_PROTOCOL_DPDM_SET set;
    STRUCT_PROTOCOL_DPDM_OUT out;
} STRUCT_PROTOCOL_DPDM;

typedef struct {
    STRUCT_PROTOCOL_PD pd[2];
    STRUCT_PROTOCOL_TYPEC typec[3];
    STRUCT_PROTOCOL_DPDM dpdm[PORT_NUM];
} STRUCT_PROTOCOL;
extern STRUCT_PROTOCOL protocol;


void protocol_dead_battery_charge(uint8_t id);
void protocol_run_ctrl(uint8_t id);
void protocol_change_ctrl(uint8_t id);
bool protocol_direct_charge_det(uint8_t id);
void protocol_init(uint8_t id);
void protocol_module(void);
uint8_t protocol_pd_request_pdo(uint8_t id, enum pdo_type pdo_type, uint16_t request_volt, uint16_t request_curr);
uint32_t protocol_pd_out(uint8_t id, uint8_t msg);
void protocol_pd_out_reset(uint8_t id);

extern uint8_t port_dpdm_id[4];
uint32_t protocol_dpdm_out(uint8_t id, uint8_t msg);
void protocol_dpdm_set(uint8_t id, uint8_t msg, uint8_t val);

void protocol_pd_set(uint8_t id, uint8_t msg, uint32_t val);
uint32_t protocol_typec_out(uint8_t id, uint8_t msg);

#endif
