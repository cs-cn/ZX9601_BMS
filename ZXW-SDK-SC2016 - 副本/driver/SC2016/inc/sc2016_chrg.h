#ifndef __SC2016_CHRG_H__
#define __SC2016_CHRG_H__

#include "types.h"

typedef enum {
    IEOC_IBAT = 0,
    IEOC_IBUS
} CHRG_IEOC_DIR_SEL;

typedef enum {
    CHRG_IBAT = 0,
    CHRG_IBUS
} CHRG_CURRENT_SEL;

typedef enum {
    EOC_ICMP_DISABLE = 0,
    EOC_ICMP_ENABLE
} CHRG_EOC_ICMP_SEL;

typedef enum {
    EOC_VCMP_DISABLE = 0,
    EOC_VCMP_ENABLE
} CHRG_EOC_VCMP_SEL;

typedef enum {
    EOC_TH_100mA = 0,
    EOC_TH_300mA
} CHRG_EOC_TH_SEL;

typedef enum {
    CSNS_PIN0 = 0,
    CSNS_PIN1,
    CSNS_PIN2,
    CSNS_PIN3
} CHRG_CSNS_PIN_SEL;

typedef enum {
    CHRG_BB_PFM = 0,
    CHRG_BB_FPWM
} CHRG_BB_MODE_SEL;

typedef enum {
    CHRG_SWITCHING_240kHz = 0,
    CHRG_SWITCHING_160kHz,
    CHRG_SWITCHING_360kHz
} CHRG_SWITCHING_FREQ_SEL;

typedef enum {
    CHRG_CHRG_MODE = 0,
    CHRG_DISCHRG_MODE
} CHRG_MODE_SEL;

typedef enum {
    CHRG_20X_GAIN = 0,
    CHRG_40X_GAIN
} CHRG_CSNS_GAIN_SEL;

typedef enum {
    CHRG_MULTICELL = 0,
    CHRG_ONECELL
} CHRG_CELL_SEL;

typedef enum {
    CHRG_RES_10mOhm = 0,
    CHRG_RES_5mOhm
} CHRG_SENSE_RES_SEL;

typedef enum {
    CHRG_SW1 = 0,
    CHRG_SW2
} CHRG_SW_SEL;

typedef enum {
    CHRG_10uH = 0,
    CHRG_6p8uH,
    CHRG_4p7uH,
    CHRG_2p2uH
} CHRG_ITCC_IND_SEL;

typedef enum {
    CHRG_TCC_150mA = 0,
    CHRG_TCC_300mA
} CHRG_TCC_OPA_SEL;

typedef enum {
    CHRG_ILIMIT_9A = 0,
    CHRG_ILIMIT_20A
} CHRG_ILIMIT_SEL;

typedef enum {
    CHRG_SHORT_DELAY_2us = 0,
    CHRG_SHORT_DELAY_6us,
    CHRG_SHORT_DELAY_20us,
    CHRG_SHORT_DELAY_90us
} CHRG_SHORT_DELAY_SEL;

typedef enum {
    CHRG_DEAD_TIME_12ns = 0,
    CHRG_DEAD_TIME_21ns,
    CHRG_DEAD_TIME_30ns,
    CHRG_DEAD_TIME_39ns,
    CHRG_DEAD_TIME_47ns,
    CHRG_DEAD_TIME_55ns,
    CHRG_DEAD_TIME_64ns,
    CHRG_DEAD_TIME_73ns
} CHRG_DEAD_TIME_SEL;

typedef enum {
    DAC_VBAT = 0x1,
    DAC_IBAT = 0x2,
    DAC_IBUS = 0x4,
    DAC_VDPM = 0x8
} CHRG_DAC_SEL;

typedef enum {
    DAC_SLEWRATE_200US = 0, // 200us/LSB
    DAC_SLEWRATE_40US,      // 40us/LSB
} CHRG_DAC_SLEWRATE_SEL;

typedef enum {
    CHRG_SYS_INIT_ST = 0,
    CHRG_SYS_TRICKLE_ST ,
    CHRG_SYS_PRECHRG_ST ,
    CHRG_SYS_CC_ST ,
    CHRG_SYS_CV_ST ,
    CHRG_SYS_EOC_ST ,
    CHRG_SYS_RECHRG_ST ,
    CHRG_SYS_ERROR_ST ,
    CHRG_SYS_TIMEOUT_ST
} CHRG_SYS_ST;

typedef enum {
    DISCHRG_SYS_INIT_ST = 0,
    DISCHRG_SYS_TRICKLE_ST,
    DISCHRG_SYS_PRECHRG_ST,
    DISCHRG_SYS_CC_ST,
    DISCHRG_SYS_CV_ST,
    DISCHRG_SYS_EOC_ST,
    DISCHRG_SYS_RECHRG_ST,
    DISCHRG_SYS_ERROR_ST,
    DISCHRG_SYS_VBAT_H_ST,
    DISCHRG_SYS_VBAT_L_ST
} DISCHRG_SYS_ST;

typedef enum {
    CHRG_ST_VBAT_VTERM      = 0x01,
    CHRG_ST_VBAT_ITERM      = 0x02,
    CHRG_ST_SOFT_START_DONE = 0x04,
    CHRG_ST_ILMT            = 0x08,
    CHRG_ST_ALL             = 0x0f
} CHRG_ST;

typedef enum {
    // CONF0
    CHRG_CELL_NUM,
    CHRG_IBUS_GAIN,
    CHRG_IBAT_GAIN,
    CHRG_OTG,
    CHRG_DCDC_EN,
    // CONF1
    CHRG_BB_MODE,
    CHRG_SW_FREQ,
    CHRG_PSTOP,
    CHRG_OPT_BB,
    CHRG_OPT_ILIMT,
    // CONF2
    CHRG_OPT_SW1,
    CHRG_OPT_SW2,
    CHRG_IBUS_RSENSE,
    CHRG_IBAT_RSENSE,
    // CONF4
    CHRG_IEOC_DIR,
    CHRG_VINDPM_LOOP,
    CHRG_IBUS_LOOP,
    CHRG_IBAT_LOOP,
    CHRG_OPT_TCC,//VBAT小于3V时，是否打开150mA充电
    CHRG_VBAT_IEOC_EN,
    CHRG_IEOC,
    CHRG_OPT_VBAT_VTERM,
    // CONF5
    CHRG_CSNS_VBUSM,
    // CONF6
    CHRG_SHT_DLY,
    CHRG_SHT_DET,
    // CONF7
    CHRG_OPT_TDH_SW1,//对应的死区时间是HD1
    CHRG_OPT_TDL_SW1,//对应的死区时间是LD1
    // CONF8
    CHRG_OPT_TDH_SW2,//对应的死区时间是HD2
    CHRG_OPT_TDL_SW2,//对应的死区时间是LD2
    // CONF9
    CHRG_OPT_TRIK_OCC,
    CHRG_VIN_OK,
    CHRG_ITCC_IND,
    CHRG_TCC_OP3A,
    CHRG_PARAM_MAX
} CHRG_PARAM;


/**
 * @brief
 *
 * @param st
 * @return uint8_t
 */
uint8_t hal_chrg_get_st(CHRG_ST st);

/**
 * @brief
 *
 * @param ramp_en
 */
void hal_chrg_dac_ramp(bool ramp_en);

/**
 * @brief
 *
 * @param dac_sel
 * @param slewrate_sel
 */
void hal_chrg_dac_slewrate(uint8_t dac_sel, uint8_t slewrate_sel);

void hal_chrg_set_vout(uint16_t vout);
void hal_chrg_set_ibat(uint16_t ibat);
void hal_chrg_set_ibus(uint16_t ibus);
void hal_chrg_set_vinreg(uint16_t vinreg);
bool hal_chrg_set_param(uint8_t type, uint8_t value);
void hal_chrg_flush_param(void);

#endif
