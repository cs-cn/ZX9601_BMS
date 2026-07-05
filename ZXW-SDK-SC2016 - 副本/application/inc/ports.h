#ifndef __PORTS_H__
#define __PORTS_H__

#include "public.h"

#define PORT_OPEN_MAX_VOLT 5700
#define PORT_OPEN_MIN_VOLT 4300

typedef enum {
    PORT_USBA_INIT = 0,
    PORT_USBA_DELAY_CHECK_PLUG_IN,
    PORT_USBA_CHECK_PLUG_IN,
    PORT_USBA_CHECK_SAFE5V,
    PORT_USBA_WORKING,
    PORT_USBA_HICCUP,
} PORT_USBA_E;

typedef enum {
    PORT_TYEPC_INIT = 0,
    PORT_TYEPC_CHECK_PLUG_IN,
    PORT_TYEPC_SOURCE_CHECK_SAFE5V,
    PORT_TYEPC_SOURCE_WORKING,
    PORT_TYPEC_HICCUP,

    PORT_TYEPC_SINK_INIT,
    PORT_TYEPC_SINK_SHAKEHAND_0,
    PORT_TYEPC_SINK_SHAKEHAND_1,
    PORT_TYEPC_SINK_SHAKEHAND_2,
    PORT_TYEPC_SINK_SHAKEHAND_3,
    PORT_TYEPC_SINK_SHAKEHAND_4,
    PORT_TYEPC_SINK_SHAKEHAND_END,
} PORT_TYEPC_E;

typedef enum {
    PORT_MICRO_INIT = 0,
    PORT_MICRO_CHECK_PLUG_IN,
    PORT_MICRO_SHAKEHAND_0,
    PORT_MICRO_SHAKEHAND_END,
} PORT_MICRO_E;

typedef enum {
    PORT_TYEPC_SINK_PROTOCOL_SEL_NONE = 0,
    PORT_TYEPC_SINK_PROTOCOL_SEL_BC12,
    PORT_TYEPC_SINK_PROTOCOL_SEL_UFCS,
    PORT_TYEPC_SINK_PROTOCOL_SEL_HVDCP,
    PORT_TYEPC_SINK_PROTOCOL_SEL_AFCP,
    PORT_TYEPC_SINK_PROTOCOL_SEL_QC20,
    PORT_TYEPC_SINK_PROTOCOL_SEL_QC30,
    PORT_TYEPC_SINK_PROTOCOL_SEL_PD,
    PORT_TYEPC_SINK_PROTOCOL_SEL_PPS,
} PORT_TYEPC_SINK_PROTOCOL_SEL_E;

typedef struct {
    uint8_t state;
    uint16_t timer;
    uint16_t timer2;
    uint16_t voltage;
    uint16_t current;
    uint8_t softreset_and_src_cap;

} STRUCT_PORT_CHANGE_PDO_NO_HICCUP;

//>>>>>>>>>>>>>>>>>>>STRUCT_PORT_OUT START>>>>>>>>>>>>>>>>>>>
typedef struct {
    
    uint8_t dpdm_indet_en;
    uint8_t vbus_indet_en;
    uint8_t protect_flag;
    uint8_t cc_dis;    
    uint8_t dpdm_indet_flag;
    uint8_t vbus_indet_flag;
    uint8_t bypass_state;
    uint8_t bypass_flag;
} STRUCT_PORT_OUT_SRC;
typedef struct {
    uint16_t voltage_mv;
    uint16_t temp_voltage_mv;
    uint16_t temp_current_ma;
    uint16_t temp_watt_mw;
    uint8_t cv_update;
    // uint8_t do_not_pull_curr;
    uint8_t shakehand_done;
    uint8_t non_standard_flag;

    uint8_t type_apple;
    uint8_t type_bc12;
    uint8_t type_hvdcp;

    uint8_t portable_device_flag;

} STRUCT_PORT_OUT_SNK;

typedef struct {
    uint8_t role;
    uint8_t steady_role;
    uint8_t gate; // 端口Mos开关

    uint8_t dpdm_en;
    uint8_t dpdm_dir;
    uint16_t dpdm_protocol_en;
    uint8_t dpdm_rerun;
    STRUCT_PORT_OUT_SNK snk;
    STRUCT_PORT_OUT_SRC src;
} STRUCT_PORT_OUT;
//<<<<<<<<<<<<<<<<<<<STRUCT_PORT_OUT END<<<<<<<<<<<<<<<<<<<

//>>>>>>>>>>>>>>>>>>>STRUCT_PORT_SET START>>>>>>>>>>>>>>>>>>>
typedef struct {
    uint16_t request_voltage_mv;
    uint16_t request_current_ma;
    uint16_t temp_request_voltage_mv;
    uint16_t temp_request_current_ma;
    // uint16_t pd_request_voltage_mv;
    // uint16_t pd_request_current_ma;
    // uint16_t dpdm_request_voltage_mv;
    // uint16_t dpdm_request_current_ma;
} STRUCT_PORT_SET_SNK;

typedef struct {
    // 控制接口变量，需要其他模块操作的
    uint8_t enable;
    uint8_t is_typec; // 0:USBA 1:TYPEC
    uint8_t hiccup_trig;
    uint8_t power_share;
    uint8_t usually_open;
    // uint8_t manual_on;
    // uint8_t manual_off;
} STRUCT_PORT_SET_SRC;

typedef struct {
    STRUCT_PORT_SET_SNK snk;
    STRUCT_PORT_SET_SRC src;
} STRUCT_PORT_SET;
//<<<<<<<<<<<<<<<<<<<STRUCT_PORT_SET END<<<<<<<<<<<<<<<<<<<

typedef struct {
    // 内部变量
    uint8_t state;
    uint16_t timer;
    uint8_t state1;
    uint8_t state2;
    uint16_t timer1;
    uint16_t timer2;
    uint16_t steady_work_timer;
    uint8_t first_poweron;
    uint16_t indet_vmon_offset;
    uint8_t protect_lock;
    uint8_t protect_cnt;
    uint16_t protect_timer;
    uint8_t light_load_flag;
    uint8_t sink_shakehand_count;
} STRUCT_PORT_IN;
typedef struct {
    // uint16_t *imon_ma;       // 端口采样电流指向ADC模块的指针
    // uint16_t *vmon_mv;       // 端口采样电压指向ADC模块的指针（Mos前）
    // uint16_t *vpwr_mv;       // 端口采样电压指向ADC模块的指针（Mos后）

    STRUCT_PORT_IN in;
    STRUCT_PORT_OUT out;
    STRUCT_PORT_SET set;

    STRUCT_PORT_CHANGE_PDO_NO_HICCUP change_pdo_no_hiccup;
} STRUCT_PORT;
extern STRUCT_PORT port[PORT_NUM];

//typedef struct {
//    uint8_t state;
//    uint8_t port_id;
//    uint8_t flag;
//    uint8_t trig;
//    uint8_t eoc_flag;
//    uint16_t eoc_timer;
//    uint8_t pre_eoc_flag;
//    uint16_t pre_eoc_timer;
//    uint32_t plug_in_systick;
//} STRUCT_MULTI_PORT_CHARGE;

//typedef struct {
//    uint8_t state;
//    uint8_t flag;
//    uint8_t num;
//    uint8_t num_rise_trig;
//    uint8_t ports_status;
//    uint32_t plug_in_systick;
//    uint8_t indet_flags;
//} STRUCT_MULTI_PORT_DISCHARGE;

//typedef struct {
//    uint8_t lock_source_trig;
//} STRUCT_MULTI_PORT_SELF_PLUG;

//typedef struct {
//    STRUCT_MULTI_PORT_CHARGE charge;
//    STRUCT_MULTI_PORT_DISCHARGE discharge;
//    STRUCT_MULTI_PORT_SELF_PLUG self_plug;
//} STRUCT_MULTI_PORT;
//extern STRUCT_MULTI_PORT multi_port;

void port_init(void);
void port_module(void);

bool port_power_share_get(uint8_t id);
void port_ibus_smooth_det(uint8_t id);
void port_change_pdo_no_hiccup_ctrl(uint8_t id);

void port_charge_request_volt_ctrl(uint8_t id);
void port_charge_non_standard_det(uint8_t id);

#endif
