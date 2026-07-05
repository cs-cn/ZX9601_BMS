#ifndef __UFCS_FOR_HUAWEI_H__
#define __UFCS_FOR_HUAWEI_H__

#include "adapter_antifake.h"

enum ufcs_verder_id {
    UFCS_VENDER_NULL = 0,
    UFCS_VENDER_GET_ID = 1,
    UFCS_VENDER_SCP_B_POWER = 2,
    UFCS_VENDER_EXPAND_CURRENT = 3,
    UFCS_VENDER_POWER_REDISTRIBUTE = 4,
    UFCS_VENDER_GET_SN_SEQUENCE = 6,
    UFCS_VENDER_GET_ELECTRIC = 7,
    UFCS_VENDER_MAX,
};

//vender msg
struct ufcs_vender_msg {
    uint16_t src_id:13;//低位,厂家自定义消息编号,参考ufcs_verder_id
    uint16_t msg_type:3;//高位，ctrl ? data
};

// 厂家自定义功率曲线
struct ufcs_vender_power_curve {
    uint64_t curve_min_curr : 8;
    uint64_t curve_max_curr : 16;
    uint64_t curve_min_vol  : 16;
    uint64_t curve_max_vol  : 16;
    uint64_t curve_index    : 4;
    uint64_t curve_mode     : 4;
};

struct ufcs_vender_msg_resp {
    struct ufcs_vender_msg vdm;
    union {
        uint16_t dev_id;// UFCS_VENDER_GET_ID
        struct ufcs_vender_power_curve curve;// UFCS_VENDER_SCP_B_POWER
        uint8_t electric;// UFCS_VENDER_GET_ELECTRIC
    };  
};

#endif
