#ifndef __TYPES_DPDM_H__
#define __TYPES_DPDM_H__

#include "types.h"

enum dpdm_int_type {
    DPDM_UNKNOWN    = 0x00,
    DPDM_DP_TMO     = 0x01,
    DPDM_QC3_INC    = 0x02,
    DPDM_QC3_DEC    = 0x03,
    DPDM_QC2_CHANGE = 0x04,
    DPDM_WIC        = 0x05,
    DPDM_INT_NUM
};

enum dpdm_in_protocol_en {
    DPDM_QC2        = BIT(0),
    DPDM_QC3        = BIT(1),
    DPDM_AFC        = BIT(2),
    DPDM_FCP        = BIT(3),
    DPDM_SCP        = BIT(4),
    DPDM_VOOC       = BIT(5),
    DPDM_UFCS       = BIT(6),
    DPDM_VFCP       = BIT(7),
    DPDM_XIAOMI     = BIT(8),
    DPDM_APPLE      = BIT(9),
    DPDM_BC12       = BIT(10),
    DPDM_ALL        = 0x3FF
};

enum dpdm_port_role {
    DPDM_ROLE_OUT   = 1,
    DPDM_ROLE_IN    = 2,
};

enum dpdm_out_state {
    OUT_DISABLE     = 0,
    OUT_APPLE       = 1,
    OUT_SDP         = 2,
    OUT_CDP         = 3,
    OUT_DCP         = 4,
    OUT_HVDCP       = 5,
    OUT_HVDCP1MS    = 6,
    OUT_QC2_5V      = 7,
    OUT_QC2_9V      = 8,
    OUT_QC2_12V     = 9,
    OUT_QC2_20V     = 10,
    OUT_QC3         = 11,
    OUT_AFC         = 12,
    OUT_FCP         = 13,
    OUT_SCP         = 14,
    OUT_VOOC        = 15,
    OUT_UART        = 16,
    OUT_UFCS        = 17,
    OUT_VFCP        = 18,
    OUT_TFCP_B      = 19,
    OUT_TFCP_DE     = 20
};

enum dpdm_in_state {
    IN_STANDBY      = 0,
    IN_APPLESAMSUNG = 1,
    IN_SDP_DET      = 2,
    IN_PRIM_DET     = 3,
    IN_OTH_BC_DONE  = 4,
    IN_BC_DONE      = 5,
    IN_SDP          = 6,
    IN_INTERVAL     = 7,
    IN_SEC_DET      = 8,
    IN_CDP          = 9,
    IN_DCP          = 10,
    IN_UFCS_DET     = 11,
    IN_DM_LOW       = 12,
    IN_HVDCP        = 13,
    IN_OTH_HVDCP    = 14,
    IN_HVDONE       = 15,
    IN_TRY_QC       = 16,
    IN_QC2_5V       = 17,
    IN_QC2_9V       = 18,
    IN_QC2_12V      = 19,
    IN_QC2_20V      = 20,
    IN_QC3          = 21,
    IN_QC3_INC      = 22,
    IN_QC3_DEC      = 23,
    IN_AFC          = 24,
    IN_FCP          = 25,
    IN_SCP          = 26,
    IN_VOOC         = 27,
    IN_UFCS         = 28,
    IN_VFCP         = 29,
    IN_TFCP         = 30
};

#endif
