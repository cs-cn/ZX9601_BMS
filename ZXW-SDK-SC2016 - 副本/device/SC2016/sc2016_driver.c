#include "sc2016.h"
#include "sc2016_driver.h"
#include "config.h"

#define FILTER_EXPONENT 3
/**
 * @brief 加权平均算法
 *  filter the adc sampling jitter
 *  e.g. when = exponent = 3
 *  new = (old * (BIT(3) - 1) + data) >> 3
 */
static inline uint16_t adc_filter(uint16_t old, uint16_t data) {
    return ((old * (BIT(FILTER_EXPONENT) - 1) + data) >> FILTER_EXPONENT);
}

uint16_t adc_sample_result_calc(uint8_t ch, uint16_t code) {
    uint16_t result = 0;

    switch (ch) {
        case ADC_VBAT:
        case ADC_VPWR:
        case ADC_VMONA:
        case ADC_VMONB:
        case ADC_VMONC:
        case ADC_VMOND:
        case ADC_AVDD:
            result = code * RATIO_ADC_TO_VOLTAGE;
            break;
        case ADC_IBAT:
        case ADC_IBUS:
        case ADC_IMONA:
        case ADC_IMONB:
        case ADC_IMONC:
        case ADC_IMOND:
            result = adc_filter(adc_ctrl.value[ch], code * RATIO_ADC_TO_CURRENT);
            break;
        case ADC_CC1A:
        case ADC_CC2A:
        case ADC_CC1B:
        case ADC_CC2B:
        case ADC_DPA:
        case ADC_DMA:
        case ADC_DPB:
        case ADC_DMB:
        case ADC_DPC:
        case ADC_DMC:
        case ADC_DPD:
        case ADC_DMD:
            result = code * RATIO_ADC_TO_VOLTAGE / 5; // 1/2
            break;
        case ADC_AD1:
        case ADC_AD2:
        case ADC_AD3:
        case ADC_AD4:
        case ADC_TJ:
            result = code * RATIO_ADC_TO_VOLTAGE / 10; // 1/1
            break;

        default:
            break;
    }

    return result;
}
