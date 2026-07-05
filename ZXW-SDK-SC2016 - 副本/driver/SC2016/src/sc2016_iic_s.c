#include "sc2016_driver.h"

#ifdef DRIVER_IIC_S_EN

#define SRAM_BASIC_ADDRESS  0x20000000UL
#define SRAM_LENGTH         0x2000UL
#define IIC_S_TEST_ADDR     0x38

void hal_iic_s_init(IIC_S_MODE iic_s_mode, uint32_t addr) {
    if (IIC_S_AMBA == iic_s_mode) {
        IIC_S->DEV = IIC_S_TEST_ADDR;
    } else if (IIC_S_SRAM == iic_s_mode) {
        IIC_S->DEV = addr;
    }
}

void hal_iic_s_deinit(void) {
    IIC_S->IE &= ~IIC_S_IE_DEV_MATCH_IE;
    NVIC_DisableIRQ(IIC_S_IRQn);
}

void hal_iic_enable_intr(bool en, uint32_t intr) {
    if (en) {
        IIC_S->IE |= intr;
        NVIC_EnableIRQ(IIC_S_IRQn);
        NVIC_SetPriority(IIC_S_IRQn, IIC_S_IRQ_PRIORITY);
    } else {
        IIC_S->IE &= ~intr;
        NVIC_DisableIRQ(IIC_S_IRQn);
    }
}

bool hal_iic_s_set_sram_addr(uint32_t* addr, uint32_t length) {
    if (addr == NULL || ((uint32_t)addr < SRAM_BASIC_ADDRESS) ||
        ((uint32_t)addr + length > SRAM_BASIC_ADDRESS + SRAM_LENGTH)) {
        return false;
    }
    IIC_S_ACCESS_ACCESS_BADDR_SET(IIC_S_ACCESS_ACCESS_BADDR((uint32_t)addr - SRAM_BASIC_ADDRESS));
    IIC_S_ACCESS_ACCESS_LENGTH_SET(IIC_S_ACCESS_ACCESS_LENGTH(length));
    return true;
}

ATTRIBUTE_ISR void IIC_S_IRQHandler(void) {
    __hal_iic_s_clr_intr_flag();
}

#endif
