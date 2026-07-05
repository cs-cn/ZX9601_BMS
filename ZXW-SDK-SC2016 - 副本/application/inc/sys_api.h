#ifndef __SYS_API_H__
#define __SYS_API_H__

#include "types.h"

enum sys_info_event {
    SYS_DPDM_EVENT_SET_DPDM_STATE,
    SYS_DPDM_EVENT_SET_APPLE_STATE,
    SYS_DPDM_EVENT_SET_VBUS_IBUS,
    SYS_DPDM_EVENT_SET_VBUS,
    SYS_DPDM_EVENT_SET_IBUS,
    SYS_DPDM_EVENT_SET_MOS,
    SYS_DPDM_EVENT_SET_PD_DIS,
    SYS_DPDM_EVENT_SET_PD_CV_UPDATE,
};

enum sys_info_get {
    SYS_INFO_VPWR,
    SYS_INFO_IBUS,
    SYS_INFO_VMON,
    SYS_INFO_IMON,
    SYS_INFO_ILIMIT,
    SYS_INFO_MOS,
    SYS_INFO_PD_DIS,
    SYS_INFO_CC_CV_STATE,
    SYS_INFO_PORT_TEMP, //端口温度
    SYS_INFO_TEMP_INNER, //内部温度
    SYS_INFO_BATTERY, //电池温度
    SYS_INFO_ADJUST_READY,//作为src时候sink申请的电压电流参数是否调整完成,作为回复ps-ready的判断条件
};

#if 1
// typec notify system interface events
enum sys_typec_notify {
    SYS_TYPEC_EVENT_ATTACH  = 1,
    SYS_TYPEC_EVENT_DETACH  = 2,
    SYS_TYPEC_EVENT_DISCHARGE  = 3,
    SYS_TYPEC_EVENT_CC_STATUS  = 4,
    SYS_TYPEC_EVENT_CONTROL_NGATE  = 5,
    SYS_TYPEC_EVENT_CONTROL_BMC_PIN  = 6,
};

// pd notify system interface events
enum sys_pd_event_notify {
    SYS_PD_EVENT_ACTIVE = 10,
    SYS_PD_EVENT_SOFTRESET,
    SYS_PD_EVENT_HARDRESET,
    SYS_PD_EVENT_DATA_ROLE,
    SYS_PD_EVENT_REQ_PDO_TYPE,
    SYS_PD_EVENT_NOTICE_PD_CONFIRM,
    SYS_PD_EVENT_DISCHARGE,
    SYS_PD_EVENT_SET_REQ_POS,
    SYS_PD_EVENT_SET_VBUS_IBUS,
    SYS_PD_EVENT_RECOVER_VSAFE5V,
    SYS_PD_EVENT_CONTROL_NGATE,
    SYS_PD_EVENT_RECEIVED_SOURCE_CAP,
    SYS_PD_EVENT_REPORT_PDO,
    SYS_PD_EVENT_XIAOMI_VERIFY,
    SYS_PD_EVENT_CABLE_INFO,
    SYS_PD_EVENT_SNK_CAPS,
    SYS_PD_EVENT_SNK_CAPS_EXT,
    SYS_PD_EVENT_SNK_BATTERY_CAP,
    SYS_PD_EVENT_SNK_BATTERY_STATUS,
    SYS_PD_EVENT_SNK_EPR_ALIVE,
};
#endif


struct sys_power_s {
    uint16_t ibus;
    uint16_t vbus;
};

//CC\CV的状态
enum sys_cc_cv_state {
    SYS_CC_CV_STATE_NULL,
    SYS_CC_CV_STATE_CC,
    SYS_CC_CV_STATE_CV,
};

enum sys_adjust_ready {
    SYS_ADJUST_NOT_READY,
    SYS_ADJUST_READY,
};

union sys_api_data {
    struct sys_power_s power;
    uint8_t dpdm_state;
    uint16_t vbus;
    uint16_t ibus;
    uint8_t mos_en;
    bool pd_dis;
    enum sys_cc_cv_state cc_cv;
    enum sys_adjust_ready adjust_ready;
    uint16_t temperature;
    uint32_t reserve;
};

bool sys_api_dpdm_event_notify(uint8_t dpdm_id,enum sys_info_event type,uint32_t value);
void sys_api_typec_event_notify(uint8_t typec_id,uint8_t type,uint32_t value);
void sys_api_pd_event_notify(uint8_t typec_id,uint8_t type,uint32_t value);
uint32_t sys_api_get_info(uint8_t dpdm_id,enum sys_info_get type);


#endif
