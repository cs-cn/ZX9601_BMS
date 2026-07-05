#include "all.h"

STRUCT_PORT port[PORT_NUM];
//STRUCT_MULTI_PORT multi_port;

void port_init(void) {
#if defined(SC2006)
    adcval.port[0].vpwr_mv = &adc_ctrl.value[ADC_VCSP1];
    adcval.port[0].vmon_mv = &adc_ctrl.value[ADC_VMONA];
    adcval.port[0].imon_ma = &adc_ctrl.value[ADC_CSNS1];
    adcval.port[1].vpwr_mv = &adc_ctrl.value[ADC_VCSP2];
    adcval.port[1].vmon_mv = &adc_ctrl.value[ADC_VMONB];
    adcval.port[1].imon_ma = &adc_ctrl.value[ADC_CSNS2];
    adcval.port[2].vpwr_mv = &adc_ctrl.value[ADC_VCSP2];
    adcval.port[2].vmon_mv = &adc_ctrl.value[ADC_VMONC];
    adcval.port[2].imon_ma = &adc_ctrl.value[ADC_LCSNS2];
    
    adcval.port[3].vpwr_mv = &adc_ctrl.value[ADC_VCSP2];
    //adcval.port[3].vmon_mv = &Zero;
    adcval.port[3].imon_ma = &adc_ctrl.value[ADC_LCSNS1];
    
    
    adcval.battery_voltage = &adc_ctrl.value[ADC_VBAT];

    adcval.dpdm[0].volt_dp = &adc_ctrl.value[ADC_DPA];
    adcval.dpdm[0].volt_dm = &adc_ctrl.value[ADC_DMA];
    
    adcval.dpdm[1].volt_dp = &adc_ctrl.value[ADC_DPB];
    adcval.dpdm[1].volt_dm = &adc_ctrl.value[ADC_DMB];
    
    adcval.dpdm[2].volt_dp = &adc_ctrl.value[ADC_DPC];
    adcval.dpdm[2].volt_dm = &adc_ctrl.value[ADC_DMC];
    
    adcval.dpdm[3].volt_dp = &adc_ctrl.value[ADC_DPC];
    adcval.dpdm[3].volt_dm = &adc_ctrl.value[ADC_DMC];
    
#elif SC2016
    adcval.port[0].vpwr_mv = &adc_ctrl.value[ADC_VPWR];
    adcval.port[0].vmon_mv = &adc_ctrl.value[ADC_VMONA];
    adcval.port[0].imon_ma = &adc_ctrl.value[ADC_IMONA];
    adcval.port[1].vpwr_mv = &adc_ctrl.value[ADC_VPWR];
    adcval.port[1].vmon_mv = &adc_ctrl.value[ADC_VMONB];
    adcval.port[1].imon_ma = &adc_ctrl.value[ADC_IMONB];
    adcval.port[2].vpwr_mv = &adc_ctrl.value[ADC_VPWR];
    adcval.port[2].vmon_mv = &adc_ctrl.value[ADC_VMONC];
    adcval.port[2].imon_ma = &adc_ctrl.value[ADC_IMONC];
    adcval.port[3].vpwr_mv = &adc_ctrl.value[ADC_VPWR];
    adcval.port[3].vmon_mv = &adc_ctrl.value[ADC_VMOND];
    adcval.port[3].imon_ma = &adc_ctrl.value[ADC_IMOND];
    adcval.battery_voltage = &adc_ctrl.value[ADC_VBAT];
    adcval.ibus_current    = &adc_ctrl.value[ADC_IBUS];
    adcval.battery_current = &adc_ctrl.value[ADC_IBAT];

    adcval.dpdm[0].volt_dp = &adc_ctrl.value[ADC_DPA];
    adcval.dpdm[0].volt_dm = &adc_ctrl.value[ADC_DMA];
    adcval.dpdm[1].volt_dp = &adc_ctrl.value[ADC_DPB];
    adcval.dpdm[1].volt_dm = &adc_ctrl.value[ADC_DMB];
    adcval.dpdm[2].volt_dp = &adc_ctrl.value[ADC_DPC];
    adcval.dpdm[2].volt_dm = &adc_ctrl.value[ADC_DMC];
    adcval.dpdm[3].volt_dp = &adc_ctrl.value[ADC_DPD];
    adcval.dpdm[3].volt_dm = &adc_ctrl.value[ADC_DMD];
#endif
    #if defined(SC2016)
    adcval.battery_current = &adc_ctrl.value[ADC_IBAT];
    #else
    adcval.battery_current = &iicm[0].read.battery_current;
    #endif
    // iicm[1].read.battery_voltage = 7000;
    for (uint8_t id = 0; id < PORT_NUM; id++) {
        if (settings_in_ram.hardware.port_type[id]) {
            port[id].set.src.power_share = port_power_share_get(id);
            port[id].set.src.usually_open = settings_in_rom.port[id].usually_open;
            PRINT((LOG_PORT | INFO), "port_init: %d %d %d " NEWLINE, id, port[id].set.src.power_share,
                  port[id].set.src.usually_open);
        }
    }
}

#if defined(SC2006)
void port_adc_configuration(void)
{
    static uint16_t Zero = 0;
    
    if(user_ports[3].port_mos_en)
    {
        adcval.port[3].vmon_mv = &adc_ctrl.value[ADC_VCSP2];
    }
    else
    {
        adcval.port[3].vmon_mv = &Zero;
    }
}
#endif



bool port_is_share_status(uint8_t id) {
    for (uint8_t i = 0; i < PORT_NUM; i++) {
        if ((1) && (i != id) && (PORT_SOURCE == port[i].out.steady_role) &&
            (settings_in_ram.hardware.port_power[i] == settings_in_ram.hardware.port_power[id])) {
            return true;
        }
    }
    return false;
}

bool port_power_share_get(uint8_t id) {
    for (uint8_t i = 0; i < PORT_NUM; i++) {
        if ((1) && (settings_in_ram.hardware.port_type[i]) &&
            (settings_in_ram.hardware.port_power[i] == settings_in_ram.hardware.port_power[id]) && (id != i)) {
            return true;
        }
    }
    return false;
}

bool port_charge_pd_ctrl(uint8_t id) {
    if (protocol_pd_out(id, PD_received_source_cap) == true) {
        protocol_pd_set(id, PD_received_source_cap, 0);
        port[id].in.state1 = 0;
        port[id].in.timer1 = 0;
        port[id].in.timer2 = 0;
        port[id].out.snk.shakehand_done = 0;
    }
    switch (port[id].in.state1) {
        case 0:
            if (protocol_pd_out(id, PD_pd_flag)) {
                if (systick_timeout(&port[id].in.timer1, 300)) {
                    PRINT((LOG_PORT | INFO), "port_charge_pd_ctrl_have_pd: %d " NEWLINE, id);
                    port[id].in.state1 = 1;
                }
            } else {
                if (systick_state_keep(((1)
                && (*adcval.port[id].vmon_mv > 4500)//兼容小米适配器
                ), &port[id].in.timer2, 1500)) {
                    PRINT((LOG_PORT | INFO), "port_charge_pd_ctrl_no_pd: %d " NEWLINE, id);
                    return true;
                }
            }
            break;
        case 1:
            // 需要判断返回值
            if((protocol_pd_out(id, PD_sink_pdo_count) == 1) &&
            ((protocol_pd_out(id, PD_sink_pdo0) & PDO_FIXED_COMM_CAP) || (protocol_pd_out(id, PD_sink_pdo0) & PDO_FIXED_DUAL_ROLE))) {
                if(protocol_typec_out(id, TYPEC_set_role) == CC_ROLE_DRP) {
                    pd_api_pwr_swap(id);
                    if(!port[id].set.src.enable || port[id].in.protect_lock) {
                        settings_in_ram.ctrl[id].port_hiccup = 1;
                    }
                }
                port[id].in.state1 = 2;
                port[id].out.snk.portable_device_flag = 1;
                PRINT((LOG_PORT | INFO), "port_charge_pd_ctrl_portable_device_flag: %d " NEWLINE, id);
            } else {
                uint8_t temp_result;
                uint8_t temp_type;
                uint8_t temp_protocol;
                temp_protocol = settings_in_ram.charge[id].handshake_priority[port[id].in.sink_shakehand_count];
                if(temp_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_PPS) {
                    temp_type = PDO_TYPE_APDO;
                } else {
                    temp_type = PDO_TYPE_FIXED;
                }
                temp_result = protocol_pd_request_pdo(id, temp_type, port[id].set.snk.request_voltage_mv, port[id].set.snk.request_current_ma);
                if(temp_result == true) {
                    protocol_pd_set(id, PD_volt_or_curr_update, 0);
                    port[id].in.state1 = 2;
                } else if(temp_result == 2) {//不支持PPS
                    PRINT((LOG_PORT | INFO), "port_charge_pd_ctrl_no_pps: %d " NEWLINE, id);
                    return true;
                }
            }
            // (protocol_pd_out(id, PD_current_ma) <= 100)
            break;
        case 2:
            if ((0)
            || systick_timeout(&port[id].in.timer1, 2000) 
            || protocol_pd_out(id, PD_volt_or_curr_update)
            ) {
                protocol_pd_set(id, PD_volt_or_curr_update, 0);
                port[id].in.state1 = 3;
            }
            break;
        case 3:
            port[id].out.snk.cv_update = true;
            port[id].out.snk.shakehand_done = 1;
            port[id].set.snk.temp_request_voltage_mv = port[id].set.snk.request_voltage_mv;
            port[id].out.snk.temp_watt_mw = settings_in_ram.charge[id].input_watt_pd;
            port[id].in.state1 = 4;

            PRINT((LOG_PORT | INFO), "port_charge_pd_ctrl_update: %d %d " NEWLINE, id, protocol_pd_out(id, PD_voltage_mv),
                  protocol_pd_out(id, PD_current_ma));
            break;
        case 4:
            if (port[id].out.snk.temp_watt_mw != settings_in_ram.charge[id].input_watt_pd) {
                port[id].in.state1 = 3;
            }
            if (protocol_pd_out(id, PD_volt_or_curr_update)) {
                protocol_pd_set(id, PD_volt_or_curr_update, 0);
                port[id].in.state1 = 3;
            }
            if (port[id].set.snk.temp_request_voltage_mv != port[id].set.snk.request_voltage_mv) {
                port[id].in.state1 = 1;
                port[id].out.snk.shakehand_done = 0;
            }
            break;

        default:
            port[id].in.state1 = 0;
            break;
    }
    return false;
}
bool port_charge_pps_ctrl(uint8_t id) {
    return false;
}
bool port_charge_qc20_ctrl(uint8_t id) {
    switch (port[id].in.state1) {
        case 0:
            port[id].out.dpdm_en = 1;
            port[id].out.dpdm_dir = 0;
            port[id].out.dpdm_rerun = 1;
            port[id].out.dpdm_protocol_en = DPDM_IN_EN_BC12 | DPDM_IN_EN_QC20;
            port[id].in.state1 = 1;
            break;
        case 1:
            if (systick_timeout(&port[id].in.timer1, 2000) || qc_api_snk_get_ready(id)) {
                if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE) >= IN_HVDCP) {
                    port[id].in.state1 = 2;
                } else {
                    port[id].in.state1 = 14;
                }
            }
            break;
        case 2:
            if (port[id].set.snk.request_voltage_mv == 20000) {
                qc_api_snk_set_vol_curr(id, 20000, 1000);
                port[id].in.state1 = 10;
            } else if (port[id].set.snk.request_voltage_mv == 12000) {
                qc_api_snk_set_vol_curr(id, 12000, 1500);
                port[id].in.state1 = 11;
            } else if (port[id].set.snk.request_voltage_mv == 9000) {
                qc_api_snk_set_vol_curr(id, 9000, 2000);
                port[id].in.state1 = 12;
            } else // if(port[id].set.snk.request_voltage_mv == 5000)
            {
                qc_api_snk_set_vol_curr(id, 5000, 3000);
                port[id].in.state1 = 13;
            }
            break;
        case 10: // 20V
            if (*adcval.port[id].vmon_mv > 18000) {
                port[id].in.state1 = 14;
            }
            if (systick_timeout(&port[id].in.timer1, 300)) {
                qc_api_snk_set_vol_curr(id, 12000, 1500);
                port[id].in.state1 = 11;
            }
            break;
        case 11: // 12V
            if (*adcval.port[id].vmon_mv > 11000) {
                port[id].in.state1 = 14;
            }
            if (systick_timeout(&port[id].in.timer1, 300)) {
                qc_api_snk_set_vol_curr(id, 9000, 2000);
                port[id].in.state1 = 12;
            }
            break;
        case 12: // 9V
            if (*adcval.port[id].vmon_mv > 8000) {
                port[id].in.state1 = 14;
            }
            if (systick_timeout(&port[id].in.timer1, 300)) {
                qc_api_snk_set_vol_curr(id, 5000, 3000);
                port[id].in.state1 = 13;
            }
            break;
        case 13: // 5V
            if (*adcval.port[id].vmon_mv > 4600) {
                port[id].in.state1 = 14;
            }
            if (systick_timeout(&port[id].in.timer1, 300)) {
                port[id].in.state1 = 14;
            }
            break;
        case 14: // ok
            port[id].set.snk.temp_request_voltage_mv = port[id].set.snk.request_voltage_mv;
            port[id].out.snk.temp_watt_mw = settings_in_ram.charge[id].input_watt_dpdm;
            port[id].out.snk.cv_update = true;
            port[id].out.snk.shakehand_done = 1;
            PRINT((LOG_PORT | INFO), "port_charge_qc20_ctrl: %d %d " NEWLINE, id, port[id].set.snk.request_voltage_mv);
            port[id].in.state1 = 15;
            break;
        case 15:
            if (port[id].out.snk.temp_watt_mw != settings_in_ram.charge[id].input_watt_dpdm) {
                port[id].in.state1 = 14;
            }
            if (port[id].set.snk.temp_request_voltage_mv != port[id].set.snk.request_voltage_mv) {
                port[id].in.state1 = 1;
                port[id].out.snk.shakehand_done = 0;
            }
            break;
        default:
            port[id].in.state1 = 0;
            break;
    }
    return false;
}
bool port_charge_qc30_ctrl(uint8_t id) {
    return false;
}

bool port_charge_bc12_ctrl(uint8_t id) {
    switch (port[id].in.state1) {
        case 0:
            port[id].in.state1 = 1;
            break;
        case 1:
            port[id].out.dpdm_en = 1;
            port[id].out.dpdm_dir = 0;
            port[id].out.dpdm_rerun = 1;
            port[id].out.dpdm_protocol_en = DPDM_IN_EN_BC12;
            port[id].in.state1 = 2;
            break;
        case 2:
            if (systick_timeout(&port[id].in.timer1, 2000) || bc12_api_snk_get_ready(id)) {
                port[id].in.state1 = 3;
                if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE) == IN_SDP) {
                    port[id].out.snk.type_bc12 = IN_SDP;
                } else if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE) == IN_CDP) {
                    port[id].out.snk.type_bc12 = IN_CDP;
                } else if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE) == IN_DCP) {
                    port[id].out.snk.type_bc12 = IN_DCP;
                } else {
                    port[id].out.snk.type_bc12 = 0;
                }
                PRINT((LOG_PORT | INFO), "port_charge_bc12_ctrl: %d %d %d " NEWLINE, id, port[id].out.snk.type_bc12,
                protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE));
            }
            break;
        case 3:
            return true;
        default:
            port[id].in.state1 = 0;
            break;
    }
    return false;
}

bool port_charge_ufcs_ctrl(uint8_t id) {
    switch (port[id].in.state1) {
        case 0:
            port[id].in.state1 = 1;
            break;
        case 1:
            port[id].out.dpdm_en = 1;
            port[id].out.dpdm_dir = 0;
            port[id].out.dpdm_rerun = 1;
            port[id].out.dpdm_protocol_en = DPDM_IN_EN_BC12 | DPDM_IN_EN_UFCS;
            port[id].in.state1 = 2;
            break;
        case 2:
#if UFCS_IN
            if ((protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE) == IN_UFCS) && ufcs_api_snk_get_ready(id) ) {
                port[id].out.snk.type_bc12 = IN_UFCS;
                port[id].in.timer1 = 0;
                port[id].in.state1 = 3;
            }
            if (systick_timeout(&port[id].in.timer1, (qc_api_snk_get_ready(id)?(500):(7000)))) {
                PRINT((LOG_PORT | INFO), "port_charge_ufcs_timeout: %d %d %d " NEWLINE, id, protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE));
                port[id].out.dpdm_en = 0;
                return true;
            }
            break;
        case 3:
            if (systick_timeout(&port[id].in.timer1, 100)) {
                protocol_dpdm_set(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE,0);
                port[id].in.state1 = 4;
            }
            break;
        case 4: {
            struct src_cap_s* src_cap_ptr = 0;
            struct ufcs_protocol_s* ufcs_port_ptr = 0;

            ufcs_api_get_port_data(id, (struct ufcs_protocol_s*)&ufcs_port_ptr);
            PRINT((LOG_PORT | INFO), "port get pdo num:%d" NEWLINE, ufcs_port_ptr->src_pdo_num);

            ufcs_api_snk_get_src_cap(id, (struct src_cap_s*)&src_cap_ptr);
            for (uint8_t i = 0; i < ufcs_port_ptr->src_pdo_num; i++) {
                PRINT((LOG_PORT|INFO), "port src_cap%d, %d,%d,%d,%d"NEWLINE,i,
                src_cap_ptr->max_vol,src_cap_ptr->min_vol,
                src_cap_ptr->max_cur,src_cap_ptr->min_cur);
                src_cap_ptr++;
            }
            uint16_t temp_request_volt;
            uint16_t temp_request_curr;
            temp_request_volt = port[id].set.snk.request_voltage_mv;
            temp_request_curr = 3000;
            
            if(ufcs_api_snk_request(id, temp_request_volt, temp_request_curr)) {
                port[id].in.state1 = 5;
            }
            }
            break;
        case 5:
            if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE)) {
                protocol_dpdm_set(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE,0);
                port[id].in.state1 = 6;
            }   
            break;
        case 6:
            port[id].set.snk.temp_request_voltage_mv = port[id].set.snk.request_voltage_mv;
            port[id].out.snk.temp_watt_mw = settings_in_ram.charge[id].input_watt_ufcs;
            port[id].out.snk.cv_update = true;
            port[id].out.snk.shakehand_done = 1;
            PRINT((LOG_PORT | INFO), "port_charge_afcp_ctrl: %d %d " NEWLINE, id, port[id].set.snk.request_voltage_mv);
            port[id].in.state1 = 7;
		case 7:
			if (port[id].set.snk.temp_request_voltage_mv != port[id].set.snk.request_voltage_mv) {
                port[id].in.state1 = 4;
                port[id].out.snk.shakehand_done = 0;
            }
            if (port[id].out.snk.temp_watt_mw != settings_in_ram.charge[id].input_watt_ufcs) {
                port[id].in.state1 = 6;
                port[id].out.snk.shakehand_done = 0;
            }
            //Prevent underlying automatic actions
            if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE)) {
                protocol_dpdm_set(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE,0);
                port[id].in.state1 = 6;
            }
            break;
#endif
        default:
            port[id].in.state1 = 0;
            break;
    }
    return false;
}

bool port_charge_afcp_ctrl(uint8_t id) {
#if SCP_IN
    uint8_t in_state;
    uint16_t temp_max_power;
    uint16_t temp_max_volt;
    uint16_t temp_max_curr;
    static uint8_t temp_seg_a5[2];
    if ((port[id].set.snk.request_voltage_mv < 5500)) {
        port[id].out.dpdm_en = 0;
        return true;
    }
    
    switch (port[id].in.state1) {
        case 0:
            port[id].in.state1 = 1;
            break;
        case 1:
            port[id].out.dpdm_en = 1;
            port[id].out.dpdm_dir = 0;
            port[id].out.dpdm_rerun = 1;
            port[id].out.dpdm_protocol_en = DPDM_IN_EN_BC12 | DPDM_IN_EN_SCP;
            port[id].in.state1 = 2;
            break;
        case 2:
            // struct scp_adap_info *scp_src_cap;
            // afcp_api_snk_get_src_cap(id, (struct scp_adap_info*)&scp_src_cap);
            // temp_max_power = scp_src_cap->max_power;
            temp_max_power = afcp_ctrl[id].scp_adapter.max_power;
            temp_max_volt = afcp_ctrl[id].scp_adapter.max_vout_mv;
            in_state =protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE);
            if ((afcp_api_snk_get_ready(id))
            && (in_state == IN_SCP) && (temp_max_power > 27) && (temp_max_volt > 6000)) {
                    port[id].out.snk.type_bc12 = in_state;
                    port[id].in.timer1 = 0;
                    port[id].in.state1 = 3;
                    PRINT((LOG_PORT | INFO), "port_charge_afcp_entry: %d %d %d " NEWLINE, id, in_state, temp_max_power);
            }
            if (((temp_max_power < 27)&&(temp_max_power > 0)) || 
            ((temp_max_volt < 6000) && ((temp_max_volt > 0))) ||
            systick_timeout(&port[id].in.timer1, (qc_api_snk_get_ready(id)?(500):(7500)))) {
                PRINT((LOG_PORT | INFO), "port_charge_afcp_timeout: %d %d %d " NEWLINE, id, in_state, temp_max_power);
                port[id].out.dpdm_en = 0;
                return true;
            }
            break;
        case 3:
            if (systick_timeout(&port[id].in.timer1, 100)) {
                protocol_dpdm_set(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE,0);
                port[id].in.state1 = 4;
            }
            break;
        case 4:
            temp_max_volt = MIN(port[id].set.snk.request_voltage_mv, afcp_ctrl[id].scp_adapter.max_vout_mv);
            if(afcp_ctrl[id].scp_adapter.seg_a5 & 0x01) {
                temp_max_curr = (uint16_t)(afcp_ctrl[id].scp_adapter.max_power*((afcp_ctrl[id].scp_adapter.seg_a5>>1)&0X07))>>3;
                temp_max_curr = (uint32_t)temp_max_curr*1000000/temp_max_volt;
            } else {
                temp_max_curr = 6600;
            }
            if (afcp_api_snk_set_request(id, temp_max_volt, temp_max_curr)) {
                port[id].in.state1 = 5;
            }
            break;
        case 5:
            if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE)) {
                protocol_dpdm_set(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE,0);
                port[id].in.state1 = 6;
            }            
            break;
        case 6:
            port[id].set.snk.temp_request_voltage_mv = port[id].set.snk.request_voltage_mv;
            port[id].out.snk.temp_watt_mw = settings_in_ram.charge[id].input_watt_afcp;
            port[id].out.snk.cv_update = true;
            port[id].out.snk.shakehand_done = 1;
            PRINT((LOG_PORT | INFO), "port_charge_afcp_ctrl: %d %d " NEWLINE, id, port[id].set.snk.request_voltage_mv);
            port[id].in.state1 = 7;
            temp_seg_a5[id] = afcp_ctrl[id].scp_adapter.seg_a5;
		case 7:
			if (port[id].set.snk.temp_request_voltage_mv != port[id].set.snk.request_voltage_mv) {
                port[id].in.state1 = 4;
                port[id].out.snk.shakehand_done = 0;
            }
            if (port[id].out.snk.temp_watt_mw != settings_in_ram.charge[id].input_watt_afcp) {
                port[id].in.state1 = 6;
                port[id].out.snk.shakehand_done = 0;
            }
            if(temp_seg_a5[id] != afcp_ctrl[id].scp_adapter.seg_a5) {
                port[id].in.state1 = 4;
                port[id].out.snk.shakehand_done = 0;
            }
            //Prevent underlying automatic actions
            if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE)) {
                protocol_dpdm_set(id,SYS_DPDM_EVENT_SET_PD_CV_UPDATE,0);
                port[id].in.state1 = 6;
            }
            break;
        default:
            port[id].in.state1 = 0;
            break;
    }
    return false;
#else
    return true;
#endif
}

bool port_charge_hvdcp_ctrl(uint8_t id) {
    switch (port[id].in.state1) {
        case 0:
            if (port[id].out.snk.type_bc12 == IN_DCP) {
                port[id].in.state1 = 1;
            } else {
                return true;
            }
            break;
        case 1:
            qc_api_snk_set_vol_curr(id, 5000, 3000);
            dpdm_protocol_enable(id, (1 << 11) | (1 << 0)); // bc1.2 + qc2
            port[id].in.state1 = 2;
            break;
        case 2:
            if (systick_timeout(&port[id].in.timer1, 1500) || qc_api_snk_get_ready(id)) {
                port[id].in.state1 = 3;
                if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE) == IN_QC2_5V) {
                    port[id].out.snk.type_hvdcp = 1;
                } else {
                    port[id].out.snk.type_hvdcp = 0;
                }
                PRINT((LOG_PORT | INFO), "port_charge_hvdcp_ctrl: %d %d %d " NEWLINE, id, port[id].out.snk.type_hvdcp,
                protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE));
            }
            break;
        case 3:
            return true;
        default:
            port[id].in.state1 = 0;
            break;
    }
    return false;
}

bool port_charge_protocol_sel(uint8_t id, uint8_t protocol) {
    if (protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_NONE) {
        return false;
    }
    switch (protocol) {
        case PORT_TYEPC_SINK_PROTOCOL_SEL_PD:
            return port_charge_pd_ctrl(id);
        case PORT_TYEPC_SINK_PROTOCOL_SEL_PPS:
            return port_charge_pd_ctrl(id);
        case PORT_TYEPC_SINK_PROTOCOL_SEL_UFCS:
            return port_charge_ufcs_ctrl(id);
        case PORT_TYEPC_SINK_PROTOCOL_SEL_QC20:
            return port_charge_qc20_ctrl(id);
        case PORT_TYEPC_SINK_PROTOCOL_SEL_QC30:
            return port_charge_qc30_ctrl(id);
        case PORT_TYEPC_SINK_PROTOCOL_SEL_AFCP:
            return port_charge_afcp_ctrl(id);
        case PORT_TYEPC_SINK_PROTOCOL_SEL_BC12:
            return port_charge_bc12_ctrl(id);
        case PORT_TYEPC_SINK_PROTOCOL_SEL_HVDCP:
            return port_charge_hvdcp_ctrl(id);
        default:
            return false;
    }
}

void port_charge_non_standard_det(uint8_t id) {
    static uint8_t temp_state[PORT_NUM];
    static uint16_t temp_timer[PORT_NUM];
    if (!settings_in_ram.charge[id].non_standard_en) {
        return;
    }
    switch (temp_state[id]) {
        case 0:
            port[id].out.snk.non_standard_flag = 0;
            if (systick_state_keep(((1)
            && (PORT_NONE == protocol_typec_out(id, TYPEC_role))
            && (*adcval.port[id].vmon_mv > 4700)
            ), &temp_timer[id], 1000)) {
                temp_state[id] = 1;
            }
            break;
        case 1:
            port[id].out.role = PORT_SINK;
            port[id].out.snk.non_standard_flag = 1;
            port[id].out.snk.cv_update = true;
            temp_state[id] = 2;
            break;
        case 2:
            //
            #if ENABLE_SOFT_PROJECT
            port[id].out.gate = ((protect[id].software_ovp1 || protect[id].software_ovp2) ? (0) : (1));
            #else
            port[id].out.gate = 1; 
            #endif

            if (settings_in_ram.hardware.port_type[id] == PORT_TYPE_ACDC) {
                port_charge_request_volt_ctrl(id);
#if defined(SC2006)
                hal_dac_set_voltage(settings_in_ram.charge[id].acdc_fb_sel - 1, port[id].set.snk.request_voltage_mv);
#endif
            }

            if (systick_state_keep(((0)
            || (*adcval.port[id].vmon_mv < 4300)
            ), &temp_timer[id], 100)) {
                port[id].out.role = PORT_NONE;
                temp_state[id] = 0;
            }
            if ((PORT_NONE != protocol_typec_out(id, TYPEC_role))) {
                port[id].out.role = PORT_NONE;
                temp_state[id] = 0;
            }
            break;
        default:
            break;
    }
}

void port_charge_request_volt_ctrl(uint8_t id) {
    
    #if ENABLE_PORT_BYPASS
    
    uint8_t temp_power_output_num = 0;

    temp_power_output_num = power[settings_in_ram.hardware.port_power[id]].status.port_source_num;
    
    if(temp_power_output_num)
    {
        bypass_ctrt.flag = 1;
    }

    if (port_work_one_chg_wireless())
    {
        bypass_ctrt.flag = 2;
    }


    if (bypass_ctrt.flag == 1)
    {
        port[id].set.snk.request_voltage_mv = 5000;
    }else if (bypass_ctrt.flag == 2)
    {
        port[id].set.snk.request_voltage_mv = 9000;
    }else{
        uint8_t temp_running_protocol = settings_in_ram.charge[id].handshake_priority[port[id].in.sink_shakehand_count];
        if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_PD) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_pd * 100;
        } else if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_PPS) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_pps * 100;
        } else if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_QC20) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_dpdm * 100;
        } else if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_UFCS) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_ufcs * 100;
            port[id].set.snk.request_current_ma = 3000;//settings_in_ram.charge[id].input_volt_ufcs * 100;
        } else if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_AFCP) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_afcp * 100;
            port[id].set.snk.request_current_ma = 3000;//settings_in_ram.charge[id].input_volt_afcp * 100;
        } else {
            port[id].set.snk.request_voltage_mv = 5000;           
        } 
    }
    #else
     uint8_t temp_running_protocol = settings_in_ram.charge[id].handshake_priority[port[id].in.sink_shakehand_count];
        if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_PD) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_pd * 100;
        } else if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_PPS) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_pps * 100;
        } else if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_QC20) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_dpdm * 100;
        } else if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_UFCS) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_ufcs * 100;
            port[id].set.snk.request_current_ma = 3000;//settings_in_ram.charge[id].input_volt_ufcs * 100;
        } else if (temp_running_protocol == PORT_TYEPC_SINK_PROTOCOL_SEL_AFCP) {
            port[id].set.snk.request_voltage_mv = settings_in_ram.charge[id].input_volt_afcp * 100;
            port[id].set.snk.request_current_ma = 3000;//settings_in_ram.charge[id].input_volt_afcp * 100;
        } else {
            port[id].set.snk.request_voltage_mv = 5000;           
        } 
    #endif  
}

void port_acdc_ctrl(uint8_t id) {
    port_charge_non_standard_det(id);
}


void port_set_curr_offset(uint8_t id) {
#if defined(SC2006)
    if(!port[id].in.first_poweron) {
        adcval.port[id].imon_ma_offset = *adcval.port[id].imon_ma;
    }
    smooth_unit(*adcval.port[id].imon_ma, &adcval.port[id].imon_ma_offset, 8);
    if(adcval.port[id].imon_ma_offset > 100) {
        adcval.port[id].imon_ma_offset = 100;
    }
#endif
}

void port_micro_ctrl(uint8_t id) {
    switch (port[id].in.state) {
        case PORT_MICRO_INIT:
            port[id].out.gate = 0;
            port[id].out.role = PORT_NONE;
            port[id].out.dpdm_en = 0;
            port[id].out.src.dpdm_indet_en = 0;
            // memset(port[id].in, 0, sizeof(port[id].in));
            port[id].in.state2 = 0;
            port[id].in.timer2 = 0;
            port[id].in.state1 = 0;
            port[id].in.timer1 = 0;
            port[id].in.timer = 0;
            if (port[id].set.src.enable) {
                port[id].in.state = PORT_MICRO_CHECK_PLUG_IN;
            } else {
                port[id].in.protect_lock = 0;
            }
            break;
        case PORT_MICRO_CHECK_PLUG_IN:
            if (systick_state_keep(((1)
            && (*adcval.port[id].vmon_mv > 4500)
            ), &port[id].in.timer, 500)) {
                port[id].in.state = PORT_MICRO_SHAKEHAND_0;
            }
            break;
        case PORT_MICRO_SHAKEHAND_0:
            if (port_charge_protocol_sel(
                    id, settings_in_ram.charge[id].handshake_priority[port[id].in.sink_shakehand_count])) {
                port[id].in.state1 = 0;
                port[id].in.timer1 = 0;
                port[id].in.sink_shakehand_count++;
            }
            if (port[id].in.sink_shakehand_count > 5) {
                port[id].in.state = PORT_MICRO_SHAKEHAND_END;
            }
            break;
        case PORT_TYEPC_SINK_SHAKEHAND_END:
            if (systick_state_keep(((1)
            && (*adcval.port[id].vmon_mv < 4500)
            ), &port[id].in.timer, 500)) {
                port[id].in.state = PORT_MICRO_INIT;
            }
            break;
        default:
            port[id].in.state = 0;
            break;
    }
}

void port_usba_hiccup(uint8_t id) {
    port[id].out.role = PORT_NONE;
    port[id].out.gate = 0;
    port[id].out.dpdm_en = 0;
    port[id].in.protect_lock = 0;
    port[id].in.state = PORT_USBA_HICCUP;
    
    #if ENABLE_SOFT_PROJECT
    user_protect_ignore_fun(); 
    #endif
    
    PRINT((LOG_PORT | INFO), "usba_hiccup: %d " NEWLINE, id);
}

/*
输入：
*port[id].vpwr_mv：判断安全电压
*port[id].vmon_mv：插入检测
*port[id].imon_ma：轻载检测
 */
void port_usba_ctrl(uint8_t id) {
    
    port[id].set.src.enable = (1)&&
                              #if ENABLE_USER_NTC
                              (!sys_ctrt.discharge_OTP)&&
                              (!sys_ctrt.discharge_UTP)&&
                              #endif  
                              (!sys_bat.cut_off);

    if (!port[id].set.src.enable) {
        port[id].in.state = PORT_USBA_INIT;
    }

    switch (port[id].in.state) {
        case PORT_USBA_INIT:
            port[id].out.gate = 0;
            port[id].out.role = PORT_NONE;
            port[id].out.dpdm_en = 0;
            port[id].out.dpdm_dir = 0;
            port[id].out.src.dpdm_indet_en = 1;
            port[id].out.src.vbus_indet_en = 1;
            settings_app.port[id].hiccup_trig = 0;
            if (port[id].set.src.enable) {
                port[id].in.state2 = 0;
                port[id].in.timer2 = 0;
                port[id].in.state1 = 0;
                port[id].in.timer1 = 0;
                port[id].in.timer = 0;
                port[id].in.light_load_flag = 0;
                port[id].in.state = PORT_USBA_DELAY_CHECK_PLUG_IN;
            } else {
                port[id].in.protect_lock = 0;
            }
            break;
        case PORT_USBA_DELAY_CHECK_PLUG_IN:
            port[id].out.src.dpdm_indet_en = 1;
            port[id].out.src.vbus_indet_en = 1;
            //等虚压上稳定
            if (systick_timeout(&port[id].in.timer, 500)) {
                port[id].in.indet_vmon_offset = *adcval.port[id].vmon_mv;
                port[id].in.state = PORT_USBA_CHECK_PLUG_IN;
            }
            
            break;
        case PORT_USBA_CHECK_PLUG_IN:
            // if(!port[id].in.first_poweron)//第一次上电时共享USBA的VBUS_MON被拉低了，就直接打开。场情为共享时A\C口都有插着，再上电，要求两个端口都能要打开。
            // {
            //     port[id].in.first_poweron = 1;
            //     port[id].in.state1 = 1;
            // }
        
            #if ENABLE_USER_KEY
            if ((key[0].flag == KEY_1P)) {
                port_usba_hiccup(id);
            }
            #endif
            // smooth_unit(*adcval.port[id].vmon_mv, &port[id].in.indet_vmon_offset, 16);
            // if (port[id].in.indet_vmon_offset > 2700) {
            //     port[id].in.indet_vmon_offset = 2700;
            // }
            // indet
            if(settings_in_rom.port[id].single_mos) {
                if((*adcval.port[id].vpwr_mv + 0) < settings_in_rom.port[id].insert_vbus_high*100) {
                    port[id].in.state1 = 0;
                    port[id].in.timer1 = 0;
                }
            }
            if ((0)
                // vbus indet
                || ( (1)
                     && (settings_in_rom.port[id].insert_vbus_high)          
                     && (sys_edge_is_falling(&port[id].in.state1, &port[id].in.timer1, 
                        (!port[id].out.src.vbus_indet_flag), 
                        (port[id].out.src.vbus_indet_flag && (*adcval.port[id].vmon_mv < 2000)))))
                // dpdm indet
                || ( (1)
                     && (settings_in_rom.port[id].insert_dpdm_high)
                     && (sys_edge_is_falling(&port[id].in.state2, &port[id].in.timer2, 
                        !port[id].out.src.dpdm_indet_flag, port[id].out.src.dpdm_indet_flag)))
                //vbus offset indet
                // || (systick_state_keep((1)
                //     && (settings_in_rom.port[id].insert_vbus_high)
                //     && ((*adcval.port[id].vpwr_mv + 2) > settings_in_rom.port[id].insert_vbus_high*100)
                //     && ((*adcval.port[id].vmon_mv + 500) < port[id].in.indet_vmon_offset)
                //     , &port[id].in.timer, 100))
            ) {
                port[id].in.state = PORT_USBA_CHECK_SAFE5V;
            }
            //常开&共享的端口，在共享的端口拔出了就变回常开，自动打开输出
            // 常开&共享的端口，如果是已有下拉，表示有设备插在端口，就提前标志是轻，省去轻载检测时间，让C口突然插入能马上不是共享状态，马上有高压快充。
            if ((port[id].set.src.usually_open) && (port[id].set.src.power_share) 
                && (!port[id].in.protect_lock) && (!port_is_share_status(id))) {
                if ((*adcval.port[id].vmon_mv > 2000)) {
                    port[id].in.light_load_flag = 1;
                }
                port[id].in.state = PORT_USBA_CHECK_SAFE5V;
                port[id].in.timer1 = 0;
            }
            break;
        case PORT_USBA_CHECK_SAFE5V:
            port[id].out.role = PORT_SOURCE;
            port[id].in.protect_lock = 0;
            port[id].out.src.dpdm_indet_en = 0;
            port[id].out.src.vbus_indet_en = 0;
            port[id].out.dpdm_en = 1;
            port[id].out.dpdm_dir = 1;
            if (systick_state_keep(((1) 
            && (*adcval.port[id].vpwr_mv > PORT_OPEN_MIN_VOLT)
            && (*adcval.port[id].vpwr_mv < PORT_OPEN_MAX_VOLT)
            && (*adcval.port[id].vmon_mv < PORT_OPEN_MIN_VOLT)
            ),&port[id].in.timer, PORT_SOURCE_SAFE_5V_TIME)) {
                port[id].in.timer1 = 0; // 在PORT_USBA_WORKING中清保护标志
                port[id].in.state = PORT_USBA_WORKING;
                port_set_curr_offset(id);
                port[id].in.first_poweron = 1;
            }
            if (systick_timeout(&port[id].in.timer1, 3000)) {
                port[id].in.state = PORT_USBA_INIT;
            }
            break;
        case PORT_USBA_WORKING: // 正式输出
            port[id].out.role = PORT_SOURCE;
            port[id].out.gate = 1;

            #if ENABLE_PORT_LIGHT_LOAD
                if(user_ports[id].light_load_flag)
                {
                    port[id].in.state = PORT_USBA_INIT;
                }   
            #endif

            // 保护检测
            #if ENABLE_SOFT_PROJECT
            if (protect[id].trig)
            {
                port[id].out.gate = 0;
         
                port[id].in.protect_lock = true;
                port[id].in.state = PORT_USBA_INIT;
            }
            #endif
            
            if(settings_app.port[id].hiccup_trig == 1) 
             {
                settings_app.port[id].hiccup_trig = 0;
                port_usba_hiccup(id);
            }
             
            #if ENABLE_MANUAL_SHUTDOWN
                if(sys_ctrt.manual_shutdown)
                {
                    port[id].in.protect_lock = true;
                    port[id].in.state = PORT_USBA_INIT;
                }
            #endif
         
            break;
        case PORT_USBA_HICCUP: // 注意保护是不把work_flag清0的。
            port[id].out.gate = 0;
            port[id].out.dpdm_en = 0;
            if (systick_state_keep(((1)
            // &&(*adcval.port[id].vpwr_mv > PORT_OPEN_MIN_VOLT)
            && (*adcval.port[id].vpwr_mv < PORT_OPEN_MAX_VOLT)
            && (*adcval.port[id].vmon_mv < PORT_OPEN_MIN_VOLT)
            ), &port[id].in.timer, settings_in_rom.port[id].hiccup_delay_time * 100)) {
                port[id].in.state = PORT_USBA_CHECK_SAFE5V;
                port[id].in.timer1 = 0;
            }
            break;
        default:
            port[id].in.state = 0;
            break;
    }
    // port[id].set.src.hiccup_trig = 0;
    // port[id].set.src.manual_off = 0;
}

void port_typec_hiccup(uint8_t id) {
    port[id].out.role = PORT_NONE;
    port[id].out.gate = 0;
    port[id].out.dpdm_en = 0;
    port[id].out.src.vbus_indet_en = 0;
    port[id].in.protect_lock = 0;
    port[id].in.state = PORT_TYPEC_HICCUP;
    port[id].in.timer = 0;
    
    #if ENABLE_SOFT_PROJECT
    user_protect_ignore_fun(); 
    #endif
    
    PRINT((LOG_PORT | INFO), "typec_hiccup: %d " NEWLINE, id);
}

void port_typec_ctrl(uint8_t id) {
    static uint8_t temp_port_en[PORT_NUM] = {0};

    port[id].set.src.enable = (1)&&
                              #if ENABLE_USER_NTC
                              (!sys_ctrt.discharge_OTP)&&
                              (!sys_ctrt.discharge_UTP)&&
                              #endif  

                              (!sys_bat.cut_off);

    switch (temp_port_en[id])
    {
    case 0:
        if ((!port[id].set.src.enable) && (port[id].in.state <= PORT_TYPEC_HICCUP)) {
            port[id].in.state = PORT_TYEPC_INIT;
            temp_port_en[id] = 1;
        }
        break;
    case 1:
        if ((port[id].set.src.enable) && (port[id].in.state <= PORT_TYPEC_HICCUP)) {
            port_typec_hiccup(id);
            temp_port_en[id] = 0;
        }
        break;
    default:
        break;
    }

    switch (port[id].in.state) {
        case PORT_TYEPC_INIT:
            port[id].out.gate = 0;
            port[id].out.role = PORT_NONE;
            port[id].out.dpdm_en = 0;
            port[id].out.src.dpdm_indet_en = 0;
            settings_app.port[id].hiccup_trig = 0;
            port[id].out.src.cc_dis = 0;
            // if(port[id].set.src.enable)
            {
                port[id].in.state2 = 0;
                port[id].in.timer2 = 0;
                port[id].in.state1 = 0;
                port[id].in.timer1 = 0;
                port[id].in.timer = 0;
                port[id].in.state = PORT_TYEPC_CHECK_PLUG_IN;
            }
            break;
        case PORT_TYEPC_CHECK_PLUG_IN:
            if (systick_state_keep(((1)
            && (!protocol_typec_out(id, TYPEC_role))
            && (protocol_typec_out(id, TYPEC_set_role) != CC_ROLE_DIS)
            ), &port[id].in.timer1, 500)) {
                port[id].in.protect_lock = 0;
                port[id].out.src.dpdm_indet_en = 0;
            }
            if (PORT_SINK == protocol_typec_out(id, TYPEC_role)) {
                port[id].out.src.dpdm_indet_en = 0;
                port[id].in.state = PORT_TYEPC_SINK_INIT;
                port[id].out.role = PORT_SINK;
            }
            if (port[id].set.src.enable) {
                if (!port[id].in.protect_lock) {
                    if (PORT_SOURCE == protocol_typec_out(id, TYPEC_role)) {
                        port[id].in.state = PORT_TYEPC_SOURCE_CHECK_SAFE5V;
                    }
                } else {
                    port[id].out.src.dpdm_indet_en = 1;
                    #if ENABLE_USER_KEY
                    // if ((key[0].flag == KEY_1P)) {
                    //     port_typec_hiccup(id);
                    // }
                    #endif
                    // if(port[id].out.src.dpdm_indet_en)
                    {
                        if ((settings_in_rom.port[id].insert_dpdm_high) &&
                            (sys_edge_is_falling(&port[id].in.state2, &port[id].in.timer2,
                                                 !port[id].out.src.dpdm_indet_flag,
                                                 port[id].out.src.dpdm_indet_flag))) {
                            port_typec_hiccup(id);
                        }
                    }
                }
            }

            break;
        case PORT_TYEPC_SOURCE_CHECK_SAFE5V:
            port[id].out.role = PORT_SOURCE;
            port[id].in.protect_lock = 0;
            port[id].out.src.dpdm_indet_en = 0;
            port[id].out.src.vbus_indet_en = 0;
            port[id].out.dpdm_en = 1;
            port[id].out.dpdm_dir = 1;
            if (systick_state_keep(((1)
            && (*adcval.port[id].vpwr_mv > PORT_OPEN_MIN_VOLT)
            && (*adcval.port[id].vpwr_mv < PORT_OPEN_MAX_VOLT)
            && (*adcval.port[id].vmon_mv < PORT_OPEN_MIN_VOLT)
            ), &port[id].in.timer, PORT_SOURCE_SAFE_5V_TIME)) // 这里搞10ms，不单单是安全电压去抖，也是让dpdm_indet_en、vbus_indet_en有时间关。不然可能会有兼容怕问题。
            {
                port[id].in.timer1 = 0; // 在PORT_TYEPC_SOURCE_WORKING中清保护标志
                port[id].in.state = PORT_TYEPC_SOURCE_WORKING;
                port_set_curr_offset(id);
                port[id].in.first_poweron = 1;
            }
            if (PORT_SOURCE != protocol_typec_out(id, TYPEC_role)) {
                port[id].in.state = PORT_TYEPC_INIT;
            }
            break;
        case PORT_TYEPC_SOURCE_WORKING: // 正式输出
            port[id].out.role = PORT_SOURCE;
            port[id].out.gate = 1;

            #if ENABLE_SOFT_PROJECT
            if (protect[id].trig)
            {
                port[id].out.gate = 0;
                port[id].in.protect_lock = true;
            }
            #endif
            
            if(settings_app.port[id].hiccup_trig == 1)
            {
                settings_app.port[id].hiccup_trig = 0;
                port_typec_hiccup(id);
            }
            
            #if ENABLE_MANUAL_SHUTDOWN
            if (sys_ctrt.manual_shutdown)
            {
                port[id].in.protect_lock = true;
            }
            #endif

            if (protocol_typec_out(id, TYPEC_role) != PORT_SOURCE){
                port[id].in.state = PORT_TYEPC_INIT;
            }
            
            #if ENABLE_PORT_LIGHT_LOAD
            if(user_ports[id].light_load_flag)
            {
                port[id].in.protect_lock = true;
            }
            #endif

            if (port[id].in.protect_lock) 
            {
                port[id].in.state = PORT_TYEPC_INIT;
            }
            break;
        case PORT_TYPEC_HICCUP:
            port[id].out.role = PORT_NONE;
            port[id].out.gate = 0;
            port[id].out.dpdm_en = 0;
            port[id].out.src.cc_dis = 1;
            if (systick_state_keep(((1)
            // &&(*adcval.port[id].vpwr_mv > PORT_OPEN_MIN_VOLT)
            // &&(*adcval.port[id].vpwr_mv < PORT_OPEN_MAX_VOLT)
            // &&(*adcval.port[id].vmon_mv < PORT_OPEN_MIN_VOLT)
            ), &port[id].in.timer, settings_in_rom.port[id].hiccup_delay_time * 100)) {
                port[id].in.state = PORT_TYEPC_INIT;
            }
            break;
        case PORT_TYEPC_SINK_INIT:
            port[id].out.role = PORT_SINK;
            port[id].in.sink_shakehand_count = 0;
            port[id].in.timer = 0;            
            port[id].out.snk.shakehand_done = 0;
            port[id].out.snk.cv_update = true;
            port[id].in.state = PORT_TYEPC_SINK_SHAKEHAND_0;
            break;

        case PORT_TYEPC_SINK_SHAKEHAND_0:
            port_charge_request_volt_ctrl(id);
            if (port_charge_protocol_sel(
                    id, settings_in_ram.charge[id].handshake_priority[port[id].in.sink_shakehand_count])) {
                port[id].in.state1 = 0;
                port[id].in.timer1 = 0;
                port[id].in.timer2 = 0;
                port[id].in.sink_shakehand_count++;
                PRINT((LOG_PORT | INFO), "port_charge_protocol_sel: %d %d " NEWLINE, id,
                      port[id].in.sink_shakehand_count);
            }
                    
            #if ENABLE_SOFT_PROJECT
            port[id].out.gate = ((protect[id].software_ovp1 || protect[id].software_ovp2
            || port[id].out.snk.portable_device_flag) ? (0) : (1));
            #else 
            port[id].out.gate = (port[id].out.snk.portable_device_flag) ? (0) : (1);
            #endif
            
            
            
            
            if (PORT_SINK != protocol_typec_out(id, TYPEC_role)) {
                port[id].out.gate = 0;
                port[id].out.dpdm_en = 0;
                port[id].out.src.dpdm_indet_en = 0;
                port[id].out.snk.portable_device_flag = 0;
                port[id].in.state = PORT_TYEPC_INIT;
            }
            break;
        case PORT_TYEPC_SINK_SHAKEHAND_END:

            break;
        default:
            port[id].in.state = 0;
            break;
    }
    
    
    static uint16_t temp_hiccup_timer[PORT_NUM] = {0};
    if (systick_state_keep(((1)
    && (settings_in_ram.ctrl[id].port_hiccup)
    ), &temp_hiccup_timer[id], settings_in_rom.port[id].hiccup_delay_time * 100)) {
        settings_in_ram.ctrl[id].port_hiccup = 0;
    }
    if(!port[id].set.src.enable || port[id].in.protect_lock ||
    (protocol_typec_out(id, TYPEC_set_role) != CC_ROLE_DRP)) {
        protocol_pd_set(id, PD_sink_not_suport_dr_swap, 1);
    } else {
        protocol_pd_set(id, PD_sink_not_suport_dr_swap, 0);
    }
    // port[id].set.src.hiccup_trig = 0;
    // port[id].set.src.manual_off = 0;
}

void port_set_steady_role_typec(uint8_t id) {
    static uint32_t out_port_time = 0;
    // 端口稳定状态，用于多口功率分配，system_port[id].out.role是实时状态，用于电源快速控制。
    if (port[id].out.steady_role) {
        if (systick_state_keep((!port[id].out.role), &port[id].in.steady_work_timer,
                               ((port[id].out.steady_role == PORT_SINK)?(0):
                               (settings_in_rom.port[id].keep_steady_time * 100)))) {
            port[id].out.steady_role = PORT_NONE;
        }
    } else {
        if (port[id].out.role) {
            port[id].in.steady_work_timer = 0;
            port[id].out.steady_role = port[id].out.role;
        }
    }

    if(port[id].out.role != PORT_NONE && port[id].out.steady_role != PORT_NONE)
    {
        if(systick_state_keep_32(port[id].out.role != port[id].out.steady_role,&out_port_time,1000))
        {
            port[id].out.steady_role = PORT_NONE;
        }
    }
}

void port_set_steady_role_usba(uint8_t id) {
    // 端口稳定状态，用于多口功率分配，system_port[id].out.role是实时状态，用于电源控制。
    if (port[id].out.steady_role) {
        if (port[id].set.src.usually_open) {
            if (port[id].set.src.power_share) {
                if (systick_state_keep(((PORT_SOURCE != port[id].out.role) || (port[id].in.light_load_flag)),
                                       &port[id].in.steady_work_timer,
                                       settings_in_rom.port[id].keep_steady_time * 100)) {
                    port[id].out.steady_role = 0;
                }
            } else {
                if (systick_state_keep((((*adcval.port[id].vpwr_mv) * (*adcval.port[id].imon_ma)) <
                                        settings_in_rom.port[id].usba_not_work_watt * 10 * 1000),
                                       &port[id].in.steady_work_timer,
                                       settings_in_rom.port[id].keep_steady_time * 100)) {
                    port[id].out.steady_role = 0;
                }
            }
        } else {
            if (systick_state_keep((PORT_SOURCE != port[id].out.role), &port[id].in.steady_work_timer,
                                   settings_in_rom.port[id].keep_steady_time * 100)) {
                port[id].out.steady_role = 0;
            }
        }
    } else {
        if (port[id].set.src.usually_open) {
            if (port[id].set.src.power_share) {
                if ((PORT_SOURCE == port[id].out.role) && (!port[id].in.light_load_flag)) {
                    port[id].in.steady_work_timer = 0;
                    port[id].out.steady_role = PORT_SOURCE;
                }
            } else {
                if (systick_state_keep(((*adcval.port[id].vpwr_mv) * (*adcval.port[id].imon_ma)) >
                                           settings_in_rom.port[id].usba_work_watt * 10 * 1000,
                                       &port[id].in.steady_work_timer, 100)) {
                    port[id].out.steady_role = PORT_SOURCE;
                }
            }
        } else {
            if ((PORT_SOURCE == port[id].out.role)) {
                port[id].in.steady_work_timer = 0;
                port[id].out.steady_role = PORT_SOURCE;
            }
        }
    }
}

void port_ibus_smooth_det(uint8_t id) {
    if(adcval.update_finished)
	{
    	smooth_unit(*adcval.port[id].imon_ma, &adcval.port[id].imon_ma_smooth, 4);
	}
}

// 遍历端口
void port_change_pdo_no_hiccup_ctrl(uint8_t id) {
    if (settings_app.port[id].hiccup_trig == 2) {
        port[id].change_pdo_no_hiccup.voltage = *adcval.port[id].vpwr_mv;
        port[id].change_pdo_no_hiccup.current = *adcval.port[id].imon_ma;
        port[id].change_pdo_no_hiccup.state = 1;
        port[id].change_pdo_no_hiccup.timer = 0;
        port[id].change_pdo_no_hiccup.timer2 = 0;
        port[id].change_pdo_no_hiccup.softreset_and_src_cap = 0;
        pd_api_src_pdo_init(id);
        pd_api_src_send_src_cap(id);
    }
    switch (port[id].change_pdo_no_hiccup.state) {
        case 0:
            break;
        case 1:
            if (systick_state_keep(((1)
            ), &port[id].change_pdo_no_hiccup.timer, 30000)) {
                port[id].change_pdo_no_hiccup.state = 0;
            }
            if (systick_state_keep(((1)
            && (protocol_pd_out(id, PD_pd_flag))
            && (port[id].change_pdo_no_hiccup.current > 200) && (*adcval.port[id].imon_ma < 100)
            // &&(port[id].change_pdo_no_hiccup.voltage == 5000)
            ), &port[id].change_pdo_no_hiccup.timer2, 6000 + settings_in_rom.port[id].change_pdo_error_det_time * 100)) {
                if (port[id].change_pdo_no_hiccup.softreset_and_src_cap) {
                    settings_app.port[id].hiccup_trig = 1;
                    port[id].change_pdo_no_hiccup.state = 0;
                } else {
                    pd_api_send_hard_reset(id);
                    port[id].change_pdo_no_hiccup.softreset_and_src_cap = 1;
                }
            }
            if (port[id].out.role != PORT_SOURCE) {
                port[id].change_pdo_no_hiccup.state = 0;
            }
            break;

        default:
            port[id].change_pdo_no_hiccup.state = 0;
            break;
    }
}

#if 0
void port_bypass_det(uint8_t id) {
    static uint8_t temp_state[PORT_NUM] = {0};
    uint8_t temp_power_status;
    uint8_t temp_bypass_flag;
    temp_power_status = power[settings_in_ram.hardware.port_power[id]].status.port_status;
    temp_bypass_flag = (temp_power_status&0xf0)&&(temp_power_status&0x0f) 
    && (protocol_pd_out(multi_port.charge.port_id, PD_pd_flag));
    switch (temp_state[id])
    {
    case 0:
        port[id].out.src.bypass_flag = 0;
        if(temp_bypass_flag) {
            settings_app.port[id].change_pdo_trig = 1;
            port[id].out.src.bypass_flag = 1;    
            temp_state[id] = 1;
        }
        break;
    case 1:    
        if(!temp_bypass_flag) {
            settings_app.port[id].change_pdo_trig = 1;
            port[id].out.src.bypass_flag = 0; 
            temp_state[id] = 0;
        }
        break;
    default:
        break;
    }
}

void multi_port_discharge_ctrl(void) {
    uint8_t temp_discharge_num = 0;
    uint8_t temp_ports_status = 0;
    multi_port.discharge.num_rise_trig = 0;
    for (uint8_t id = 0; id < PORT_NUM; id++) {
        if (port[id].out.steady_role == PORT_SOURCE) {
            if((multi_port.discharge.ports_status & (1<<id)) == 0) {
                multi_port.discharge.num_rise_id = id;
                multi_port.discharge.num_rise_trig = 1;
                multi_port.discharge.plug_in_systick = systick_get_count();
            }
            temp_discharge_num++;
            temp_ports_status |= 1 << id;
        }
    }
    multi_port.discharge.ports_status = temp_ports_status;
    multi_port.discharge.num = temp_discharge_num;
}

void multi_port_pre_eoc_det(void) {
    if (!settings_in_rom.capacity.pre_eoc_input_curr) {
        return;
    }
    uint16_t temp_volt;
    uint16_t temp_curr;
    temp_volt = (uint16_t)settings_in_rom.capacity.battery_eoc_volt * 50 * settings_in_rom.capacity.cell_num -
                ((uint16_t)settings_in_rom.capacity.pre_eoc_battery_volt_offset << 2);
    temp_curr = (uint16_t)settings_in_rom.capacity.pre_eoc_input_curr << 2;
    switch (multi_port.charge.pre_eoc_flag) {
        case 0:
            if (systick_state_keep(((1)
            && (*adcval.port[multi_port.charge.port_id].imon_ma < temp_curr)
            && (*adcval.battery_voltage > temp_volt)
            ), &multi_port.charge.pre_eoc_timer, 2000)) {
                multi_port.charge.pre_eoc_flag = 1;
            }
            break;
        case 1:
            if (systick_state_keep(((0)
            || (*adcval.port[multi_port.charge.port_id].imon_ma > temp_curr)
            || (*adcval.battery_voltage < temp_volt)
            ), &multi_port.charge.pre_eoc_timer, 2000)) {
                multi_port.charge.pre_eoc_flag = 0;
            }
            break;
        default:
            break;
    }
}

void multi_port_eoc_det(void) {
    uint8_t temp_eoc_flag = 0;
    for (uint8_t im = 0; im < IICM_NUM; im++) {
        if (iicm[im].read.eoc_flag) {
            temp_eoc_flag = 1;
        } 
    }
    switch (multi_port.charge.eoc_flag) {
        case 0:
            if (systick_state_keep(((0)
            || (temp_eoc_flag)
            ), &multi_port.charge.eoc_timer, 3000)) {
                multi_port.charge.eoc_flag = 1;
            }
            break;
        case 1:
            if (systick_state_keep(((1)
            && (!temp_eoc_flag)
            ), &multi_port.charge.eoc_timer, 1000)) {
                multi_port.charge.eoc_flag = 0;
            }
            break;
        default:
            break;
    }
}

void multi_port_charge_ctrl(void) {
    multi_port.charge.trig = 0;
    switch (multi_port.charge.state) {
        case 0:
            multi_port.charge.flag = 0;
            multi_port.charge.eoc_flag = 0;
            for (uint8_t id = 0; id < PORT_NUM; id++) {
                if (port[id].out.role == PORT_SINK) {
                    multi_port.charge.state = 1;
                    multi_port.charge.port_id = id;
                    multi_port.charge.trig = 1;
                    multi_port.charge.flag = 1;
                    multi_port.charge.plug_in_systick = systick_get_count();
                    break;
                }
            }
            break;
        case 1:
            multi_port.charge.eoc_timer = 0;
            multi_port.charge.pre_eoc_timer = 0;
            multi_port.charge.state = 2;
            break;
        case 2:
            // multi_port_pre_eoc_det();
            multi_port_eoc_det();
            if (port[multi_port.charge.port_id].out.role != PORT_SINK) {
                multi_port.charge.trig = 2;
                multi_port.charge.state = 0;
            }
            break;
        default:
            multi_port.charge.state = 0;
            break;
    }
}

void multi_port_self_plug_det_1(void) {
    static uint8_t temp_count;
    static uint8_t temp_state;
    static uint16_t temp_timer;
    static uint16_t temp_vbus[PORT_NUM];
    if (!settings_in_rom.common.self_plug_timeout1) {
        return;
    }
    if(key[0].flag == KEY_1P) {
        multi_port.self_plug.lock_source_trig = 0;
    }
    // 适用于source是在关闭，sink触发其打开的情况。
    // 检测方法：首先肯定是有source被触发打开，才可能会有sink，利用source和sink的触发时间差不超过self_plug_timeout。
    switch (temp_state) {
        case 0:
            for (uint8_t i = 0; i < 4; i++) {
                temp_vbus[i] = *adcval.port[i].vmon_mv;
            }
            if (multi_port.discharge.num_rise_trig) {
                temp_state = 1;
                temp_count = 0;
                temp_timer = 0;
            }
            break;
        case 1:
            if(*adcval.port[multi_port.discharge.num_rise_id].vmon_mv > 4500) {
                temp_state = 2;
            }
            if(systick_timeout(&temp_timer, settings_in_rom.common.self_plug_timeout1<<2)) {
                temp_state = 0;
            }
            break;
        case 2:
            if(adcval.update_finished) {
                temp_count ++;
            }
            if(temp_count >= 1) {
                temp_count = 0;
                temp_state = 3;
            }
            break;
        case 3:
            for (uint8_t i = 0; i < 4; i++) {
                if((1)
                &&(temp_vbus[i] < 4000)
                &&(*adcval.port[i].vmon_mv > 4500)
                &&(*adcval.port[i].vmon_mv < 5500)
                ) {
                    temp_count ++;
                }
            }
            if(temp_count >= 2) {
                multi_port.self_plug.lock_source_trig = 1;
                PRINT((LOG_PORT | INFO), "multi_port_self_plug_det_1 OK" NEWLINE);
            }
            temp_state = 0;
            break;
        default:
            temp_state = 0;
            break;
    }
}

void multi_port_self_plug_det_2(void) {
    static uint8_t temp_state;
    static uint16_t temp_timer;
    if (!settings_in_rom.common.self_plug_timeout2) {
        return;
    }
    multi_port.self_plug.lock_source_trig = 0;
    // 适用于source和sink是独立POWER，且source是常开，所以source只能是A口，sink是C口。如果产品是只有一个POWER的情况，可以关闭此检测。
    ////检测方法：开mos前sink和source电流都为0，开mos后sink和source电流同步，
    switch (temp_state) {
        case 0:
            if (multi_port.charge.trig == 1) {
                temp_timer = 0;
                temp_state = 1;
            }
            break;
        case 1:
            if (systick_timeout(&temp_timer, settings_in_rom.common.self_plug_timeout2 << 2)) {
                temp_state = 0;
            }
            break;
        default:
            temp_state = 0;
            break;
    }
}

void multi_port_self_plug_det_3(void) {
    static uint8_t temp_state;
    static uint16_t temp_timer;
    if (!settings_in_rom.common.self_plug_timeout3) {
        return;
    }
    multi_port.self_plug.lock_source_trig = 0;
    // 适用于source和sink是共享POWER，且source是常开，所以source只能是A口，sink是C口。如果产品是只有一个POWER的情况，可以关闭此检测。
    ////检测方法：开mos前后sink和
    switch (temp_state) {
        case 0:
            if (multi_port.discharge.num_rise_trig) {
                temp_timer = 0;
                temp_state = 1;
            }
            break;
        case 1:

            if (systick_timeout(&temp_timer, settings_in_rom.common.self_plug_timeout3 << 2)) {
                temp_state = 0;
            }
            break;
        default:
            temp_state = 0;
            break;
    }
}
#endif

void multi_port_curr_sample_switch(void) {
#if defined(SC2016)

    for (uint8_t id = 0; id < PORT_NUM; id++) {
        if ((port[id].out.role == PORT_SINK)
         || ((sys_ctrt.port_role & 0x0F) && (power[id].status.port_source_num == 1) && (adc_ctrl.value[ADC_IMONA + id] > 300))
        ) {
            adcval.port[id].imon_ma = &adc_ctrl.value[ADC_IBUS];
        } else {
            adcval.port[id].imon_ma = &adc_ctrl.value[ADC_IMONA + id];
        }        
        user_ports[id].actual_current_ma = adcval.port[id].imon_ma;
    }
    #endif
}

void port_drive_vbus_indet_ctrl(uint8_t id, uint8_t en) {
    static uint8_t temp_flag[PORT_NUM] = {0};
    if (id >= PORT_NUM) {
        return;
    }
    switch (temp_flag[id]) {
        case 0:
            hal_indect_vbusm_init(id, INDECT_REF_0p65, INDECT_CUR_4uA, DISABLE);
            hal_indect_enable_vbus_intr(id, ENABLE);
            temp_flag[id] = 1;
            break;
        case 1:
            if (en) {
                temp_flag[id] = 2;
                hal_indect_vbusm_enable(id, ENABLE);
                PRINT((LOG_PORT | INFO), "port_drive_vbus_indet_ctrl: %d ENABLE " NEWLINE, id);
            }
            break;
        case 2:
            if (!en) {
                temp_flag[id] = 1;
                hal_indect_vbusm_enable(id, DISABLE);
                PRINT((LOG_PORT | INFO), "port_drive_vbus_indet_ctrl: %d DISABLE " NEWLINE, id);
            }
            break;
        default:
            temp_flag[id] = 0;
            break;
    }
}

void port_drive_dpdm_indet_ctrl(uint8_t id, uint8_t en) {
    static uint8_t temp_flag[PORT_NUM] = {0};
    if (id >= PORT_NUM) {
        return;
    }
    switch (temp_flag[id]) {
        case 0:
            hal_indect_enable_dpdm_intr(id, ENABLE);
            temp_flag[id] = 1;
            break;
        case 1:
            if (en) {
                temp_flag[id] = 2;
                hal_indect_dpdm_init(id, ENABLE);
            }
            break;
        case 2:
            if (!en) {
                temp_flag[id] = 1;
                hal_indect_dpdm_init(id, DISABLE);
            }
            break;
        default:
            temp_flag[id] = 0;
            break;
    }
}

void port_drive_indet_ctrl(void) {
    static uint16_t temp_timer;

    for (uint8_t id = 0; id < PORT_NUM; id++) {
        if (settings_in_ram.hardware.port_type[id]) {
            uint8_t temp_vbus_indet_en;
            uint8_t temp_dpdm_indet_en;
            
            if((!settings_in_rom.other.sleep_toggle_en)
            &&(settings_in_ram.hardware.port_type[id] == PORT_TYPE_TYPEC)
            &&(mc.ready_to_sleep)) {
                temp_vbus_indet_en = 1;
                temp_dpdm_indet_en = 1;
            } else {
                temp_vbus_indet_en = port[id].out.src.vbus_indet_en;
                temp_dpdm_indet_en = port[id].out.src.dpdm_indet_en;
            }
            port_drive_vbus_indet_ctrl(id, temp_vbus_indet_en);
            port_drive_dpdm_indet_ctrl(id, temp_dpdm_indet_en);
        }
    }
    if (!systick_timeout(&temp_timer, 11))
        return;
    uint8_t temp_flag;
    temp_flag = hal_indect_get_st();
    for (uint8_t id = 0; id < PORT_NUM; id++) {
        if (settings_in_ram.hardware.port_type[id]) {
            port[id].out.src.vbus_indet_flag = temp_flag & (1<<id);
            port[id].out.src.dpdm_indet_flag = temp_flag & (1<<(id+4));
        }
    }
}

void port_drive_ibus_dir_0_1_ctrl(void) {
#if defined(SC2006)
    static uint8_t temp_state[PORT_NUM] = {0};
    for (uint8_t id = 0; id < PORT_NUM; id++) {
        if (settings_in_ram.hardware.port_type[id]) {
            switch (temp_state[id]) {
                case 0:

                    if (port[id].out.role == PORT_SINK) {
                        temp_state[id] = 2;

                        if (id < 2) {
                            hal_analog_csns_ibus_set(id, true, IBUS_SNS_DIR_CHARGE, IBUS_SNS_GAIN_20X);
                        } else if (id == 2) {
                            hal_analog_csns_lssns_set(ENABLE, CSNS_LSSNS_DIR_N2P, CSNS_LSSNS_AGPIO8);
                        }

                        PRINT((LOG_PORT | INFO), "port_drive_ibus_dir_0_1_ctrl: %d CHARGE " NEWLINE, id);
                    }

                    if (port[id].out.role == PORT_SOURCE) {
                        temp_state[id] = 1;

                        if (id < 2) {
                            hal_analog_csns_ibus_set(id, true, IBUS_SNS_DIR_DISCHARGE, IBUS_SNS_GAIN_20X);
                        } else if (id == 2) {
                            hal_analog_csns_lssns_set(ENABLE, CSNS_LSSNS_DIR_P2N, CSNS_LSSNS_AGPIO8);
                        }

                        PRINT((LOG_PORT | INFO), "port_drive_ibus_dir_0_1_ctrl: %d DISCHARGE " NEWLINE, id);
                    }
                    break;
                case 1:
                    if (port[id].out.role != PORT_SOURCE) {
                        temp_state[id] = 0;
                    }
                    break;
                case 2:
                    if (port[id].out.role != PORT_SINK) {
                        temp_state[id] = 0;
                    }
                    break;
                default:
                    temp_state[id] = 0;
                    break;
            }
        }
    }
    #endif
}

void port_ctrl(uint8_t id) {
    switch (settings_in_ram.hardware.port_type[id]) {
        case PORT_TYPE_NONE:
            break;
        case PORT_TYPE_TYPEC:
            port_charge_non_standard_det(id);
            port_typec_ctrl(id);
            port_set_steady_role_typec(id);
            break;
        case PORT_TYPE_USBA:
            port_usba_ctrl(id);
            port_set_steady_role_usba(id);
            break;
        case PORT_TYPE_MICRO:
            port_micro_ctrl(id);
            break;
        case PORT_TYPE_ACDC:
            port_acdc_ctrl(id);
            break;
        case PORT_TYPE_WIRELESS:
            #if ENABLE_USER_WIRELESS
            port_wireless_ctrl(id);
            port_set_steady_role_wireless(id);
            #endif
            break;
        default:
            break;
    }
    #if 1
    static uint8_t state_temp[PORT_NUM];
    static uint8_t state1_temp[PORT_NUM];
    if (state_temp[id] != port[id].in.state) {
        
        PRINT((LOG_PORT | INFO), "port_state_change: %d %d %d %d %d %d " NEWLINE, id,state_temp[id], port[id].in.state,
                *adcval.port[id].vpwr_mv, *adcval.port[id].vmon_mv, *adcval.port[id].imon_ma);
        state_temp[id] = port[id].in.state;
    }
    if (state1_temp[id] != port[id].in.state1) {        
        PRINT((LOG_PORT | INFO), "port_state1_change: %d %d %d " NEWLINE, id, state1_temp[id], port[id].in.state1);
        state1_temp[id] = port[id].in.state1;
    }
    #endif
    port_ibus_smooth_det(id);
#if BYPASS_EN
    port_bypass_det(id);
#endif
}

//单隔离应用，A口是的indet虚压插入检测，会被VBUS_POWER通过体二极管拉低，
//这个函数就最是判断VBUS_POWER低于3V就在VBUS_POWER输出一个虚压，这样就不会拉低VBUS_MON，不会产生误检测。
void port_vbusp_keep_indet_ctrl(void)
{
    static uint8_t temp_state = 0;
    if (settings_in_rom.other.indet_csp_en) {
        if (temp_state) {
            if ((*adcval.port[0].vpwr_mv > 3000) && (!mc.ready_to_sleep)) {
                hal_indect_vbusp_init(INDECT_CSP1, DISABLE);
                hal_indect_vbusp_pu_en(INDECT_CSP1, DISABLE);
                PRINT((LOG_PORT | INFO), "port_vbusp_keep_indet_ctrl:0" NEWLINE);
                temp_state = 0;
            }
        } else {
            if ((*adcval.port[0].vpwr_mv < 3000) || (mc.ready_to_sleep)) {
                hal_indect_vbusp_init(INDECT_CSP1, ENABLE);
                hal_indect_vbusp_pu_en(INDECT_CSP1, ENABLE);
                PRINT((LOG_PORT | INFO), "port_vbusp_keep_indet_ctrl:1" NEWLINE);
                temp_state = 1;
            }
        }
    }
}

void port_module(void) {
#if defined(SC2006)
    port_adc_configuration();
#endif
    function_loop(port_ctrl, PORT_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(port_change_pdo_no_hiccup_ctrl, PORT_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    //multi_port_charge_ctrl();
    //multi_port_discharge_ctrl();
    multi_port_curr_sample_switch();
    port_vbusp_keep_indet_ctrl();
    port_drive_indet_ctrl();
    port_drive_ibus_dir_0_1_ctrl();
}
