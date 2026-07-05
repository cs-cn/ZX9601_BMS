#include "sc2016.h"
#include "sc2016_driver.h"

#ifdef DRIVER_IIC_M_EN

typedef struct {
    uint8_t *wbuf;
    uint8_t *rbuf;
    uint8_t wcnt;
    uint8_t rcnt;

    uint8_t rx_num;
    uint8_t slv_wr;
    uint8_t reg_addr;

    uint8_t start;
    uint8_t size;
    volatile uint8_t flag;
    volatile uint16_t tmo_tick;

    uint8_t *region;
    IICMFunc cb;
} IIC_M_CTRL;

volatile IIC_M_CTRL iic_m_ctrl[IIC_M_NUM];

void IIC_M_MST_IRQHandler(uint8_t id) {
    IIC_M_TypeDef* iic_m = IIC_M(id);
    volatile IIC_M_CTRL* iic = &iic_m_ctrl[id];
    uint32_t iic_m_st = iic_m->ST;
    iic_m->IC = iic_m_st;

    if (iic_m_st & IIC_M_ST_TIMEOUT_IF) {
        iic_m->CTRL = IIC_M_CTRL_RST;
        iic->flag = IICCOMPLETE | IICTIMEOUT;
        return;
    }

    if (iic->flag & READPROCESS) {
        if (iic->flag & DATAREADING) {
            *iic->rbuf = (uint8_t)iic_m->DATA;
            if (--iic->rcnt == 0) {
                iic_m->CTRL = IIC_M_CTRL_STO;
                iic->flag |= IICCOMPLETE;
            } else {
                iic_m->CTRL = IIC_M_CTRL_TX_ACK;
                ++iic->rbuf;
            }
        } else { // recieve dev addr ack/nack
            if ((iic_m_st & IIC_M_ST_RX_RSP) && (iic_m_st & IIC_M_ST_RX_RSP_ACK)) {
                iic_m->CTRL &= ~IIC_M_CTRL_HALT; // clear halt
                iic->flag |= DATAREADING;
            } else {
                iic_m->CTRL = IIC_M_CTRL_STO; // stop i2c
                iic->flag = IICCOMPLETE | IICNACK;
            }
        }
    } else {
        if ((iic_m_st & IIC_M_ST_RX_RSP) && (iic_m_st & IIC_M_ST_RX_RSP_ACK)) {
            if (iic->flag & DATAWRITING) {
                if (--iic->wcnt == 0) {
                    if (iic->flag & READCOMMAND) {
                        iic_m->CTRL = (IIC_M_CTRL_RE_STA | IIC_M_CTRL_MST_RW);
                        iic->flag |= READPROCESS;
                    } else {
                        iic_m->CTRL = IIC_M_CTRL_STO;
                        iic->flag |= IICCOMPLETE;
                    }
                } else {
                    iic_m->DATA = *iic->wbuf;
                    iic_m->CTRL &= ~IIC_M_CTRL_HALT;
                    ++iic->wbuf;
                }
            } else {
                iic_m->DATA = *iic->wbuf;
                iic_m->CTRL &= ~IIC_M_CTRL_HALT;
                ++iic->wbuf;
                iic->flag |= DATAWRITING;
            }
        } else {
            iic_m->CTRL = IIC_M_CTRL_STO;
            iic->flag = IICCOMPLETE | IICNACK;
        }
    }
}

void IIC_M_SLV_IRQHandler(uint8_t id) {
    IIC_M_TypeDef* iic_m = IIC_M(id);
    volatile IIC_M_CTRL* iic = &iic_m_ctrl[id];
    uint8_t tx_data = 0, rx_data;
    uint32_t i2c_st = iic_m->ST;
    iic_m->IC = i2c_st;

    if (i2c_st & IIC_M_ST_TIMEOUT_IF) {
        iic->rx_num = 0;
        iic_m->CTRL = IIC_M_CTRL_RST;
    }
    if (i2c_st & (IIC_M_ST_STO_IF | IIC_M_ST_RESTA_IF)) {
        iic->rx_num = 0;
    }

    if (i2c_st & IIC_M_ST_RX_BYTE_IF) {
        rx_data = iic_m->DATA;
        if (i2c_st & IIC_M_ST_ADDR_MATCH) {
            if (iic->rx_num == 0) { // device addr
                iic->slv_wr = ((i2c_st & IIC_M_ST_SLV_RW) != 0);
                if (iic->slv_wr) { // read cmd
                    if ((iic->reg_addr < iic->start) || (iic->reg_addr > iic->start + iic->size)) {
                        iic_m->CTRL &= ~(IIC_M_CTRL_TX_ACK | IIC_M_CTRL_HALT); // NACK + clear halt
                    } else {
                        if (iic->cb) {
                            iic_m->DATA = iic->cb(false, iic->reg_addr, rx_data, iic->rx_num);
                        } else {
                            iic_m->DATA = iic->region[iic->reg_addr - iic->start];
                        }
                        iic_m->CTRL = IIC_M_CTRL_TX_ACK; // ACK + clear halt
                        iic->reg_addr++;
                    }
                } else {
                    iic_m->CTRL = IIC_M_CTRL_TX_ACK; // ACK + clear halt
                }
                iic->rx_num++;
            } else if (iic->rx_num == 1) { // reg addr
                iic->reg_addr = rx_data;
                if ((iic->reg_addr < iic->start) || (iic->reg_addr > iic->start + iic->size)) {
                    iic_m->CTRL &= ~(IIC_M_CTRL_TX_ACK | IIC_M_CTRL_HALT); // NACK + clear halt
                } else {
                    iic_m->CTRL = IIC_M_CTRL_TX_ACK; // ACK + clear halt
                }
                iic->rx_num++;
            } else if (iic->rx_num >= 2) {
                if (iic->slv_wr) { // read cmd
                    iic_m->CTRL &= ~(IIC_M_CTRL_TX_ACK | IIC_M_CTRL_HALT); // NACK + clear halt
                } else {                                                   // write cmd
                    if ((iic->reg_addr < iic->start) || (iic->reg_addr > iic->start + iic->size)) {
                        iic_m->CTRL &= ~(IIC_M_CTRL_TX_ACK | IIC_M_CTRL_HALT); // NACK + clear halt
                    } else {
                        iic_m->CTRL = IIC_M_CTRL_TX_ACK; // ACK + clear halt
                        if (iic->cb) {
                            iic->cb(true, iic->reg_addr, rx_data, iic->rx_num);
                        } else {
                            iic->region[iic->reg_addr - iic->start] = rx_data;
                        }
                        iic->reg_addr++;
                        iic->rx_num++;
                    }
                }
            }
        } else {
            iic_m->CTRL &= ~(IIC_M_CTRL_TX_ACK | IIC_M_CTRL_HALT); // NACK + clear halt
        }
    }

    if (i2c_st & IIC_M_ST_RX_ACK_IF) {
        if (iic->slv_wr && iic->rx_num == 1 && (i2c_st & IIC_M_ST_RX_RSP_ACK)) { // cont read, recv ack
            if ((iic->reg_addr < iic->start) || (iic->reg_addr > iic->start + iic->size)) {
                iic_m->CTRL &= ~(IIC_M_CTRL_TX_ACK | IIC_M_CTRL_HALT); // NACK + clear halt
            } else {
                if (iic->cb) {
                    tx_data = iic->cb(false, iic->reg_addr, 0, iic->rx_num);
                } else {
                    tx_data = iic->region[iic->reg_addr - iic->start];
                }
                iic_m->DATA = tx_data;
                iic->reg_addr++;
            }
        }
        iic_m->CTRL &= ~IIC_M_CTRL_HALT; // clear halt
    }
}

static bool _iic_m_timeout(uint8_t id) {
    SYSTICK16_SYNC(iic_m_ctrl[id].tmo_tick);
    while (!(iic_m_ctrl[id].flag & (IICCOMPLETE | IICNACK | IICTIMEOUT))) {
        if (SYSTICK16_INTERVAL(iic_m_ctrl[id].tmo_tick) > IIC_TIMEOUT) {
            iic_m_ctrl[id].flag |= IICTIMEOUT;
            break;
        }
    }

    if (iic_m_ctrl[id].flag & (IICNACK | IICTIMEOUT)) {
        IIC_M(id)->CTRL = IIC_M_CTRL_RST;
        return false;
    }
    return true;
}

void hal_iic_m_init(uint8_t id, IIC_ROLE role, uint8_t slv_addr, uint32_t clk) {
    IIC_M_TypeDef* iic_m = IIC_M(id);

    hal_pmu_set_clock(IIC_M0_CLK + id, ENABLE);
    iic_m->CONF = IIC_M_CONF_EN | IIC_M_CONF_TIMEOUT_IE | IIC_M_CONF_RX_ACK_IE |
                  IIC_M_CONF_RX_BYTE_IE | IIC_M_CONF_STO_IE | IIC_M_CONF_RESTA_IE;
    if (role == IIC_SLV) {
        iic_m->CONF |= (IIC_M_CONF_SLAVE_MODE | IIC_M_CONF_SLV_STRETCH);
    } else {
        uint32_t clk_scale = IIC_M_FREQ / clk - 1; // 12M/(prescale+1)
        IIC_M_CONF_PRESCALE_SET(iic_m, IIC_M_CONF_PRESCALE(clk_scale));
        iic_m->CONF &= ~(IIC_M_CONF_SLAVE_MODE | IIC_M_CONF_SLV_STRETCH);
    }
    iic_m->ADDR = slv_addr;
    iic_m->IC = (IIC_M_IC_TIMEOUT | IIC_M_IC_RX_ACK | IIC_M_IC_RX_BYTE | IIC_M_IC_STO | IIC_M_IC_RESTA);
    iic_m->CTRL = IIC_M_CTRL_RST;

    NVIC_SetPriority(IIC_M0_IRQn + id, IIC_M0_IRQ_PRIORITY);
    NVIC_EnableIRQ(IIC_M0_IRQn + id);
}

void hal_iic_m_deinit(uint8_t id) {
    IIC_M(id)->CONF &= ~IIC_M_CONF_EN;
    hal_pmu_set_clock(IIC_M0_CLK + id, DISABLE);
    NVIC_DisableIRQ(IIC_M0_IRQn + id);
}

void hal_iic_m_select_pin(uint8_t id, bool is_dpdm) {
    IIC_M(id)->CONF &= ~(IIC_M_CONF_IO_EN | IIC_M_CONF_PIN_SEL_DPDM);
    (is_dpdm) ? (IIC_M(id)->CONF |= IIC_M_CONF_PIN_SEL_DPDM) : (IIC_M(id)->CONF |= IIC_M_CONF_IO_EN);
}

void hal_iic_m_set_dpdm_role(uint8_t id, bool is_dm_scl) {
    (is_dm_scl) ? (IIC_M(id)->CONF |= IIC_M_CONF_DPDM_ROLE) : (IIC_M(id)->CONF &= ~IIC_M_CONF_DPDM_ROLE);
}

void hal_iic_m_change_addr(uint8_t id, uint8_t slv_addr) {
    IIC_M(id)->ADDR = slv_addr;
}

bool hal_iic_m_transfer(uint8_t id, uint8_t* write, uint8_t w_len, uint8_t* read, uint8_t r_len) {
    iic_m_ctrl[id].wbuf = write;
    iic_m_ctrl[id].rbuf = read;
    iic_m_ctrl[id].wcnt = w_len;
    iic_m_ctrl[id].rcnt = r_len;

    iic_m_ctrl[id].flag = IICPROCESSING | (r_len ? READCOMMAND : 0);
    IIC_M(id)->CTRL = IIC_M_CTRL_STA;
    return _iic_m_timeout(id);
}

void hal_iic_m_slave_buffer_map(uint8_t id, uint8_t reg_start, uint8_t *reg_region, const uint8_t reg_size) {
    iic_m_ctrl[id].start = reg_start;
    iic_m_ctrl[id].region = reg_region;
    iic_m_ctrl[id].size = reg_size;
}

void hal_iic_m_slave_register_callback(uint8_t id, IICMFunc cb) {
    iic_m_ctrl[id].cb = cb;
}

void IIC_M_IRQHandler(uint8_t id) {
    if (IIC_M(id)->CONF & IIC_M_CONF_SLAVE_MODE) {
        IIC_M_SLV_IRQHandler(id);
    } else {
        IIC_M_MST_IRQHandler(id);
    }
}

ATTRIBUTE_ISR void IIC_M0_IRQHandler(void) {
    IIC_M_IRQHandler(0);
}

ATTRIBUTE_ISR void IIC_M1_IRQHandler(void) {
    IIC_M_IRQHandler(1);
}

#endif
