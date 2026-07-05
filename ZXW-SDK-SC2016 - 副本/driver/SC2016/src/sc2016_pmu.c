#include "sc2016.h"
#include "sc2016_driver.h"

#ifdef DRIVER_PMU_EN

void hal_pmu_init(void) {
    PMU->WAKEUP = PMU_WAKEUP_TIM0_EN;
}

void hal_pmu_set_wakeup(WAKEUP_SRC module, STATE enable) {
    if (enable) {
        PMU->WAKEUP |= (1 << module);
    } else {
        PMU->WAKEUP &= ~(1 << module);
    }
}

void hal_pmu_set_clock(PMU_CLOCK module, STATE enable) {
    if (enable) {
        PMU->CLK |= (1 << module);
    } else {
        PMU->CLK &= ~(1 << module);
    }
}

uint32_t hal_pmu_get_wakeup_flag(void) {
    return PMU->WAKE_FLAG;
}

void hal_pmu_clear_wakeup_flag(void) {
    PMU->CTRL |= PMU_CTRL_WAKEUP_FLAG_CLR;
}

#endif
