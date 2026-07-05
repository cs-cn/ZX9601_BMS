#ifndef __SC2016_DRIVER_H__
#define __SC2016_DRIVER_H__

#include "sc2016_adc.h"
#include "sc2016_adie.h"
#include "sc2016_analog.h"
#include "sc2016_asys.h"
#include "sc2016_chrg.h"
#include "sc2016_flash.h"
#include "sc2016_gpio.h"
#include "sc2016_gpioa.h"
#include "sc2016_indect.h"
#include "sc2016_isr.h"
#include "sc2016_iic_m.h"
#include "sc2016_iic_ml.h"
#include "sc2016_iic_s.h"
#include "sc2016_pmu.h"
#include "sc2016_pwm.h"
#include "sc2016_protect.h"
#include "sc2016_timer.h"
#include "sc2016_uart.h"
#include "sc2016_wdt.h"

#include "sc2016_cc.h"
#include "sc2016_pd.h"
#include "sc2016_dpdm.h"
#include "sc2016_afcp.h"
#include "sc2016_ufcs.h"
#include "sc2016_vooc.h"
// #include "sc2016_tfcp.h"
// #include "sc2016_vfcp.h"

#include "sc2016_ate.h"
// #include "sc2016_sys.h"

// DRIVER CONFIG, 未使用的DRIVER, 关闭对应宏可节省ROM空间
#define DRIVER_ADIE_EN
#define DRIVER_ADC_EN
#define DRIVER_ANALOG_EN
#define DRIVER_CHRG_EN
#define DRIVER_GPIO_EN
#define DRIVER_GPIOA_EN
#define DRIVER_IIC_M_EN
#define DRIVER_IIC_ML_EN
#define DRIVER_IIC_S_EN
#define DRIVER_PMU_EN
#define DRIVER_TIMER_EN
#define DRIVER_PWM_EN
#define DRIVER_UART_EN
#define DRIVER_WDT_EN
#define DRIVER_FLASH_EN
#define DRIVER_CC_EN
#define DRIVER_PD_EN
#define DRIVER_DPDM_EN
#define DRIVER_AFCP_EN
#define DRIVER_UFCS_EN
#define DRIVER_VOOC_EN
#define DRIVER_VFCP_EN
#define DRIVER_INDET_EN

/**
 * @brief ADC通道采样值计算处理
 *
 * @param ch
 * @param code
 * @return uint16_t
 */
uint16_t adc_sample_result_calc(uint8_t ch, uint16_t code);

#endif
