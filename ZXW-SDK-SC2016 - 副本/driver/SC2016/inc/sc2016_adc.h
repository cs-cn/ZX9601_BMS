#ifndef __SC2016_ADC_H__
#define __SC2016_ADC_H__

#include "types.h"

#define ADC_CHANNEL_EN      ( BIT(ADC_VBAT) | BIT(ADC_VPWR) | BIT(ADC_IBAT) | BIT(ADC_IBUS) \
                            | BIT(ADC_VMONA) | BIT(ADC_IMONA) | BIT(ADC_DPA) | BIT(ADC_DMA) \
                            | BIT(ADC_VMONB) | BIT(ADC_IMONB) | BIT(ADC_DPB) | BIT(ADC_DMB) \
                            | BIT(ADC_VMONC) | BIT(ADC_IMONC) | BIT(ADC_DPC) | BIT(ADC_DMC) \
                            | BIT(ADC_VMOND) | BIT(ADC_IMOND) | BIT(ADC_DPD) | BIT(ADC_DMD) \
                            )

#define ADC_DUTY            4   // unit:ms adc sampling all selected channels duty
#define ADC_CSNS_OFFSET_MAX 100 // ADC_CSNS_OFFSET_MAX * RATIO_ADC_TO_CURRENT (ma)

typedef uint16_t (* AdcFunc) (uint8_t ch, uint16_t code);

typedef enum {
    ADC_VBAT = 0,
    ADC_VPWR,
    ADC_VMONA,
    ADC_VMONB,
    ADC_VMONC,
    ADC_VMOND,
    ADC_AVDD,
    ADC_IBAT,
    ADC_IBUS,
    ADC_IMONA,
    ADC_IMONB,
    ADC_IMONC,
    ADC_IMOND,
    ADC_CC1A,
    ADC_CC2A,
    ADC_CC1B,
    ADC_CC2B,
    ADC_DPA,
    ADC_DMA,
    ADC_DPB,
    ADC_DMB,
    ADC_DPC,
    ADC_DMC,
    ADC_DPD,
    ADC_DMD,
    ADC_AD1,
    ADC_AD2,
    ADC_AD3,
    ADC_AD4,
    ADC_TJ,
    ADC_CH_MAX
} ADC_CH;

typedef enum {
    FREQ_2P5K = 0,
    FREQ_5K,
    FREQ_10K,
    FREQ_20K
} ADC_FREQ;

typedef enum {
    ADC_VBUSM_SNS0 = 0x01,
    ADC_VBUSM_SNS1 = 0x02,
    ADC_VBUSM_SNS2 = 0x04,
    ADC_VBAT_SNS   = 0x08,
    ADC_VBUSP_SNS0 = 0x10,
    ADC_VBUSP_SNS1 = 0x20
} ADC_SNS_CH;

typedef enum {
    ADC_ONESHOT = 0,
    ADC_CONTINUE = 1
} ADC_MODE;

typedef enum {
    ADC_REF_2p253v = 0,
    ADC_REF_1p024v = 1
} ADC_CSNS_REF;

typedef struct {
    uint32_t ch_selected;       // adc channels which will be enable in the adc loop
    uint16_t tick;              // adc init time tick
    uint16_t duty;              // adc sample duty
    uint16_t value[ADC_CH_MAX]; // adc value cache
    AdcFunc calc_cb;
} ADC_CTRL;

extern ADC_CTRL adc_ctrl;

/**
 * @brief 使能ADC模块
 *
 * @param freq 配置的采样频率:
 *             FREQ_2P5K: 2.5KHz
 *             FREQ_5K: 5KHz
 *             FREQ_10K: 10KHz
 *             FREQ_20K: 20KHz
 * @param ch_set 配置需要采样的所有通道位图,参考枚举ADC_CH
 * @param mode 配置采样模式:
 *             ADC_ONESHOT: 单次采样模式
 *             ADC_CONTINUE: 连续采样模式
 * @param ref 配置参考电压:
 *            ADC_REF_2p253v: 2.253V参考电压
 *            ADC_REF_1p024v: 1.024V参考电压
 */
void hal_adc_init(ADC_FREQ freq, uint32_t ch_set, ADC_MODE mode, ADC_CSNS_REF ref);

/**
 * @brief 关闭ADC模块，并关闭ADC时钟
 *
 */
void hal_adc_deinit(void);

/**
 * @brief 在未关闭ADC时钟的情况下，重新开启一轮ADC采样
 *        并在loop_duty时间内采样所有配置的通道一次
 */
void hal_adc_start(void);

/**
 * @brief 更新ADC采样的所有通道的采样值
 *
 */
void hal_adc_update(void);

/**
 * @brief 停止ADC采样，但不关闭ADC时钟
 *
 */
void hal_adc_stop(void);

/**
 * @brief 使能ADC模块, 并在loop_duty内采样一次所有选择的通道
 *
 * @param loop_dunty 配置采样的所有通道的循环时间(ms)
 */
void hal_adc_loop(uint8_t loop_duty);

/**
 * @brief ADC模块单次采集（阻塞式）
 *
 * @param ch 采样通道
 * @param freq 配置的采样频率:
 *             FREQ_2P5K: 2.5KHz
 *             FREQ_5K: 5KHz
 *             FREQ_10K: 10KHz
 *             FREQ_20K: 20KHz
 * @return uint16_t ADC采集值
 */
uint16_t hal_adc_single_data(ADC_CH ch, ADC_FREQ freq);

/**
 * @brief ADC模块单次采集计算数据（阻塞式）
 *
 * @param ch 采样通道
 * @param freq 配置的采样频率:
 *             FREQ_2P5K: 2.5KHz
 *             FREQ_5K: 5KHz
 *             FREQ_10K: 10KHz
 *             FREQ_20K: 20KHz
 * @return uint16_t ch通道的采样数据
 *         未配置adc_ctrl.calc_cb时，adc_ctrl.value[]中只保存采样值，
 *         配置adc_ctrl.calc_cb后，adc_ctrl.value[]中会保存经过计算的数据
 */
uint16_t hal_adc_single_channel(ADC_CH ch, ADC_FREQ freq);

/**
 * @brief 设置ADC通道采样值的计算公式回调函数
 *
 * @param cb 需要回调的函数，未配置时，adc_ctrl.value[x]中只保存采样值，
 *           配置cb后，adc_ctrl.value[x]中会保存经过计算的数据
 */
void hal_adc_set_code_calc_callback(AdcFunc cb);

/**
 * @brief 获取ADC通道的最新采样结果
 *
 * @param ch 采样通道
 * @return uint16_t 当前ch通道的最新采样结果
 */
uint16_t hal_adc_get_value(ADC_CH ch);

/**
 * @brief 使能sns功能
 *
 * @param en 使能标志:
 *           true: 使能sns功能
 *           false: 禁用sns功能
 * @param ch 采样通道:
 *           ADC_VBUSM_SNS0: VBUSM_SNS0通道
 *           ADC_VBUSM_SNS1: VBUSM_SNS1通道
 *           ADC_VBUSM_SNS2: VBUSM_SNS2通道
 *           ADC_VBAT_SNS: VBAT_SNS通道
 *           ADC_VBUSP_SNS0: VBUSP_SNS0通道
 *           ADC_VBUSP_SNS1: VBUSP_SNS1通道
 */
void hal_adc_sns_en(bool en, ADC_SNS_CH ch);

#endif
