#ifndef __SC2016_INDECT_H__
#define __SC2016_INDECT_H__

#include "types.h"

#define INDECT_NUM 4

typedef enum {
    INDECT_REF_0p25 = 0x00,
    INDECT_REF_0p45 = 0x01,
    INDECT_REF_0p65 = 0x02,
    INDECT_REF_0p85 = 0x03
} INDECT_REF_SEL;

typedef enum {
    INDECT_CUR_4uA = 0x00,
    INDECT_CUR_8uA = 0x01
} INDECT_CUR_SEL;

typedef enum {
    INDECT_CSP1 = 0x01,
    INDECT_CSP2 = 0x02,
    INDECT_CSP_ALL = 0x03
} INDECT_CSP_SEL;

typedef enum {
    INDECT_INIT_STATE = 0x01,
    INDECT_VH_STATE = 0x02,
    INDECT_VM_STATE = 0x03,
    INDECT_VL_STATE = 0x04
} INDECT_STATE;

void hal_indect_vbusm_init(uint8_t        id,
                     INDECT_REF_SEL ref,
                     INDECT_CUR_SEL cur_sel,
                     STATE          en);

void hal_indect_vbusm_enable(uint8_t id, STATE en);

void hal_indect_vbusp_init(INDECT_CSP_SEL csp_sel, STATE en);

void hal_indect_vbusp_pu_en(INDECT_CSP_SEL csp_sel, STATE en);

void hal_indect_dpdm_init(uint8_t id, STATE en);

void hal_indect_enable_vbus_intr(uint8_t id, STATE en);

void hal_indect_enable_dpdm_intr(uint8_t id, STATE en);

void hal_indect_cur_sel(INDECT_CUR_SEL cur_sel);

void hal_indect_vbus_ref_sel(uint8_t id, INDECT_REF_SEL ref);

void hal_indect_vbusm_vh(uint8_t id, STATE en);

uint8_t hal_indect_get_st(void);

void hal_indect_state_machine(uint8_t id);

void hal_indect_vbusp_pu(STATE en);

#endif
