#include "all.h"

STRUCT_SETTINGS_APP settings_app;

void settings_init_all(void) {
    // const SETTINGS *settings = &settings_in_rom;
    // settings = settings_update(settings);
    // settings_error_check(settings);
    // memcpy8((void*)&settings_in_ram, settings, sizeof(settings_in_ram));
    memcpy8((uint8_t*)&settings_in_ram, (uint8_t*)&settings_in_rom, sizeof(settings_in_ram));

    for (uint8_t i = 0; i < 8; i++) {
        if (settings_in_ram.hardware.factor_type[i]) {
            settings_app.factor_en_bit |= (1 << i);
        }
    }
    PRINT((LOG_SETTINGS | INFO), "settings_init_all: %x %x " NEWLINE, sizeof(SETTINGS), sizeof(SETTINGS_IN_FLASH));
}

void settings_init_port(uint8_t id) {
    if (id >= PORT_NUM) {
        return;
    }
    settings_in_ram.ctrl[id].port_role = settings_in_rom.settings.ctrl[id].port_role;
    if (id < CC_NUM) {
        memcpy8((uint8_t*)&settings_in_ram.typec.ch[id], (uint8_t*)&settings_in_rom.settings.typec.ch[id],
                sizeof(SETTINGS_TYPEC_CONF));
    }
    if (id < PD_NUM) {
        memcpy8((uint8_t*)&settings_in_ram.pd.ch[id], (uint8_t*)&settings_in_rom.settings.pd.ch[id],
                sizeof(SETTINGS_PD_CONF));
    }
    if (id < DPDM_NUM) {
        memcpy8((uint8_t*)&settings_in_ram.dpdm.ch[id], (uint8_t*)&settings_in_rom.settings.dpdm.ch[id],
                sizeof(SETTINGS_DPDM_CONF));
    }
    if (id < AFCP_NUM) {
        memcpy8((uint8_t*)&settings_in_ram.afcp.ch[id], (uint8_t*)&settings_in_rom.settings.afcp.ch[id],
                sizeof(SETTINGS_AFCP_CONF));
    }
    if (id < UFCS_NUM) {
        memcpy8((uint8_t*)&settings_in_ram.ufcs.ch[id], (uint8_t*)&settings_in_rom.settings.ufcs.ch[id],
                sizeof(SETTINGS_UFCS_CONF));
    }
    if (id < VOOC_NUM) {
        memcpy8((uint8_t*)&settings_in_ram.vooc.ch[id], (uint8_t*)&settings_in_rom.settings.vooc.ch[id],
                sizeof(SETTINGS_VOOC_CONF));
    }
    memcpy8((uint8_t*)&settings_in_ram.charge[id], (uint8_t*)&settings_in_rom.settings.charge[id],
            sizeof(SETTINGS_CHARGE));
    // memcpy8((uint8_t*)&settings_in_rom.port[id], (uint8_t*)&settings_in_rom.settings.port[id], sizeof(SETTINGS_PORT));
    // memcpy8((uint8_t*)&settings_in_rom.power[id], (uint8_t*)&settings_in_rom.settings.power[id],
    //         sizeof(SETTINGS_POWER));
    // memcpy8((uint8_t*)&settings_in_rom.protect[id], (uint8_t*)&settings_in_rom.settings.protect[id],
    //         sizeof(SETTINGS_PROTECT));
}

#define DIFFERENCE_TABLE_ADDR(X)                                          \
    (((uint16_t)settings_in_rom.datax.difference_table[X].addr[1] << 8) + \
     settings_in_rom.datax.difference_table[X].addr[0])


uint8_t settings_get_byte(uint16_t addr) {
    PRINT((LOG_SETTINGS | INFO), "settings_get_byte: %X " NEWLINE, addr);
    // return *(uint8_t*)(&settings_in_ram + addr);
    return *(uint8_t*)(((uint8_t*)&settings_in_ram) + addr);
    
}
void settings_get_bytes(uint16_t addr, uint8_t *data, uint16_t len) {
    memcpy8(data, (uint8_t*)(((uint8_t*)&settings_in_ram) + addr), len);
    PRINT((LOG_SETTINGS | INFO), "settings_get_byte: %X %X " NEWLINE, addr);
}
void settings_covered_by_byte(uint16_t addr, uint8_t data) {
    // *(uint8_t*)(&settings_in_ram + addr) = data;
    *(uint8_t*)(((uint8_t*)&settings_in_ram) + addr) = data;
    PRINT((LOG_SETTINGS | INFO), "settings_covered_by_byte: %X %X " NEWLINE, addr, data);
}
void settings_covered_by_bytes(uint16_t addr, uint8_t *data, uint16_t len) {
    // memcpy8((uint8_t*)(&settings_in_ram + addr), data, len);
    memcpy8((uint8_t*)(((uint8_t*)&settings_in_ram) + addr), data, len);
    PRINT((LOG_SETTINGS | INFO), "settings_covered_by_bytes: %X %X %d " NEWLINE, addr, *data, len);
}

void settings_covered_by_table_num(uint8_t table, uint8_t reset) {
    uint8_t temp_data_num = 0;
    uint8_t temp_table = 1;
    if (table == 0) // 如果使用数据表0，即使用主表，不需要进行差异表处理。
    {
        return;
    }
    while (1) {
        // 注意不能使用地址0，地址为0当作是数据结束，且最多支持100个差异数据。
        if ((0 == DIFFERENCE_TABLE_ADDR(temp_data_num)) || (temp_table > table) || (temp_data_num > 100)) {
            break;
        }
        // 匹配到那一组数据就开始覆盖
        if ((temp_table == table)) {
            if (reset) {
                // *(uint8_t*)(((uint8_t*)&settings_in_ram) + DIFFERENCE_TABLE_ADDR(temp_data_num)) =
                // *(uint8_t*)(((uint8_t*)&settings_in_rom) + DIFFERENCE_TABLE_ADDR(temp_data_num));
                settings_covered_by_byte(DIFFERENCE_TABLE_ADDR(temp_data_num), 
                *(uint8_t*)(((uint8_t*)&settings_in_rom) + DIFFERENCE_TABLE_ADDR(temp_data_num)));
            } else {
                // *(uint8_t*)(((uint8_t*)&settings_in_ram) + DIFFERENCE_TABLE_ADDR(temp_data_num)) =
                // (uint8_t)settings_in_rom.datax.difference_table[temp_data_num].val;
                settings_covered_by_byte(DIFFERENCE_TABLE_ADDR(temp_data_num), 
                (uint8_t)settings_in_rom.datax.difference_table[temp_data_num].val);
            }
            
            PRINT((LOG_SETTINGS | INFO), "settings_covered_by_table_num: %d %X %d " NEWLINE, table,
                  DIFFERENCE_TABLE_ADDR(temp_data_num), settings_in_rom.datax.difference_table[temp_data_num].val);
        }
        if (DIFFERENCE_TABLE_ADDR(temp_data_num) >= DIFFERENCE_TABLE_ADDR(temp_data_num + 1)) {
            temp_table++;
        }
        // 下一个数据
        temp_data_num++;
    }
}

void settings_covered_by_condition_table(uint8_t factor_en_bit, uint8_t factor_status) {
    static uint8_t temp_state[8] = {0};
    for (uint8_t i = 0; i < 8; i++) {
        if (!settings_in_rom.datax.condition_table[i].factors) {
            break;
        }
        switch (temp_state[i]) {
        case 0:
            if (factor_en_bit & factor_status & settings_in_rom.datax.condition_table[i].factors) {
                settings_covered_by_table_num(settings_in_rom.datax.condition_table[i].number, false);
                temp_state[i] = 1;
            }
            break;
        case 1:
            if (factor_en_bit & factor_status & settings_in_rom.datax.condition_table[i].factors) {
                settings_covered_by_table_num(settings_in_rom.datax.condition_table[i].number, true);
                temp_state[i] = 0;
            }
            break;
        default:
            break;
        }
    }
}

#if 0
bool settings_factor_status_get_bits(uint8_t factor) {
    uint8_t id;
    switch (factor) {
        case FACTOR_TYPE_NONE:
            return false;
        case FACTOR_TYPE_PORT0:
        case FACTOR_TYPE_PORT1:
        case FACTOR_TYPE_PORT2:
        case FACTOR_TYPE_PORT3:
            id = factor - FACTOR_TYPE_PORT0;
            return (port[id].out.steady_role);

        case FACTOR_TYPE_PORT0_SINK:
        case FACTOR_TYPE_PORT1_SINK:
        case FACTOR_TYPE_PORT2_SINK:
        case FACTOR_TYPE_PORT3_SINK:
            id = factor - FACTOR_TYPE_PORT0_SINK;
            return (port[id].out.steady_role == PORT_SINK);

        case FACTOR_TYPE_NTC1_HOT1:
            return (ntc[0].status == NTC_STATUS_HOT_LIMIT1);
        case FACTOR_TYPE_NTC1_HOT2:
            return (ntc[0].status == NTC_STATUS_HOT_LIMIT2);
        case FACTOR_TYPE_NTC1_COLD1:
            return (ntc[0].status == NTC_STATUS_COLD_LIMIT1);
        case FACTOR_TYPE_NTC1_COLD2:
            return (ntc[0].status == NTC_STATUS_COLD_LIMIT2);
        case FACTOR_TYPE_NTC2_HOT1:
            return (ntc[1].status == NTC_STATUS_HOT_LIMIT1);
        case FACTOR_TYPE_NTC2_HOT2:
            return (ntc[1].status == NTC_STATUS_HOT_LIMIT2);
        case FACTOR_TYPE_NTC2_COLD1:
            return (ntc[1].status == NTC_STATUS_COLD_LIMIT1);
        case FACTOR_TYPE_NTC2_COLD2:
            return (ntc[1].status == NTC_STATUS_COLD_LIMIT2);
        default:
            return false;
    }
}



uint8_t settings_factor_status_set_bits(void) {
    if (!settings_app.factor_en_bit) {
        return 0;
    }
    uint8_t temp_status = 0;
    for (uint8_t i = 0; i < 8; i++) {
        if (settings_factor_status_get_bits(settings_in_ram.hardware.factor_type[i])) {
            temp_status |= (1 << i);
        }
    }
    return temp_status;
}
#endif


// 输入各个因子的状态factor_status，输出各个端口的表值input_port
void settings_port_table_num_get(uint8_t port_num, uint8_t factor_en_bit, uint8_t factor_status) {
    if (!settings_app.factor_en_bit) {
        return;
    }
    uint8_t temp_group = 0;
    uint8_t temp_1_pos = 0;
    static uint8_t temp_factor_status = 0xff;

    if (temp_factor_status == factor_status) {
        return;
    }
    temp_factor_status = factor_status;
    ////////////////////////////////////////////////////////////////////////////////////////
    for (uint8_t i = 0; i < port_num; i++) {
        temp_1_pos = 0;
        temp_group = 0;
        for (uint8_t j = 0; j < 8; j++) {
            if ((factor_en_bit & (~(1 << i))) &
                (1 << j)) // 1、对应端口的因子不参与计算自身的情况值。2、有使能的因子才参与计算
            {
                if (factor_status & (1 << j)) {
                    temp_group += (1 << temp_1_pos);
                }
                temp_1_pos++;
            }
        }
        settings_app.port[i].table_num = settings_in_rom.datax.port_table_num[i][temp_group];
    }
    ////////////////////////////////////////////////////////////////////////////////////////
    PRINT((LOG_SETTINGS | INFO), "port_table_get: %x %x %d %d %d %d" NEWLINE, factor_status, factor_en_bit,
          settings_app.port[0].table_num, settings_app.port[1].table_num, settings_app.port[2].table_num,
          settings_app.port[3].table_num);
}

#if 0
void settings_bypass_reduce_pdo_ctrl(uint8_t id) {
    if ((1) 
    && (port[id].out.src.bypass_flag)
    ) {
        if (id < PD_NUM) {
            uint8_t temp_pdo_en[4];
            temp_pdo_en[0] = settings_in_ram.pd.ch[id].pdo_9v_en;
            temp_pdo_en[1] = settings_in_ram.pd.ch[id].pdo_12v_en;
            temp_pdo_en[2] = settings_in_ram.pd.ch[id].pdo_15v_en;
            temp_pdo_en[3] = settings_in_ram.pd.ch[id].pdo_20v_en;
            settings_in_ram.pd.ch[id].pdo_9v_en = 0;
            settings_in_ram.pd.ch[id].pdo_12v_en = 0;
            settings_in_ram.pd.ch[id].pdo_15v_en = 0;
            settings_in_ram.pd.ch[id].pdo_20v_en = 0;
            settings_in_ram.pd.ch[id].pps1_en = 0;
            settings_in_ram.pd.ch[id].pps2_en = 0;
            settings_in_ram.pd.ch[id].pps3_en = 0;           
            for (int8_t i = protocol_pd_out(multi_port.charge.port_id, PD_sink_pdo_count) - 1; i >= 0; i--) {
                uint32_t pdo;
                uint16_t pdo_max_vol;
                uint16_t pdo_max_cur;
                pdo = protocol.pd[multi_port.charge.port_id].out.recv_src_pdo[i];
                if ((PDO_TYPE_VAL(pdo) == PDO_TYPE_FIXED) && (pdo != 0)) {
                    pdo_max_vol = PDO_FIXED_EXTRACT_VOLT(pdo);
                    pdo_max_cur = PDO_FIXED_EXTRACT_CURR(pdo);
                    PRINT((LOG_SETTINGS | INFO), "settings_bypass_reduce_pdo_ctrl %d %d %d %d" NEWLINE, id, i, (pdo_max_vol), pdo_max_cur);
                    if (pdo_max_vol == 5000) {
                        settings_in_ram.pd.ch[id].pdo_5v_curr = MIN(settings_in_ram.pd.ch[id].pdo_5v_curr, pdo_max_cur);
                    } else if ((pdo_max_vol == 9000) && (temp_pdo_en[0])) {
                        settings_in_ram.pd.ch[id].pdo_9v_en = 1;
                        settings_in_ram.pd.ch[id].pdo_9v_curr = MIN(settings_in_ram.pd.ch[id].pdo_9v_curr, pdo_max_cur);
                    } else if ((pdo_max_vol == 12000) && (temp_pdo_en[1])) {
                        settings_in_ram.pd.ch[id].pdo_12v_en = 1;
                        settings_in_ram.pd.ch[id].pdo_12v_curr =
                            MIN(settings_in_ram.pd.ch[id].pdo_12v_curr, pdo_max_cur);
                    } else if ((pdo_max_vol == 15000) && (temp_pdo_en[2])) {
                        settings_in_ram.pd.ch[id].pdo_15v_en = 1;
                        settings_in_ram.pd.ch[id].pdo_15v_curr =
                            MIN(settings_in_ram.pd.ch[id].pdo_15v_curr, pdo_max_cur);
                    } else if ((pdo_max_vol == 20000) && (temp_pdo_en[3])) {
                        settings_in_ram.pd.ch[id].pdo_20v_en = 1;
                        settings_in_ram.pd.ch[id].pdo_20v_curr =
                            MIN(settings_in_ram.pd.ch[id].pdo_20v_curr, pdo_max_cur);
                    }
                }
            }
        }
        settings_in_ram.dpdm.ch[id].qc3_en = 0;
        settings_in_ram.dpdm.ch[id].scp_en = 0;
        settings_in_ram.dpdm.ch[id].ufcs_en = 0;
        settings_in_ram.dpdm.ch[id].vooc_en = 0;
    }
}
#endif
// 端口使用的数据就是setting主表，然后被差异表覆盖一部分数据，得出的新的协议参数。
// 具体看difference_table的数据。默认定的9个不同的功率表。
void settings_change_pdo_ctrl(uint8_t id) {
    settings_app.port[id].hiccup_trig = 0; // 这个变量为1时只会生存程序的一圈
    if ((0) 
    || (settings_app.port[id].table_num != settings_app.port[id].table_temp)
    || (settings_app.port[id].change_pdo_trig)
    ) {
        settings_app.port[id].change_pdo_trig = 0;
        settings_app.port[id].table_temp = settings_app.port[id].table_num;
        // 数据表覆盖
        settings_init_port(id);
        if(settings_app.factor_en_bit) {
            settings_covered_by_table_num(settings_app.port[id].table_num, false);
        } else {
            //power_allocation_table_num_para(id, settings_app.port[id].table_num);
        }
        #if BYPASS_EN
        settings_bypass_reduce_pdo_ctrl(id);
        #endif
        if(port[id].out.role == PORT_SOURCE) {
            if ((1) && (settings_in_rom.port[id].change_pdo_error_det_time) &&
                ((protocol_pd_out(id, PD_pd_flag)) || (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE)<= OUT_QC2_5V))) {
                settings_app.port[id].hiccup_trig = 2;
            } else {
                settings_app.port[id].hiccup_trig = 1;
            }
        }
        // log_gpio_put_char(GPIO0, settings_app.port[id].hiccup_trig);
        PRINT((LOG_SETTINGS | INFO), "table_change %d %d %d" NEWLINE, id, (settings_app.port[id].table_num),
              settings_app.port[id].hiccup_trig);
    }
    // if(settings_app.port[id].change_pdo_trig) {
    //     settings_app.port[id].change_pdo_trig = 0;
    //     settings_init_port(id);
    //     settings_covered_by_table_num(settings_app.port[id].table_num, false);
    //     settings_bypass_reduce_pdo_ctrl(id);
    // }

}


void settings_app_module(void) {
    //settings_app.factor_status = settings_factor_status_set_bits();
    //settings_port_table_num_get(4, settings_app.factor_en_bit, settings_app.factor_status);
    settings_covered_by_condition_table(settings_app.factor_en_bit, settings_app.factor_status);
    function_loop(settings_change_pdo_ctrl, PORT_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    //power_allocation_ctrl_for_all_port();
}
