#include "sc2016.h"
#include "sc2016_driver.h"
#include "log.h"

struct systick_cb_block systick_callback;
volatile uint32_t systick_1ms;
volatile uint32_t int_wakeup_flag;

static inline void print_stack(void) {
    uint32_t sp = __get_MSP();
    PRINT((LOG_APP|ERR), "************** Trace **************"NEWLINE);
    for (uint8_t i = 0; i < 20; i++) {
        PRINT((LOG_APP|ERR), "[0x%08X] -> [0x%08X]"NEWLINE, sp+i*4, *(uint32_t*)(sp+i*4));
    }
}

static inline void panic(void) {
    PRINT((LOG_APP|ERR), "************** Panic **************"NEWLINE);
    while (1) {}
}

ATTRIBUTE_ISR void SysTick_Handler(void) {
    systick_1ms += 1;
    struct systick_cb_block* p = &systick_callback;
    while (p->next && p->next->cb) {
        p = p->next;
        p->cb();
    }
}

/* Internal Interrupts */
ATTRIBUTE_ISR void NMI_Handler(void) {}

ATTRIBUTE_ISR void SVC_Handler(void) {}

// ATTRIBUTE_ISR void PendSV_Handler(void) {}

ATTRIBUTE_ISR void HardFault_Handler(void) {
    print_stack();
    panic();
}

ATTRIBUTE_ISR void FLASH_Handler(void) {
    PRINT((LOG_APP|ERR), "FLASH_IF:%08X"NEWLINE, hal_flash_get_intr_flag());
}

void systick_callback_register(struct systick_cb_block* cb_blk) {
    struct systick_cb_block* p = &systick_callback;
    while (p->next) {
        if (p->next->cb == cb_blk->cb) {
            break;
        }
        p = p->next;
    }
    // PRINT((LOG_APP|INFO), "0x%08X REG"NEWLINE, cb_blk);
    p->next = cb_blk;
}

void systick_callback_unregister(struct systick_cb_block* cb_blk) {
    struct systick_cb_block* p = &systick_callback;
    while (p->next) {
        if (p->next->cb == cb_blk->cb) {
            // PRINT((LOG_APP|INFO), "0x%08X UNREG"NEWLINE, cb_blk);
            p->next->cb = NULL;
            p->next = p->next->next;
            break;
        }
        p = p->next;
    }
}
