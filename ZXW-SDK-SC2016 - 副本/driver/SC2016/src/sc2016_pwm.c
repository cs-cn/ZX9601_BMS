#include "sc2016.h"
#include "sc2016_driver.h"

#ifdef DRIVER_PWM_EN


void hal_pwm_enable(bool en) {
    if (en) {
        PWM->CFG |= PWM_CFG_EN;
    } else {
        PWM->CFG &= ~PWM_CFG_EN;
    }
}


void hal_pwm_init(PWM_CLK_SEL clk) {
    hal_pmu_set_clock(TPWM_CLK, ENABLE);
    if (PWM_48MHZ == clk) {
        PWM_CFG_CSRC_SET(PWM_CFG_CSRC_HIRC);
    } else {
        PWM_CFG_CSRC_SET(PWM_CFG_CSRC_XTAL);
    }
}

void hal_pwm_ch_config(PWM_PIN_SEL pin, PWM_POLY_SEL poly) {
    NVIC_SetPriority(TPWM_IRQn, TIM0_IRQ_PRIORITY);
    NVIC_EnableIRQ(TPWM_IRQn);
    if (PWM_PIN0 == pin) {
        PWM->CFG |= PWM_CFG_CH0_EN | PWM_CFG_CH0_IO_EN;
        if (PWM_POLY_HIGH == poly) {
            PWM->CFG |= PWM_CFG_CH0_POLY;
        } else {
            PWM->CFG &= ~PWM_CFG_CH0_POLY;
        }
    }
    if (PWM_PIN1 == pin) {
        PWM->CFG |= PWM_CFG_CH1_EN | PWM_CFG_CH1_IO_EN;
        if (PWM_POLY_HIGH == poly) {
            PWM->CFG |= PWM_CFG_CH1_POLY;
        } else {
            PWM->CFG &= ~PWM_CFG_CH1_POLY;
        }
    }
}

void hal_pwm_ch_disable(PWM_PIN_SEL pin) {
    if (PWM_PIN0 == pin) {
        PWM->CFG &= ~(PWM_CFG_CH0_EN | PWM_CFG_CH0_IO_EN);
    }
    if (PWM_PIN1 == pin) {
        PWM->CFG &= ~ (PWM_CFG_CH1_EN | PWM_CFG_CH1_IO_EN);
    }
}

void hal_pwm_set_period(PWM_PIN_SEL pin, uint16_t period, uint16_t rise_point, uint16_t fall_point) {
    PWM->PERIOD = period;
    if (PWM_PIN0 == pin) {
        PWM->CH0_RISE = rise_point;
        PWM->CH0_FALL = fall_point;
    }
    if (PWM_PIN1 == pin) {
        PWM->CH1_RISE = rise_point;
        PWM->CH1_FALL = fall_point;
    }
    if (PWM_PIN_ALL == pin) {
        PWM->CH0_RISE = rise_point;
        PWM->CH0_FALL = fall_point;
        PWM->CH1_RISE = rise_point;
        PWM->CH1_FALL = fall_point;
    }
    __hal_pwm_refresh();
}

void hal_pwm_dither_enable(STATE state) {
    (state == ENABLE) ? (PWM->CTRL |= PWM_CTRL_DITHER_EN) : (PWM->CTRL &= ~PWM_CTRL_DITHER_EN);
}

void hal_pwm_dither_set(PWM_DITHER_VALUE_SEL value, PWM_DITHER_PERIOD_SEL period, uint8_t cnt) {
    switch (value)
    {
    case PWM_DITHER_VALUE0:
        PWM->DITHER_VALUE0 = (PWM->DITHER_VALUE0 & ~(0x3F << (2 * period))) | (BF(cnt, 6, 8 * period));
        break;
    case PWM_DITHER_VALUE1:
        PWM->DITHER_VALUE1 = (PWM->DITHER_VALUE1 & ~(0x3F << (2 * period))) | (BF(cnt, 6, 8 * period));
        break;
    case PWM_DITHER_VALUE2:
        PWM->DITHER_VALUE2 = (PWM->DITHER_VALUE2 & ~(0x3F << (2 * period))) | (BF(cnt, 6, 8 * period));
        break;
    case PWM_DITHER_VALUE3:
        PWM->DITHER_VALUE3 = (PWM->DITHER_VALUE3 & ~(0x3F << (2 * period))) | (BF(cnt, 6, 8 * period));
        break;
    default:
        break;
    }
}

void hal_pwm_fsk_mode_config(PWM_CYCLE_SEL cycle) {
    PWM->CTRL |= PWM_CTRL_FSK_MODE_EN;
    PWM_CTRL_CYCLE_SET(cycle << 10);
}

void hal_pwm_interrupt_enable(STATE state) {
    if (state) {
        PWM->IE |= PWM_IE_VAL;
    } else {
        PWM->IE &= ~PWM_IE_VAL;
    }
}

uint16_t hal_pwm_period_get(void) {
    return (uint16_t)PWM->PERIOD;
}



#endif
