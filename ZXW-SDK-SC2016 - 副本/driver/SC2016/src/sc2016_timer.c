#include "sc2016.h"
#include "sc2016_driver.h"

#ifdef DRIVER_TIMER_EN

#define TIM_BASE ((uint32_t)TIM0)
#define TIM(id)  ((TIM_TypeDef*)(TIM_BASE + (id) * 0x1000))

pFunc timer_cb[TIM_NUM];

void hal_timer_config(uint8_t id, CLK_SRC clk_src, uint32_t clk_scale, uint32_t ccr) {
    TIM_TypeDef* tim = TIM(id);

    tim->CTRL &= ~TIM_CTRL_EN;

    TIM_CTRL_CLK_SRC_SET(tim, TIM_CTRL_CLK_SRC(clk_src));
    TIM_CTRL_CLK_SCALE_SET(tim, TIM_CTRL_CLK_SCALE(clk_scale));
    tim->CCR0 = ccr;

    udelay(5);
    tim->CTRL &= ~TIM_CTRL_IF;
    tim->CTRL |= TIM_CTRL_EN;
}

void hal_timer_delay(uint8_t id, CLK_MODE timer_mode, uint32_t delay) {
    TIM_TypeDef* tim = TIM(id);

    hal_pmu_set_clock(TIM0_CLK + id, ENABLE);
    if (timer_mode == CLK_MODE_US) {
        hal_timer_config(id, CLK_SRC_12MHz, 11, delay - 1); // step is 1us
    } else {
        hal_timer_config(id, CLK_SRC_375KHz, 14, delay * 25 - 1); // step is 0.04ms
    }
    while (!(tim->CTRL & TIM_CTRL_IF)) {
    }
    tim->CTRL &= ~TIM_CTRL_EN;
    hal_pmu_set_clock(TIM0_CLK + id, DISABLE);
}

void hal_timer_start(uint8_t id, CLK_MODE timer_mode, uint32_t time) {
    TIM_TypeDef* tim = TIM(id);

    hal_pmu_set_clock(TIM0_CLK + id, ENABLE);
    if (timer_mode == CLK_MODE_US) {
        hal_timer_config(id, CLK_SRC_12MHz, 11, time - 1);  // step is 1us
    } else {
        hal_timer_config(id, CLK_SRC_375KHz, 14, time * 25 - 1);  // step is 0.04ms
    }
    tim->CTRL |= TIM_CTRL_IE;
    NVIC_SetPriority(TIM0_IRQn + id, TIM0_IRQ_PRIORITY);
    NVIC_EnableIRQ(TIM0_IRQn + id);
}

void hal_timer_enable_intr(uint8_t id, bool en) {
    (en) ? (TIM(id)->CTRL |= TIM_CTRL_IE) : (TIM(id)->CTRL &= ~TIM_CTRL_IE);
}

void hal_timer_set_reload(uint8_t id, uint32_t time) {
    TIM(id)->CCR0 = time;
}

uint16_t hal_timer_get_count_time(uint8_t id, CLK_MODE timer_mode) {
    TIM_TypeDef* tim = TIM(id);

    // CNT is decrease from CCR0
    return (timer_mode == CLK_MODE_US) ? (tim->CCR0 - tim->CNT) : ((tim->CCR0 - tim->CNT) / 25);
}

void hal_timer_reset_count(uint8_t id) {
    TIM(id)->CCR0 = TIM(id)->CCR0;
}

void hal_timer_capture_config(uint8_t id, bool en, CAP_SEL start, CAP_SEL end, CLK_SRC clk_src) {
    TIM_TypeDef* tim = TIM(id);

    if (!en) {
        tim->CTRL = 0;
        return;
    }

    hal_pmu_set_clock(TIM0_CLK + id, ENABLE);
    tim->CTRL = 0;
    udelay(5);
    switch (clk_src) {
        case CLK_SRC_12MHz:
            tim->CTRL = TIM_CTRL_EN | TIM_CTRL_IE | TIM_CTRL_CAP_MODE | TIM_CTRL_CAP_EN | TIM_CTRL_CLK_SRC_12MHz |
                        TIM_CTRL_CAP_START(start) | TIM_CTRL_CAP_END(end) | TIM_CTRL_CLK_SCALE(11); // step is 1us
            break;
        case CLK_SRC_375KHz:
            tim->CTRL = TIM_CTRL_EN | TIM_CTRL_IE | TIM_CTRL_CAP_MODE | TIM_CTRL_CAP_EN | TIM_CTRL_CLK_SRC_375KHz |
                        TIM_CTRL_CAP_START(start) | TIM_CTRL_CAP_END(end) | TIM_CTRL_CLK_SCALE(14); // step is 0.04ms
        default:
            break;
    }
    NVIC_SetPriority(TIM0_IRQn + id, TIM0_IRQ_PRIORITY);
    NVIC_EnableIRQ(TIM0_IRQn + id);
}

void hal_timer_start_capture(uint8_t id) {
    TIM(id)->CTRL |= TIM_CTRL_CAP_EN;
}

void hal_timer_suspend(uint8_t id) {
    NVIC_DisableIRQ((IRQn_Type)(TIM0_IRQn + id));
}

void hal_timer_resume(uint8_t id) {
    NVIC_EnableIRQ((IRQn_Type)(TIM0_IRQn + id));
}

void hal_timer_stop(uint8_t id) {
    hal_pmu_set_clock(TIM0_CLK + id, DISABLE);
    TIM(id)->CTRL = 0;
    timer_cb[id] = NULL;
    NVIC_DisableIRQ(TIM0_IRQn + id);
}

bool hal_timer_is_enable(uint8_t id) {
    return (TIM(id)->CTRL & TIM_CTRL_EN);
}

void hal_timer_register_callback(uint8_t id, pFunc p_timer_cb) {
    if (id >= TIM_NUM) {
        return;
    }
    timer_cb[id] = p_timer_cb;
}

void TIM_IRQHandler(uint8_t id) {
    if (timer_cb[id]) {
        timer_cb[id]();
    }
    TIM(id)->CTRL &= ~TIM_CTRL_IF;
}

ATTRIBUTE_ISR void TIM0_IRQHandler(void) {
    TIM_IRQHandler(0);
}

ATTRIBUTE_ISR void TIM1_IRQHandler(void) {
    TIM_IRQHandler(1);
}

ATTRIBUTE_ISR void TIM2_IRQHandler(void) {
    TIM_IRQHandler(2);
}

#endif
