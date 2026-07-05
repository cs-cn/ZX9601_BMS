

#include "all.h"

//VINREG配置
#define PORT_SINK_5000MV_VINREG_VOLTAGE   4500
#define PORT_SINK_9000MV_VINREG_VOLTAGE   8000
#define PORT_SINK_12000MV_VINREG_VOLTAGE  11200
#define PORT_SINK_15000MV_VINREG_VOLTAGE  13700
#define PORT_SINK_20000MV_VINREG_VOLTAGE  18700


// power[0]->DPDM0,BUCK
// power[1]->DPDM1,DCDC
STRUCT_POWER power[PORT_NUM];

void power_set_gate(uint8_t id) {
    static uint8_t temp_state[PORT_NUM] = {0};
    static uint16_t temp_timer[PORT_NUM] = {0};
    
    if(is_power_supply_shared(1))
    {
        if(id>0)
        {
            if(port[id].out.gate)
            {
                power[id].gate = 1;
            }
            else
            {
                power[id].gate = 0;
            }
        }
        else
        {
            if ((1) 
            && (port[id].out.gate)
            && (!settings_in_ram.ctrl[id].port_mos_dis)
            && ((protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_MOS) && (port[id].out.dpdm_en)) || (!port[id].out.dpdm_en))
            &&(((protocol_typec_out(id, TYPEC_gate)) && (settings_in_ram.hardware.port_type[id] == PORT_TYPE_TYPEC))
             || (settings_in_ram.hardware.port_type[id] != PORT_TYPE_TYPEC) || (port[id].out.snk.non_standard_flag))) {
                if (!power[id].gate) {
                    power[id].gate = 1;
                    PRINT((LOG_POWER | INFO), "gate: %d %d %d %d %d %d " NEWLINE, id, power[id].gate, port[id].out.gate,
                          protocol_typec_out(id, TYPEC_gate), protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_MOS), port[id].out.dpdm_en);
                }
            } else {
                if (power[id].gate) {
                    power[id].gate = 0;
                    PRINT((LOG_POWER | INFO), "gate: %d %d %d %d %d %d " NEWLINE, id, power[id].gate, port[id].out.gate,
                          protocol_typec_out(id, TYPEC_gate), protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_MOS), port[id].out.dpdm_en);
                }         
            }
        }
    }
    else
    {
        if ((1) 
        && (port[id].out.gate)
        && (!settings_in_ram.ctrl[id].port_mos_dis)
        && ((protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_MOS) && (port[id].out.dpdm_en)) || (!port[id].out.dpdm_en))
        &&(((protocol_typec_out(id, TYPEC_gate)) && (settings_in_ram.hardware.port_type[id] == PORT_TYPE_TYPEC))
         || (settings_in_ram.hardware.port_type[id] != PORT_TYPE_TYPEC) || (port[id].out.snk.non_standard_flag))) {
            if (!power[id].gate) {
                power[id].gate = 1;
                
                PRINT((LOG_POWER | INFO), "gate: %d %d %d %d %d %d " NEWLINE, id, power[id].gate, port[id].out.gate,
                      protocol_typec_out(id, TYPEC_gate), protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_MOS), port[id].out.dpdm_en);
            }
        } else {
            if (power[id].gate) {
                power[id].gate = 0;
                
                PRINT((LOG_POWER | INFO), "gate: %d %d %d %d %d %d " NEWLINE, id, power[id].gate, port[id].out.gate,
                      protocol_typec_out(id, TYPEC_gate), protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_MOS), port[id].out.dpdm_en);
            }         
        }
    }
}


void power_clamp_ctrl(uint8_t id) {
    static uint8_t temp_state[PORT_NUM] = {0};
    if(settings_in_ram.hardware.port_type[id] != PORT_TYPE_TYPEC) {
        return;
    }
    switch (temp_state[id])
    {
    case 0:
        if(!port[id].out.role && !power[id].gate && (*adcval.port[id].vmon_mv < 4000)) {
            hal_analog_ndrv_clamp_en(id, true);
            temp_state[id] = 1;
        }
        break;
    case 1:
        if(port[id].out.role || power[id].gate || (*adcval.port[id].vmon_mv > 4000)) {
            hal_analog_ndrv_clamp_en(id, false);
            temp_state[id] = 0;
        }
        break;
    default:
        break;
    }
}

void power_drive_discharge_ctrl(uint8_t id, uint8_t en) {
    static uint8_t temp_flag[PORT_NUM] = {0};
    uint8_t temp_id;
    if (temp_flag[id] == en) {
        return;
    }
    
#if defined(SC2006)
    if (((temp_flag[id]&POWER_DIS_VBUSP) != (en&POWER_DIS_VBUSP)))
        temp_id = id;
        if(id > 1) {
            temp_id = 1;
        }
#endif
#if defined(SC2016)
    // if (0) {
    if ((temp_flag[id]&POWER_DIS_VBUSP) != (en&POWER_DIS_VBUSP))
        temp_id = 0;
    #endif
    {
        if (en & POWER_DIS_VBUSP) {
            hal_analog_dch_enable(temp_id, true, DIS_VBUSP);
            PRINT((LOG_POWER | INFO), "power_drive_discharge_ctrl DIS_VBUSP: %d ENABLE " NEWLINE, id);
        } else {
            hal_analog_dch_enable(temp_id, false, DIS_VBUSP);
            PRINT((LOG_POWER | INFO), "power_drive_discharge_ctrl DIS_VBUSP: %d DISABLE " NEWLINE, id);
        }
    }
    if ((temp_flag[id]&POWER_DIS_VBUSM) != (en&POWER_DIS_VBUSM)) {
        if (en & POWER_DIS_VBUSM) {
            hal_analog_dch_enable(id, true, DIS_VBUSM);
            PRINT((LOG_POWER | INFO), "power_drive_discharge_ctrl DIS_VBUSM: %d ENABLE " NEWLINE, id);
        } else {
            hal_analog_dch_enable(id, false, DIS_VBUSM);
            PRINT((LOG_POWER | INFO), "power_drive_discharge_ctrl DIS_VBUSM: %d DISABLE " NEWLINE, id);
        }
    }
    temp_flag[id] = en;
}

void power_discharge_trig(uint8_t id, uint8_t val) {
    power[id].discharge.en |= val;
    power[id].discharge.timer = 0;
}

void power_discharge_ctrl(uint8_t id) {
    if ((power[id].voltage_change_trig == VOLT_CHANGE_TRIG_DOWN)) {
        power_discharge_trig(id, POWER_DIS_ALL);
    }
    switch (power[id].discharge.state) {
        case 0:
            if (power[id].discharge.en) {
                //            sleep_prevent_trig(2000);
                power[id].discharge.timer = 0;
                power[id].discharge.state = 1;
                if (id < 2)
                    hal_analog_dch_vbusp_set(id, DCH_VBUSP_50MA);
                else if (id == 2)
                    hal_analog_dch_vbusp_set(1, DCH_VBUSP_50MA);
            }
            break;
        case 1:
            if (power[id].gate) {
                if (*adcval.port[id].imon_ma < 200) {
                    if (*adcval.port[id].vpwr_mv > (power[id].target.voltage_mv + 1000)) {
                        power[id].discharge.en_drive = power[id].discharge.en;
                    } else {
                        power[id].discharge.en_drive = power[id].discharge.en & 0x02;
                    }
                } else {
                    power[id].discharge.en_drive = 0x00;
                }
            } else {
                power[id].discharge.en_drive = power[id].discharge.en;
            }
            if ((!power[id].discharge.en) || (systick_timeout(&power[id].discharge.timer, 300))) {
                power[id].discharge.state = 0;
                power[id].discharge.en_drive = power[id].discharge.en = 0x00;
            }
            break;
        default:
            power[id].discharge.state = 0;
            break;
    }
    power_drive_discharge_ctrl(id, power[id].discharge.en_drive);
}

void power_set_protocol_cv(uint8_t id) {
    uint16_t temp_curr;
    uint8_t temp_dpdm_state;
    uint8_t temp_dpdm_apple;
    if ((0) || (settings_in_ram.hardware.port_type[id] == PORT_TYPE_ACDC) ||
        (settings_in_ram.hardware.port_type[id] == PORT_TYPE_DC)) {
        if (port[id].out.role == PORT_SINK) {
            if (port[id].out.snk.cv_update) {
                power[id].protocol.voltage_mv = settings_in_ram.charge[id].input_volt_dc * 100;
                power[id].protocol.current_ma =
                    settings_in_ram.charge[id].input_watt_dc * 1000000 / power[id].protocol.voltage_mv;
                // power[id].protocol.current_ma = MIN(temp_curr, power[id].protocol.current_ma);
            }
        } else if (port[id].out.role == PORT_SOURCE) {
        }
        return;
    }
    if (port[id].out.role == PORT_SINK) {
        if ((port[id].out.snk.cv_update)) {
            port[id].out.snk.cv_update = 0;
            temp_dpdm_state = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE);
            uint16_t temp_afcp_watt = 0;
            if (temp_dpdm_state == IN_SCP) {
                temp_afcp_watt = settings_in_ram.charge[id].input_watt_afcp;
            } else if(temp_dpdm_state == IN_VOOC) {
                temp_afcp_watt = 0;
            } else if(temp_dpdm_state == IN_UFCS) {
                temp_afcp_watt = settings_in_ram.charge[id].input_watt_ufcs;
            }
            if (temp_afcp_watt) {
                    power[id].protocol.response_protocol_type = 5;
                    power[id].protocol.voltage_mv = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_VBUS);
                    power[id].protocol.current_ma = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_IBUS);
                    temp_curr = temp_afcp_watt * 1000000 / power[id].protocol.voltage_mv;
                    power[id].protocol.current_ma = MIN(temp_curr, power[id].protocol.current_ma);
            } else if (protocol_pd_out(id, PD_pd_flag)) {
                power[id].protocol.response_protocol_type = 3;
                power[id].protocol.voltage_mv = protocol_pd_out(id, PD_voltage_mv);
                power[id].protocol.current_ma = protocol_pd_out(id, PD_current_ma);
                temp_curr = settings_in_ram.charge[id].input_watt_pd * 1000000 / power[id].protocol.voltage_mv;
                power[id].protocol.current_ma = MIN(temp_curr, power[id].protocol.current_ma);
                if(power[id].protocol.voltage_mv<18000)
                {
                    if(power[id].protocol.current_ma>3000)
                    {
                        power[id].protocol.current_ma = 3000;
                    }
                }  
            } else {
                power[id].protocol.response_protocol_type = 4;
                power[id].protocol.voltage_mv = 5000;
                if ((temp_dpdm_state >= IN_QC2_5V) && (temp_dpdm_state <= IN_QC2_20V)) // QC
                {
                    power[id].protocol.voltage_mv = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_VBUS);
                    power[id].protocol.current_ma = 3000 / 50;
                } else if ((temp_dpdm_state == IN_DCP) || (temp_dpdm_state == IN_HVDONE)) // DCP
                {
                    power[id].protocol.current_ma = settings_in_rom.common.charge_dcp_curr;
                } else if (temp_dpdm_state == IN_CDP) // CDP
                {
                    power[id].protocol.current_ma = settings_in_rom.common.charge_cdp_curr;
                } else if (temp_dpdm_state == IN_SDP) // SCP
                {
                    power[id].protocol.current_ma = settings_in_rom.common.charge_sdp_curr;
                } else {
                    temp_dpdm_apple = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_APPLE_STATE);
                    if (0) {
                    } else if (temp_dpdm_apple & 0x10) // APPLE-3A
                    {
                        power[id].protocol.current_ma = settings_in_rom.common.charge_apple_3A0_curr;
                    } else if (temp_dpdm_apple & 0x08) // APPLE-2.4A
                    {
                        power[id].protocol.current_ma = settings_in_rom.common.charge_apple_2A4_curr;
                    } else if (temp_dpdm_apple & 0x04) // APPLE-2.1A
                    {
                        power[id].protocol.current_ma = settings_in_rom.common.charge_apple_2A1_curr;
                    } else if (temp_dpdm_apple & 0x02) // APPLE-1A
                    {
                        power[id].protocol.current_ma = settings_in_rom.common.charge_apple_1A0_curr;
                    } else if (temp_dpdm_apple & 0x01) // APPLE-0.5A
                    {
                        power[id].protocol.current_ma = 500/50;
                    } else {
                        power[id].protocol.current_ma = settings_in_rom.common.charge_unknown_curr;
                    }
                }
                power[id].protocol.current_ma *= 50;
                temp_curr = settings_in_ram.charge[id].input_watt_dpdm * 1000000 / power[id].protocol.voltage_mv;
                power[id].protocol.current_ma = MIN(temp_curr, power[id].protocol.current_ma);
            }
            PRINT((LOG_POWER | INFO), "protocol_dpdm_in_update %d %d %d " NEWLINE, id, power[id].protocol.voltage_mv,
                  power[id].protocol.current_ma);
        }
    } else if (port[id].out.role == PORT_SOURCE) {
        if ((protocol_pd_out(id, PD_volt_or_curr_update))) {
            power[id].protocol.voltage_mv = protocol_pd_out(id, PD_voltage_mv);
            power[id].protocol.current_ma = protocol_pd_out(id, PD_current_ma);
            protocol_pd_set(id, PD_volt_or_curr_update, 0);
            power[id].protocol.response_protocol_type = 1;
            PRINT((LOG_POWER | INFO), "protocol_pd_update %d %d %d " NEWLINE, id, power[id].protocol.voltage_mv,
                  power[id].protocol.current_ma);
        } else if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE) && !protocol_pd_out(id, PD_pps_flag) &&
                   ((!protocol_pd_out(id, PD_pd_flag)) || (protocol_direct_charge_det(id)))) {
            //protocol.dpdm[id].out.cv_update = 0;
            protocol_dpdm_set(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE,0);
            power[id].protocol.voltage_mv = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_VBUS);
            if (power[id].protocol.voltage_mv < 3000) {
                power[id].protocol.voltage_mv = 5000;
            }
            if (protocol_direct_charge_det(id)) {
                power[id].protocol.current_ma = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_IBUS);
            } else {
                power[id].protocol.current_ma =
                    settings_in_ram.dpdm.ch[id].dpdm_max_watt * 1000000 /protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_VBUS);
                if (power[id].protocol.current_ma > settings_in_ram.dpdm.ch[id].dpdm_max_curr * 50) {
                    power[id].protocol.current_ma = settings_in_ram.dpdm.ch[id].dpdm_max_curr * 50;
                }
                if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE) <= OUT_DCP) {
                    if (power[id].protocol.current_ma > settings_in_ram.dpdm.ch[id].def_5v_curr * 50) {
                        power[id].protocol.current_ma = settings_in_ram.dpdm.ch[id].def_5v_curr * 50;
                    }
                }
            }
            power[id].protocol.response_protocol_type = 2;
            PRINT((LOG_POWER | INFO), "protocol_dpdm_update %d %d %d " NEWLINE, id, power[id].protocol.voltage_mv,
                  power[id].protocol.current_ma);
        }
    } else {
        power[id].protocol.response_protocol_type = 0;
        power[id].protocol.voltage_mv = 5000;
        power[id].protocol.current_ma = 3000;
    }
}

void power_voltage_change_ctrl(uint8_t id) {
    // 调压方向，和POWER READY
    power[id].voltage_change_trig = VOLT_CHANGE_TRIG_INIT; // 程序的一圈后，这个变量自动清0
    if ((0) 
        || (power[id].protocol.voltage_mv_temp != power[id].protocol.voltage_mv)
        || (power[id].protocol.current_ma_temp != power[id].protocol.current_ma)
        || (power[id].protocol.response_protocol_type_temp != power[id].protocol.response_protocol_type)) {
        power[id].vbus_ready_flag = 0;
        if (power[id].protocol.voltage_mv >
            (power[id].protocol.voltage_mv_temp + 0)) //+0，不然在连续20mv或200mv调压时就是保护。
        {
            power[id].voltage_change_trig = VOLT_CHANGE_TRIG_UP;
            power[id].vbus_adjust_volt = power[id].protocol.voltage_mv - power[id].protocol.voltage_mv_temp;
        } else if (power[id].protocol.voltage_mv_temp > (power[id].protocol.voltage_mv + 0)) {
            power[id].voltage_change_trig = VOLT_CHANGE_TRIG_DOWN;
            power[id].vbus_adjust_volt = power[id].protocol.voltage_mv_temp - power[id].protocol.voltage_mv;
        }
        power[id].protocol.voltage_mv_temp = power[id].protocol.voltage_mv;
        power[id].protocol.current_ma_temp = power[id].protocol.current_ma;
        power[id].protocol.response_protocol_type_temp = power[id].protocol.response_protocol_type;
        power_set_target_cv(id);
    }
    uint16_t temp_ready_time;
    uint16_t temp_timeout_time;
    if (port[id].out.role == PORT_SINK) {
        temp_ready_time = 500;
        temp_timeout_time = 1000;
    } else {
        temp_ready_time = 20;
        temp_timeout_time = 300;
    }
    if (systick_state_keep(!power[id].vbus_ready_flag
        , &power[id].vbus_ready_timer, 
        (((*adcval.port[id].vpwr_mv + 300 > power[id].target.voltage_mv) && (*adcval.port[id].imon_ma < power[id].target.current_ma + 300)
        && (*adcval.port[id].vpwr_mv < power[id].target.voltage_mv + 300)) ? (temp_ready_time) : (temp_timeout_time)))) {
        power[id].voltage_change_trig = VOLT_CHANGE_TRIG_ADJUST_OK;
        power[id].vbus_ready_flag = 1;
        // PRINT((LOG_POWER | INFO), "voltage_ready %d %d %d " NEWLINE, id, power[id].target.voltage_mv,
        //       power[id].target.current_ma);
    }
}

void power_set_target_cv(uint8_t id) {
    uint8_t temp_dpdm_state = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE);

    if (port[id].out.role == PORT_SINK) {
        power[id].target.voltage_mv = power[id].protocol.voltage_mv;
       temp_dpdm_state = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE);
       if (temp_dpdm_state == IN_SCP || temp_dpdm_state == IN_UFCS || (protocol_pd_out(id, PD_pps_flag))) {
           power[id].target.current_ma = power[id].protocol.current_ma - settings_in_ram.charge[id].direct_charge_curr_offset;
       } else {
           // power[id].target.current_ma = power[id].protocol.current_ma - settings_in_ram.charge[id].fix_charge_curr_offset;
           power[id].target.current_ma = power[id].protocol.current_ma - 50;
       }
        // if(power[id].protocol.current_ma>=3000)
        // {
        //     power[id].target.current_ma = power[id].protocol.current_ma-400;
        // }
        // else if(power[id].protocol.current_ma>=2000)
        // {
        //     power[id].target.current_ma = power[id].protocol.current_ma-300;
        // }
        // else
        // {
        //     power[id].target.current_ma = power[id].protocol.current_ma-150;
        // }
        return;
    }
    power[id].target.cable_curr_add_volt_need = 0;
    if (protocol_direct_charge_det(id)) {
        power[id].target.voltage_mv = power[id].protocol.voltage_mv;
    } else if (protocol_pd_out(id, PD_req_pdo_type) == PDO_REQ_SPR_AVS) {
        power[id].target.voltage_mv = power[id].protocol.voltage_mv + settings_in_rom.power[id].volt_offset_spr_avs * 10;
    } else if (OUT_QC3 == temp_dpdm_state) {
        power[id].target.voltage_mv = power[id].protocol.voltage_mv + settings_in_rom.power[id].volt_offset_qc3 * 10;
    } else {
        power[id].target.voltage_mv = power[id].protocol.voltage_mv;
        if (power[id].protocol.voltage_mv == 20000) {
            power[id].target.voltage_mv += settings_in_rom.power[id].volt_offset_common_20v * 10;
            power[id].target.cable_curr_add_volt_need = settings_in_rom.power[id].cable_curr_add_volt_en_20v;
        } else if (power[id].protocol.voltage_mv == 15000) {
            power[id].target.voltage_mv += settings_in_rom.power[id].volt_offset_common_15v * 10;
            power[id].target.cable_curr_add_volt_need = settings_in_rom.power[id].cable_curr_add_volt_en_15v;
        } else if (power[id].protocol.voltage_mv == 12000) {
            power[id].target.voltage_mv += settings_in_rom.power[id].volt_offset_common_12v * 10;
            power[id].target.cable_curr_add_volt_need = settings_in_rom.power[id].cable_curr_add_volt_en_12v;
        } else if (power[id].protocol.voltage_mv == 9000) {
            power[id].target.voltage_mv += settings_in_rom.power[id].volt_offset_common_9v * 10;
            power[id].target.cable_curr_add_volt_need = settings_in_rom.power[id].cable_curr_add_volt_en_9v;
        } else if (power[id].protocol.voltage_mv == 5000) {
            power[id].target.voltage_mv += settings_in_rom.power[id].volt_offset_common_5v * 10;
            power[id].target.cable_curr_add_volt_need = settings_in_rom.power[id].cable_curr_add_volt_en_5v;
        }
    }

    if (protocol_pd_out(id, PD_pps_flag)) {
        power[id].target.current_ma = power[id].protocol.current_ma + settings_in_rom.power[id].curr_offset_pps * 10;
    } else if (protocol_pd_out(id, PD_req_pdo_type) == PDO_REQ_SPR_AVS) {
        power[id].target.current_ma = power[id].protocol.current_ma + settings_in_rom.power[id].curr_offset_spr_avs * 10;
    } else if (OUT_VOOC == temp_dpdm_state) {
        power[id].target.current_ma = power[id].protocol.current_ma + 0;
    } else if (OUT_SCP == temp_dpdm_state) {
        power[id].target.current_ma = power[id].protocol.current_ma + settings_in_rom.power[id].curr_offset_scp * 10;
    } else if (OUT_UFCS == temp_dpdm_state) {
        power[id].target.current_ma = power[id].protocol.current_ma + settings_in_rom.power[id].curr_offset_ufcs * 10;
    } else if (OUT_QC3 == temp_dpdm_state) {
        power[id].target.current_ma = power[id].protocol.current_ma + settings_in_rom.power[id].curr_offset_qc3 * 10;
    } else {

        if(power[id].protocol.voltage_mv == 2000)
        {
            power[id].target.current_ma = 3000;
        }
        else
        {
            power[id].target.current_ma = 3200;
        }
            //(((uint32_t)power[id].protocol.current_ma * settings_in_rom.protect[id].ocp_ratio) >> 7) +
            //settings_in_rom.power[id].curr_offset_common * 10;
    }
    if (power[id].target.current_ma < settings_in_rom.power[id].min_curr_limit * 10) {
        power[id].target.current_ma = settings_in_rom.power[id].min_curr_limit * 10;
    }
    PRINT((LOG_POWER | INFO), "power_tar_vol_cur %d %d %d %d %d " NEWLINE, 
            id, power[id].target.voltage_mv,
              power[id].target.current_ma,
              temp_dpdm_state,
              protocol_pd_out(id, PD_pps_flag));
}


// 线补FOR TYPEC PORT
void power_cable_curr_add_volt_ctrl(uint8_t ip, uint16_t current) {
    // 输出的线补功能,“快进慢出”
    if ((current >
         (power[ip].cable_curr_add_volt.step + 1) * (settings_in_rom.power[ip].cable_curr_add_volt_step_curr * 100))) {
        if (systick_timeout(&power[ip].cable_curr_add_volt.timer, 10)) {
            power[ip].cable_curr_add_volt.step++;
        }
    } else if ((power[ip].cable_curr_add_volt.step > 0) &&
               (current <
                (power[ip].cable_curr_add_volt.step * (settings_in_rom.power[ip].cable_curr_add_volt_step_curr * 100) -
                 200))) {
        if (systick_timeout(&power[ip].cable_curr_add_volt.timer, 1000)) {
            power[ip].cable_curr_add_volt.step--;
        }
    } else {
        power[ip].cable_curr_add_volt.timer = 0;
    }
    power[ip].cable_curr_add_volt.val =
        power[ip].cable_curr_add_volt.step * (settings_in_rom.power[ip].cable_curr_add_volt_step_volt);
    if (power[ip].cable_curr_add_volt.val > settings_in_rom.power[ip].cable_curr_add_volt_max_volt) {
        power[ip].cable_curr_add_volt.val = settings_in_rom.power[ip].cable_curr_add_volt_max_volt;
    }
}

void power_set_drive_role(uint8_t ip) {
    power[ip].status.port_source_num = 0;
    power[ip].status.port_status = 0;
    power[ip].status.port_sink_trig = 0;
    for (uint8_t id = 0; id < PORT_NUM; id++) {
        if (!settings_in_ram.hardware.port_type[id]) {
            continue;
        }
        if (settings_in_ram.hardware.port_power[id] == ip) {
            if ((port[id].out.steady_role == PORT_SINK) || (port[id].out.role == PORT_SINK)) {
                power[ip].status.sink_port_id = id;
                power[ip].status.port_status |= (1 << (id + 4));
            } else if ((port[id].out.steady_role == PORT_SOURCE) || (port[id].out.role == PORT_SOURCE)) {
                power[ip].status.port_source_num++;
                power[ip].status.source_port_id = id;
                power[ip].status.port_status |= (1 << id);
            }
        }
    }
    
    if(power[ip].status.port_status & 0xF0) {
        if(power[ip].drive.role != PORT_SINK) {
            power[ip].status.port_sink_trig = 1;
        }        
        power[ip].drive.role = PORT_SINK;
    } else if(power[ip].status.port_status & 0x0F) {
        if(power[ip].drive.role == PORT_SINK) {
            power[ip].status.port_sink_trig = 2;
        }
        power[ip].drive.role = PORT_SOURCE;
    } else {
        if(power[ip].drive.role == PORT_SINK) {
            power[ip].status.port_sink_trig = 2;
        }
        power[ip].drive.role = PORT_NONE;
    }
}


void power_set_drive_pstop(uint8_t ip) {
    static uint16_t temp_timer[PORT_NUM] = {0};
    if (power[ip].drive.role && (!get_power_pstop(ip))) {
        if (systick_state_keep(((1)
        ), &temp_timer[ip], PORT_POWER_PSTOP_TIME)) {
            power[ip].drive.pstop_en = 1;
        }
    } else {
        temp_timer[ip] = 0;
        power[ip].drive.pstop_en = 0;
    }
}

void power_set_drive_cv(uint8_t ip) {
    uint16_t temp_step_volt;
    uint16_t temp_step_curr;
    uint16_t temp_target_volt;
    uint16_t temp_target_curr;
    // uint16_t temp_drive_volt;
    // uint16_t temp_drive_curr;
    if (power[ip].drive.role == PORT_SINK) 
    {
        power[ip].drive.voltage_mv = 5000;//power[power[ip].status.sink_port_id].target.voltage_mv;
        
       if(sys_ctrt.charge_port<PORT_NUM)
       {
              temp_target_curr = power[sys_ctrt.charge_port].target.current_ma;
           
              if (port[power[ip].status.sink_port_id].out.snk.shakehand_done) {
                if (power[ip].drive.current_ma != temp_target_curr) {
                    temp_step_curr = settings_in_rom.common.input_curr_step_val;
                    if (power[ip].drive.current_ma > (temp_target_curr + 100)) {
                        if (systick_timeout(&power[ip].drive.timer, 5)) {
                            if (power[ip].drive.current_ma > temp_step_curr)
                                power[ip].drive.current_ma -= temp_step_curr;
                            // PRINT((LOG_POWER|INFO), "power_drive_step_sink %d %d %d "NEWLINE, ip,
                            // power[ip].drive.current_ma, temp_target_curr);
                        }
                    } else if (temp_target_curr > (power[ip].drive.current_ma + temp_step_curr)) {
                        if (systick_timeout(&power[ip].drive.timer, settings_in_rom.common.input_curr_step_time)) {
                            power[ip].drive.current_ma += temp_step_curr;
                            // PRINT((LOG_POWER|INFO), "power_drive_step_sink %d %d %d "NEWLINE, ip,
                            // power[ip].drive.current_ma,temp_target_curr);
                        }
                    } else {
                        power[ip].drive.current_ma = temp_target_curr;
                    }
                }
            } else {
                power[ip].drive.current_ma = 500;
            }  
       }
    } else if (power[ip].drive.role == PORT_SOURCE) {
        if(power[ip].status.port_source_num > 1) {
            temp_target_volt = 5150;
            power[ip].drive.current_ma = settings_in_rom.power[ip].drive_share_curr * 50;
        } else {
            temp_target_volt = power[power[ip].status.source_port_id].target.voltage_mv;
            power[ip].drive.current_ma = power[power[ip].status.source_port_id].target.current_ma;
        }
        
        if ((power[ip].drive.voltage_mv != temp_target_volt) &&
            (settings_in_rom.power[ip].volt_step_val)) {
            temp_step_volt = settings_in_rom.power[ip].volt_step_val << 4;
            if (systick_timeout(&power[ip].drive.timer, 5)) {
                if (temp_target_volt > (power[ip].drive.voltage_mv + (temp_step_volt))) {
                    power[ip].drive.voltage_mv += (temp_step_volt);
                } else if (power[ip].drive.voltage_mv > (temp_target_volt + (temp_step_volt))) {
                    power[ip].drive.voltage_mv -= (temp_step_volt);
                } else {
                    power[ip].drive.voltage_mv = temp_target_volt;
                }
                PRINT((LOG_POWER|INFO), "power_drive_step_souce %d %d "NEWLINE, ip, power[ip].drive.current_ma);
            }
        } else {
            power[ip].drive.voltage_mv = temp_target_volt;
        }
    } else {
        power[ip].drive.voltage_mv = 5000;
        power[ip].drive.current_ma = 3000;
    }    

    uint16_t temp_adc_total_output_curr = 0;
    if (power[ip].drive.role == PORT_SOURCE) {
        for (uint8_t id = 0; id < PORT_NUM; id++) {
            if ((power[ip].status.port_status & (1 << id)) && (power[id].gate)) {
                temp_adc_total_output_curr += *adcval.port[id].imon_ma;
            }
        }
        power[ip].drive.adc_total_output_curr = temp_adc_total_output_curr;
        if (power[power[ip].status.source_port_id].target.cable_curr_add_volt_need) {
            power_cable_curr_add_volt_ctrl(ip, power[ip].drive.adc_total_output_curr);
        }
    } else {
        power[ip].cable_curr_add_volt.step = 0;
        power[ip].drive.adc_total_output_curr = 0;
    }

    // if((1)
    // // &&(!hal_analog_ndrv_is_en())
    // &&(settings_in_rom.power[ip].gate_turn_on_curr)
    // )
    // {
    //     power[ip].drive.current_ma = settings_in_rom.power[ip].gate_turn_on_curr * 50;
    // }
}




void power_set_drive_vinreg_voltage(uint8_t ip) {
    
    if (power[ip].drive.role == PORT_SINK) 
    {
        if(sys_ctrt.charge_port<PORT_NUM)
        {
            uint16_t temp_protocol_volt = power[sys_ctrt.charge_port].protocol.voltage_mv;
           
            if(temp_protocol_volt <= 5600) 
            {
                #if ENABLE_PORT_BYPASS
                if(bypass_ctrt.flag)
                {   
                    power[ip].drive.vinreg_voltage = 4800;
                }
                else
                {
                    power[ip].drive.vinreg_voltage = PORT_SINK_5000MV_VINREG_VOLTAGE;	
                }
                #else 
                power[ip].drive.vinreg_voltage = PORT_SINK_5000MV_VINREG_VOLTAGE;	
                #endif
            } 
            else if(temp_protocol_volt <= 9600) 
            {
                #if ENABLE_PORT_BYPASS
                if(bypass_ctrt.flag)
                {   
                    power[ip].drive.vinreg_voltage = 8600;
                }
                else
                {
                    power[ip].drive.vinreg_voltage = PORT_SINK_9000MV_VINREG_VOLTAGE;	
                }
                #else 
                power[ip].drive.vinreg_voltage = PORT_SINK_5000MV_VINREG_VOLTAGE;	
                #endif
            } 
            else 
            {
                if (temp_protocol_volt >= 20000)
                {
                    power[ip].drive.vinreg_voltage = PORT_SINK_20000MV_VINREG_VOLTAGE;
                }
                else if (temp_protocol_volt >= 15000)
                {
                    power[ip].drive.vinreg_voltage = PORT_SINK_15000MV_VINREG_VOLTAGE;
                }
                else if (temp_protocol_volt >= 12000)
                {
                    power[ip].drive.vinreg_voltage = PORT_SINK_12000MV_VINREG_VOLTAGE;
                }
                else if (temp_protocol_volt >= 9000)
                {
                    power[ip].drive.vinreg_voltage = PORT_SINK_9000MV_VINREG_VOLTAGE;
                }
                else if (temp_protocol_volt >= 5000)
                {
                    power[ip].drive.vinreg_voltage = PORT_SINK_5000MV_VINREG_VOLTAGE;
                }
            }
        }
    }
}

void power_set_drive_all(uint8_t ip) {
    power_set_drive_role(ip);
    power_set_drive_pstop(ip);    
    power_set_drive_cv(ip);
    power_set_drive_vinreg_voltage(ip);
}
void power_type_run(uint8_t ip) {
	uint8_t id;
    uint16_t temp_drive_volt;
    uint16_t temp_adc_curr;
    static uint16_t temp_volt[2];
    switch (settings_in_ram.hardware.power_type[ip]) {
        case POWER_TYPE_NONE:
            break;
#if defined(SC2006)
        case POWER_TYPE_FB1:
        case POWER_TYPE_FB2:
            id = settings_in_ram.hardware.power_type[ip] - POWER_TYPE_FB1;
            temp_adc_curr = power[ip].drive.adc_total_output_curr;
            temp_drive_volt = power[ip].drive.voltage_mv + power[ip].cable_curr_add_volt.val;
            temp_drive_volt = pid_loop(id, power[ip].drive.current_ma, temp_adc_curr, temp_drive_volt);
            if(temp_volt[id] != temp_drive_volt) {
                temp_volt[id] = temp_drive_volt;
                hal_dac_set_voltage_fb(id, temp_drive_volt);
            }
            break;
#endif
        case POWER_TYPE_IICM1:
#if ENABLE_8570_BMS || ENABLE_8580_BMS
            break;
#endif  
        case POWER_TYPE_IICM0:
        case POWER_TYPE_IICM2:
        case POWER_TYPE_IICM3:            
            id = settings_in_ram.hardware.power_type[ip] - POWER_TYPE_IICM0;
            if ((*adcval.battery_voltage > 2500) || (*adcval.port[ip].vpwr_mv > 2500)) {
                iicm_write_ctrl(id, ip);
                iicm_read_ctrl(id, ip);
            }            
            break;
        default:
            break;
    }
}

void power_init(void) {

}

void power_cc_cv_detect(uint8_t id) {
    if (!power[id].status.is_in_cc_status) {
        if (systick_state_keep(((power[id].target.voltage_mv > sys_api_get_info(id,SYS_INFO_VMON) + 200) &&
                                (ABS2(power[id].target.current_ma, sys_api_get_info(id,SYS_INFO_IMON)) < 200)),
                               &power[id].status.cc_det_timer, 100)) {
            power[id].status.is_in_cc_status = true;
            PRINT((LOG_POWER | INFO), "power[%d] is cc %d %d %d %d" NEWLINE, id, power[id].target.voltage_mv,
            power[id].target.current_ma, sys_api_get_info(id,SYS_INFO_VMON), sys_api_get_info(id,SYS_INFO_IMON));
        }
    } else {
        if (systick_state_keep((power[id].target.current_ma > sys_api_get_info(id,SYS_INFO_IMON) + 300),
                               &power[id].status.cc_det_timer, 100)) {
            power[id].status.is_in_cc_status = false;
            PRINT((LOG_POWER | INFO), "power[%d] is cv %d %d %d %d" NEWLINE, id, power[id].target.voltage_mv,
                power[id].target.current_ma, sys_api_get_info(id,SYS_INFO_VMON), sys_api_get_info(id,SYS_INFO_IMON));
        }
    }
}


// 电源控制部分。
void power_module(void) {
    function_loop(power_set_protocol_cv, PORT_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(power_voltage_change_ctrl, PORT_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(power_discharge_ctrl, PORT_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(power_cc_cv_detect, PORT_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(power_set_drive_all, PORT_NUM, (uint8_t*)settings_in_ram.hardware.power_type);
    function_loop(power_type_run, PORT_NUM, (uint8_t*)settings_in_ram.hardware.power_type);
    function_loop(power_set_gate, PORT_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(power_clamp_ctrl, PORT_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
}
