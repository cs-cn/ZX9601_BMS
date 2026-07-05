#include "sc8815.h"

// #define SC8815_FB_SEL_INT
#define R_UP   100 // kΩ
#define R_DOWN 10  // kΩ
#define EXT_FB ((R_UP + R_DOWN) / R_DOWN)

struct sc8815 sc8815;

void sc8815_init(uint16_t vbus_mv, uint16_t ibus_ma, iic_transfer iic_trans) {
    /**
     * SC8815 Startup
     * ADDR:  CONF:
     * 0x0C   0x27   带载起不来问题,空载电流问题
     * 0x00   0x1F   VBAT set
     * 0x08   0x34   将IBUS_RATIO设为6倍，0x34:6倍  0x38:3倍
     * 0x0A   0x11   0x11: FB_SEL = EXT   0x01: FB_SEL = INT
     * 0x0B   0x00
     * 0x09   0x86   死区时间20ns：0x84  60ns：0x86
     */
    const uint8_t addr[] =   {0x0C, 0x00, 0x08, 0x0A, 0x0B, 0x09};
#ifdef SC8815_FB_SEL_INT
    const uint8_t config[] = {0x27, 0x1F, 0x34, 0x01, 0x00, 0x86};
#else
    const uint8_t config[] = {0x27, 0x1F, 0x34, 0x11, 0x00, 0x86};
#endif
    uint8_t wdata[2];

    if (!iic_trans) {
        return;
    }

    sc8815.inited = true;
    sc8815.iic = iic_trans;
    for (uint8_t i = 0; i < sizeof(addr); i++) {
        wdata[0] = addr[i];
        wdata[1] = config[i];
        sc8815.iic(wdata, 2, NULL, 0);
    }
    sc8815_set_vbus(vbus_mv);
    sc8815_set_ibus(ibus_ma);

    // 采集8815的offset电流
    // 加个循环采10次，取平均，采样函数要改。取最大定到某一个值
    // for (int ioff = 0; ioff < 256; ioff++) {
    //     sc8815.ibus_offset += adc_single_data(ADC_GPIO0, 0, FREQ_25K);
    // }
    // sc8815.ibus_offset = MIN(sc8815.ibus_offset >> 8, 60);
}

void sc8815_set_vbus(uint16_t vbus) {
    uint8_t wdata[3];

    if (!sc8815.inited) {
        return;
    }

    if (vbus >= 3300 && sc8815.vbus_set != vbus) {
        sc8815.vbus_set = vbus;
#ifdef SC8815_FB_SEL_INT // FB_SEL = INT
        vbus = vbus / 25 - 1;
        vbus = (vbus & 0x3FF) << 6;
        wdata[0] = 0x01;
        wdata[1] = vbus >> 8;
        wdata[2] = vbus & 0xFF;
#else // FB_SEL = EXT
        vbus = vbus / 11 - 1;
        vbus = ((vbus / 2) & 0x3FF) << 6;
        wdata[0] = 0x03;
        wdata[1] = vbus >> 8;
        wdata[2] = vbus & 0xFF;
#endif
        sc8815.iic(wdata, 3, NULL, 0);
        // PRINT((LOG_PORT|INFO), "8815-V:%02X"NEWLINE, vbus);
    }
}

void sc8815_set_ibus(uint16_t ibus) {
    uint8_t wdata[2];

    if (!sc8815.inited) {
        return;
    }

    if (sc8815.ibus_set != ibus) {
        sc8815.ibus_set = ibus;
        // 10mΩ
        // ibus = MIN(ibus, 6000);
        // ibus = ibus / 23.4 - 1;
        // ibus = MIN(ibus, 255);
        // 5mΩ
        ibus = MIN(ibus, 12000);
        ibus = ibus * 10 / 234 - 1;
        ibus = MIN(ibus, 255);

        wdata[0] = 0x05;
        wdata[1] = ibus;
        sc8815.iic(wdata, 2, NULL, 0);
        // PRINT((LOG_PORT|INFO), "8815-I:%02X"NEWLINE, ibus);
    }
}

uint16_t sc8815_vbus_read(void) {
    if (!sc8815.inited) {
        return 0;
    }

    // uint8_t tmp_val[2] = {0, 0};
    // iic_m_readnbyte(0x0D, 2, tmp_val);
    // sc8815.vpwr_mv = ((tmp_val[0] << 2) | (tmp_val[1] >> 6)) * 25 + 25;  // 从SC8815iic读的电压
    return sc8815.vpwr_mv;
}

uint16_t sc8815_ibus_read(void) {
    if (!sc8815.inited) {
        return 0;
    }

    // uint8_t tmp_val[2] = {0, 0};
    // iic_m_readnbyte(0x11, 2, tmp_val);
    // sc8815.csns_ma = ((tmp_val[0] << 2) | (tmp_val[1] >> 6)) * 5 + 5;     // 10mΩ
    // sc8815.csns_ma = ((tmp_val[0] << 2) | (tmp_val[1] >> 6)) * 10 + 10;   // 5mΩ
    return sc8815.csns_ma;
}
