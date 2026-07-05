#ifndef __SC2016_ISR_H__
#define __SC2016_ISR_H__

#include "sc2016.h"

#define TIM0_IRQ_PRIORITY       3
#define TPWM_IRQ_PRIORITY       2
#define WDT_IRQ_PRIORITY        3
#define UART0_IRQ_PRIORITY      2
// #define ADC_IRQ_PRIORITY        3
#define IIC_M0_IRQ_PRIORITY     2
#define IIC_ML_IRQ_PRIORITY     0
#define PD0_IRQ_PRIORITY        2
#define AFCP0_IRQ_PRIORITY      2
#define IIC_S_IRQ_PRIORITY      2
#define FLASH_IRQ_PRIORITY      2
#define ANA_IRQ_PRIORITY        2
#define DPDM0_IRQ_PRIORITY      2
#define DUMMY0_IRQ_PRIORITY     2
#define PENDSV_IRQ_PRIORITY     1

#define SYSTICK32_INTERVAL(tick)  \
    ({                            \
        uint32_t a = tick;        \
        uint32_t b = systick_1ms; \
        uint32_t ret = (b) - (a); \
        ret;                      \
    })
#define SYSTICK32_SYNC(tick) (tick = systick_1ms)
#define SYSTICK16_INTERVAL(tick)  \
    ({                            \
        uint16_t a = tick;        \
        uint16_t b = systick_1ms; \
        uint16_t ret = (b) - (a); \
        ret;                      \
    })
#define SYSTICK16_SYNC(tick) (tick = systick_1ms)

#define CALL_PENDSV   (SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk)
#define PENDSV_STATUS (SCB->ICSR & SCB_ICSR_PENDSVSET_Msk)

struct systick_cb_block {
    pFunc cb;
    struct systick_cb_block *next;
};

extern volatile uint32_t systick_1ms;
extern volatile uint32_t int_wakeup_flag;

/**
 * @brief
 *
 * @param cb_blk
 */
void systick_callback_register(struct systick_cb_block* cb_blk);

/**
 * @brief
 *
 * @param cb_blk
 */
void systick_callback_unregister(struct systick_cb_block* cb_blk);

#endif
