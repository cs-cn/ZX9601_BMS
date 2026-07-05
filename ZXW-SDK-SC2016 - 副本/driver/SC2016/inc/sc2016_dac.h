#ifndef __SC2016_DAC_H__
#define __SC2016_DAC_H__

#include "types.h"

#define DAC_NUM         2
#define VDIN_STEP       10 // mv


typedef enum {
    DAC_VBAT_SEL = 0x0,
    DAC_IBAT_SEL = 0x1,
    DAC_IBUS_SEL = 0x2,
    DAC_VDPM_SEL = 0x3
} DAC_PIN_SEL;

typedef enum {
    DAC_SLEWRATE_VBAT_SEL = 0x1,
    DAC_SLEWRATE_IBAT_SEL = 0x2,
    DAC_SLEWRATE_IBUS_SEL = 0x4,
    DAC_SLEWRATE_VDPM_SEL = 0x8
} DAC_SLEWRATE_PIN_SEL;

void hal_dac_slewrate_conf(uint8_t pin_sel,
                           uint8_t slewrate_sel,
                           STATE   ramp_en);

void hal_dac_set(DAC_PIN_SEL pin_sel, uint16_t dac_code);

// typedef enum {
//     VDAC,
//     IDAC
// } DAC_TYPE;

// typedef enum {
//     STEP_TIME_200US = 0,
//     STEP_TIME_20US
// } DAC_STEP_TIME;

// void hal_dac_enable(uint8_t id, DAC_TYPE tpye, bool en);

// void hal_dac_set_step_time(uint8_t id, DAC_STEP_TIME step_time);

// void hal_dac_set_voltage(uint8_t id, uint16_t mv);

// void hal_dac_init(uint8_t id);

// void hal_dac_close(uint8_t id);

#endif
