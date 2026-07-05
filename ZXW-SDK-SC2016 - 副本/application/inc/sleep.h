#ifndef __SLEEP_H__
#define __SLEEP_H__

#include "public.h"

typedef enum {
    SLEEP_CC,          // 0,  0x0001
    SLEEP_CC_EVENT,    // 1,  0x0002
    SLEEP_DPDM0,       // 2,  0x0004
    SLEEP_DPDM1,       // 3,  0x0008
    SLEEP_ADC,         // 4,  0x0010
    SLEEP_PD,          // 5,  0x0020
    SLEEP_PROTECT,     // 6,  0x0040
    SLEEP_TIMER,       // 7,  0x0080
    SLEEP_TYPEC_PORT,  // 8,  0x0100
    SLEEP_USBA_PORT,   // 9,  0x0200
    SLEEP_POWER_CTRL,  // 10, 0x0400
    SLEEP_PID,         // 11, 0x0800
    SLEEP_PD_TIMER,    // 12, 0x1000
    SLEEP_IIC_M,       // 13, 0x2000
    SLEEP_DPDM_TIMER,  // 14, 0x4000
    SLEEP_PMU,         // 15, 0x8000
    SLEEP_UNKNOWN = 31 // 31, 0x80000000
} SLEEP_MODULE;

typedef enum {
    SLEEP_SHIPPNG,
    SLEEP_SUSPEND,
    SLEEP_GREEN,
    SLEEP_SLEEP,
    SLEEP_STANDBY,
    SLEEP_IDLE
} SLEEP_LEVEL;

extern volatile uint32_t sleep_vote;
extern volatile uint32_t sleep_wake_source;
extern volatile bool sleep_enable;

void sleep_add_vote(SLEEP_MODULE module);

void sleep_remove_vote(SLEEP_MODULE module);

/**
 * @brief system enter sleep mode, mcu halt
 *
 * @param level
 *   _SHIPPNG: (<=10uA) MCU Down, Analog module clock down, Keep VMON Insert and AGPIO0 wakeup.
 *   _SUSPEND: (<=30uA) MCU Down, Analog module clock down, Keep DPDM/VMON Insert and AGPIO0 wakeup.
 *   _GREEN  : (<=100uA) Analog module clock change to 32K.
 *   _SLEEP  : (<=500uA) HIRC and all Peripherals clock based on HIRC stop, LIRC works.
 *   _IDLE   : (<=3mA) HIRC works, MCU AHB and APB clock stop, Peripherals controled by PMU->CLK, LIRC works.
 *   _STANDBY: (<=3mA) HIRC works, MCU AHB and APB clock works, Peripherals controled by PMU->CLK, LIRC works.
 */
void sleep_entry(SLEEP_LEVEL level);

void sleep_module(void);

bool sleep_pre_check(void);

void true_low_power_mode_test_green(void);

void sleep_close_clamp(void);

#endif
