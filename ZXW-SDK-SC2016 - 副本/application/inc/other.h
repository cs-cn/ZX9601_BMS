#ifndef __OTHER_H
#define __OTHER_H

#include "public.h"
#if defined(SC2006)
#define ADC_CHANNEL_EN_APP      (BIT(ADC_VBAT) | BIT(ADC_VCSP1) | BIT(ADC_VMONA) | BIT(ADC_CSNS1)\
                              | BIT(ADC_VCSP2) | BIT(ADC_VMONB) | BIT(ADC_CSNS2)\
                              | BIT(ADC_VMONC) | BIT(ADC_LCSNS2)\
                              | BIT(ADC_DPA) | BIT(ADC_DMA)\
                              | BIT(ADC_DPB) | BIT(ADC_DMB)\
                              | BIT(ADC_DPC) | BIT(ADC_DMC)\
                              | BIT(ADC_AD1) | BIT(ADC_AD2)\
                            )
#endif

#include "public.h"
#if defined(SC2016)
#define ADC_CHANNEL_EN_APP      (BIT(ADC_VBAT) | BIT(ADC_IBAT) | BIT(ADC_VPWR) | BIT(ADC_IBUS)  \
                              | BIT(ADC_VMONA) | BIT(ADC_IMONA)\
                              | BIT(ADC_VMONB) | BIT(ADC_IMONB)\
                              | BIT(ADC_VMONC) | BIT(ADC_IMONC)\
                              | BIT(ADC_VMOND) | BIT(ADC_IMOND)\
                              | BIT(ADC_DPA) | BIT(ADC_DMA)\
                              | BIT(ADC_DPB) | BIT(ADC_DMB)\
                              | BIT(ADC_DPC) | BIT(ADC_DMC)\
                              | BIT(ADC_DPD) | BIT(ADC_DMD)\
                              | BIT(ADC_AD1) | BIT(ADC_AD2)\
                            )
#endif
                            

typedef struct {
    uint16_t* imon_ma; // 端口采样电流指向ADC模块的指针
    uint16_t* vmon_mv; // 端口采样电压指向ADC模块的指针（Mos前）
    uint16_t* vpwr_mv; // 端口采样电压指向ADC模块的指针（Mos后）
    uint16_t imon_ma_smooth;
    uint16_t imon_ma_offset;
} STRUCT_ADCVAL_PORT;

typedef struct {
    uint16_t* volt_dp;
    uint16_t* volt_dm;
} STRUCT_ADCVAL_DPDM;

typedef struct {
    uint16_t* battery_voltage;
    uint16_t* battery_current;
    uint16_t* ibus_current;
    uint16_t port3_current;
    STRUCT_ADCVAL_PORT port[4];
    STRUCT_ADCVAL_DPDM dpdm[4];
    uint8_t update_finished;
} STRUCT_ADCVAL;
extern STRUCT_ADCVAL adcval;

typedef struct {
    uint8_t state;
    uint16_t timer;
    uint8_t count;
} STRUCT_PROGRAM;
extern STRUCT_PROGRAM program;

void public_limit_max_min_val(uint16_t* val, uint16_t max, uint16_t min);
void function_loop(void (*p_func)(uint8_t), uint8_t count, uint8_t* en);
void smooth_unit(uint16_t var_real, uint16_t* var_smooth, uint8_t base);

bool systick_timeout_32(uint32_t* p, uint32_t ms);
bool systick_state_keep_32(uint8_t state, uint32_t* pc, uint32_t ms);
void hal_gpio_output_toggle_count(uint32_t pin, uint8_t count);
bool systick_delay(uint16_t ms);
uint32_t systick_get_count(void);
void chip_hardware_init(void);
void debug_print(void);
uint16_t adc_sample_result_calc_app(uint8_t ch, uint16_t code);
uint8_t mos_get_offset(void);
void adc_loop_ctrl(void);
void other_module(void);
void reg_safe_ctrl(void);
void sc201x_ibus_limit_calibrate(void);

#endif  
