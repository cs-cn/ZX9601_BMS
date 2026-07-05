#include "sc2016.h"
#include "sc2016_driver.h"

#ifdef DRIVER_WDT_EN

#define ULOCK     0x5F4E585F // '_NX_'
#define RESET_CNT 0x5F53435F // '_SC_'

// unlock只解锁CTRL和CNT的操作，当完成一次操作后会重新锁住
static inline void _hal_wdt_unlock(void) {
    WDT->UNLOCK = ULOCK;
}

void hal_wdt_enable(uint16_t time_ms, WDT_MODE mode) {
    hal_pmu_set_clock(WDT_CLK, ENABLE);
    WDT->INIT = time_ms;
    if (WDT_RST == mode) {
        _hal_wdt_unlock();
        WDT->CTRL |= WDT_CTRL_RSTB_EN;
    }
    _hal_wdt_unlock();
    WDT->CTRL |= (WDT_CTRL_EN | WDT_CTRL_IE);
    NVIC_EnableIRQ(WDT_IRQn);
    NVIC_SetPriority(WDT_IRQn, WDT_IRQ_PRIORITY);
}

void hal_wdt_disable(void) {
    _hal_wdt_unlock();
    WDT->CTRL &= ~((WDT_CTRL_EN) | (WDT_CTRL_RSTB_EN));
    hal_pmu_set_clock(WDT_CLK, DISABLE);
    NVIC_DisableIRQ(WDT_IRQn);
}

void hal_wdt_kick(void) {
    _hal_wdt_unlock();
    WDT->CNT = RESET_CNT;
    WDT->CTRL &= ~WDT_CTRL_IF;
}

ATTRIBUTE_ISR void WDT_IRQHandler(void) {
    int_wakeup_flag |= BIT(WDT_IRQn);
    // WDT->CTRL &= ~WDT_CTRL_IF;
}

#endif
