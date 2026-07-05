#ifndef __POWER_H__
#define __POWER_H__

#include "public.h"

#define POWER_DIS_VBUSP   1
#define POWER_DIS_VBUSM   2
#define POWER_DIS_ALL     3

typedef enum {
    VOLT_CHANGE_TRIG_INIT = 0,
    VOLT_CHANGE_TRIG_DOWN = 0x01,
    VOLT_CHANGE_TRIG_UP = 0x02,
    VOLT_CHANGE_TRIG_ADJUST_OK = 0x04,
} VOLT_CHANGE_TRIG_E;

typedef struct {
    uint8_t state;
    uint16_t timer;
    uint8_t en;
    uint8_t en_drive;
} STRUCT_DISCHARGE;

typedef struct {
    uint16_t val;
    uint8_t step;
    uint16_t timer;
} CABLE_CURR_ADD_VOLT_E;

typedef struct {
    uint8_t cv_update;
    uint16_t voltage_mv;
    uint16_t current_ma;
    uint8_t response_protocol_type;
    uint16_t voltage_mv_temp;
    uint16_t current_ma_temp;
    uint8_t response_protocol_type_temp;
} STRUCT_POWER_PROTOCOL;

typedef struct {
    uint16_t voltage_mv;
    uint16_t current_ma;
    uint8_t cable_curr_add_volt_need;
} STRUCT_POWER_TARGET;

typedef struct {
    uint16_t voltage_mv;
    uint16_t current_ma;
    uint16_t timer;
    uint16_t vinreg_voltage;
    uint8_t role;
    uint8_t pstop_en;
    uint16_t adc_total_output_curr;
} STRUCT_POWER_DRIVE;

typedef struct {
    // uint8_t role;
    uint8_t sink_port_id;
    uint8_t source_port_id;
    uint8_t port_source_num;
    uint8_t port_sink_trig;

    bool is_in_cc_status;
    uint16_t cc_det_timer;

    union {
        struct {
            uint8_t port0_source : 1;
            uint8_t port1_source : 1;
            uint8_t port2_source : 1;
            uint8_t port3_source : 1;
            uint8_t port0_sink   : 1;
            uint8_t port1_sink   : 1;
            uint8_t port2_sink   : 1;
            uint8_t port3_sink   : 1;
        };
        uint8_t port_status;
    };
} STRUCT_POWER_STATUS;

typedef struct {
    STRUCT_POWER_PROTOCOL protocol;
    STRUCT_POWER_TARGET target;
    STRUCT_POWER_DRIVE drive;
    STRUCT_POWER_STATUS status;
    uint8_t gate;
    uint16_t vbus_adjust_volt;
    STRUCT_DISCHARGE discharge;
    VOLT_CHANGE_TRIG_E voltage_change_trig;
    CABLE_CURR_ADD_VOLT_E cable_curr_add_volt;
    uint8_t vbus_ready_flag;
    uint16_t vbus_ready_timer;

} STRUCT_POWER;

extern STRUCT_POWER power[PORT_NUM];

void power_module(void);
void power_discharge_trig(uint8_t id, uint8_t val);
void power_drive_discharge_ctrl(uint8_t id, uint8_t en);
void power_set_protocol_cv(uint8_t id);
void power_set_target_cv(uint8_t id);
void power_init(void);

#endif
