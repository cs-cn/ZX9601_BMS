#ifndef __SC8815_H__
#define __SC8815_H__

#include "types.h"

#define SC8815_ADDR         (0x74)

#define SC8815_DEFAULT_VBUS (5000)
#define SC8815_DEFAULT_IBUS (3000)

#define SC8815_EN_REG       (0x01)
#define SC8815_VBUS_REG     (0x21)
#define SC8815_MFR_CTRL1    (0xD0)
#define SC8815_IBUS_REG     (0xD1)
#define SC8815_MFR_CTRL2    (0xD2)
#define SC8815_CC_DIVIDE    (50)

typedef bool (*iic_transfer)(uint8_t* write, uint8_t w_len, uint8_t* read, uint8_t r_len);

struct sc8815 {
    uint16_t vbus_set;
    uint16_t ibus_set;
    uint16_t vpwr_mv;
    uint16_t csns_ma;
    iic_transfer iic;
    bool inited;
};

extern struct sc8815 sc8815;

void sc8815_init(uint16_t vbus_mv, uint16_t ibus_ma, iic_transfer iic_trans);

void sc8815_set_vbus(uint16_t vbus_mv);

void sc8815_set_ibus(uint16_t ibus_ma);

uint16_t sc8815_vbus_read(void);

uint16_t sc8815_ibus_read(void);

#endif
