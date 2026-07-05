#ifndef __SC2016_PMU_H__
#define __SC2016_PMU_H__

#include "types.h"

#define PMU_WAKE_FLAG_MASK      0x3FFF

typedef enum {
    TIM0_WAKEUP         = 0,
    TIM1_WAKEUP         = 1,
    TIM2_WAKEUP         = 2,
    TPWM_WAKEUP         = 3,
    WDT_WAKEUP          = 4,
    PD0_WAKEUP          = 5,
    PD1_WAKEUP          = 6,
    IIC_S_WAKEUP        = 7,
    PMU_WAKEUP          = 8,
    GPIO0_WAKEUP        = 9,
    GPIO1_WAKEUP        = 10,
    GPIO2_WAKEUP        = 11,
    GPIO3_WAKEUP        = 12,
    GPIO4_WAKEUP        = 13,
    GPIO5_WAKEUP        = 14,
    GPIO6_WAKEUP        = 15,
    GPIO7_WAKEUP        = 16,
    ANA_WAKEUP          = 17,
    DPDM0_WAKEUP        = 18,
    DPDM1_WAKEUP        = 19
} WAKEUP_SRC;

typedef enum {
    TIM0_CLK    = 0,
    TIM1_CLK    = 1,
    TIM2_CLK    = 2,
    TPWM_CLK    = 3,
    WDT_CLK     = 4,
    UART0_CLK   = 5,
    UART1_CLK   = 6,
    UART2_CLK   = 7,
    IIC_M0_CLK  = 8,
    IIC_M1_CLK  = 9,
    PD0_CLK     = 10,
    PD1_CLK     = 11,
    AFCP0_CLK   = 14,
    AFCP1_CLK   = 15,
    PMU_CLK     = 16,
    BIST_CLK    = 17,
    TRIM_CLK    = 18,
    IIC_ML_CLK  = 19
} PMU_CLOCK;

void hal_pmu_init(void);

void hal_pmu_set_wakeup(WAKEUP_SRC module, STATE enable);

void hal_pmu_set_clock(PMU_CLOCK module, STATE enable);

uint32_t hal_pmu_get_wakeup_flag(void);

void hal_pmu_clear_wakeup_flag(void);

#endif
