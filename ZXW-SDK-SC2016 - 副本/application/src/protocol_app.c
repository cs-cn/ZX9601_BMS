 #include "all.h"


uint8_t port_dpdm_id[4] = {0, 1, 2, 3};//0xff代表未使用
//uint8_t port_dpdm_id[4] = {0, 1, 0xff, 2};//0xff代表未使用

STRUCT_PROTOCOL protocol;

void DPDMEventMessage(uint8_t id, uint8_t messagetype, uint32_t value) {
    switch (messagetype) {
        case DPDM_EVENT_DP_TIMEOUT:
            break;
        case DPDM_EVENT_HARDRESET:
            break;
        case DPDM_EVENT_SOFTRESET:
            break;
        case DPDM_EVENT_STATE_CHANGE:
            // m_port->out_state = value;
            break;
        default:
            break;
    }
}

uint8_t protocol_port_id_to_typec_id(uint8_t id) {
    if(id == CC2_PORT) {
        id = 1;
    }
    return id;
}

uint8_t protocol_port_id_to_pd_id(uint8_t id) {
    // TYPEC0   <----> PD0
    // TYPEC1/2 <----> PD1
    return (id != 0);
}

uint8_t protocol_port_id_no_pd_phy(uint8_t id) {
    if (id >= CC_NUM) {
        return true;
    }
    if((settings_in_ram.pd.comm.phy_path + id) == 2){
        return true;
    }
    return false;
}

void protocol_dpdm_ctrl(uint8_t id) {
    static uint8_t temp_state[PORT_NUM] = {0};
    uint8_t port_id = 0;
#if ENABLE_DPDM_UART
    if (user_dpdm_uart.protocol_dpdm_reset)
    {
        memset(temp_state, 0, sizeof(temp_state));
        user_dpdm_uart.protocol_dpdm_reset = 0;
    }
#endif
    if (id >= DPDM_NUM) {
        return;
    }
    // dpdm接口
    port_id = id;
    id = port_dpdm_id[id];

#if ENABLE_DPDM_IICS
    if (id == 0 || id == 3) {// 0和3的dpdm接口被iics占用,不参与dpdm状态机
        return;
    }
#endif
    
    if(id == 0xff) {
        return;
    }

    switch (temp_state[port_id]) {
        case 0:
            PRINT((LOG_APP | INFO), "dpdm_deinit1: %d " NEWLINE, id);
            dpdm_api_port_deinit(id);
            temp_state[port_id] = 1;
            break;
        case 1:
            if (port[port_id].out.dpdm_en && !settings_in_ram.ctrl[port_id].port_dpdm_dis) {
                if (!port[port_id].out.dpdm_dir) { //out
                    temp_state[port_id] = 10;
                } else {
                    temp_state[port_id] = 2;
                }
            }
            break;
        case 2:
            dpdm_api_port_src_init(id);
            temp_state[port_id] = 3;
            break;
        case 3:
            dpdm_api_src_loop(id);
            if (!port[port_id].out.dpdm_en || settings_in_ram.ctrl[port_id].port_dpdm_dis) {
                dpdm_api_port_src_init(id);
                dpdm_api_port_deinit(id);
                temp_state[port_id] = 0;
            }
            #if SCP_INTEGRATED_CABLE_EN
            if ((id < 2) && (settings_in_ram.typec.ch[id].emarker_en)) {
                if((protocol.pd[MIN(id, 1)].out.cable_product_type_vdo & 0x60) == 0x40) {
                    settings_in_ram.dpdm.ch[id].scp_integrated_cable = 1;
                } else {
                    settings_in_ram.dpdm.ch[id].scp_integrated_cable = 0;
                }
            }
            #endif
            break;
        case 10:
            dpdm_api_port_snk_init(id);
            dpdm_api_protocol_init(id, port[port_id].out.dpdm_protocol_en);
            port[port_id].out.dpdm_rerun = 0;
            temp_state[port_id] = 11;
            break;
        case 11:
            dpdm_api_snk_loop(id);
            if ((!port[port_id].out.dpdm_en) || (port[port_id].out.dpdm_rerun) || settings_in_ram.ctrl[port_id].port_dpdm_dis) {
                dpdm_api_port_snk_init(id);
                dpdm_api_port_deinit(id);
                port[port_id].out.dpdm_rerun = 0;
                temp_state[port_id] = 0;
            }
            
            break;
        default:
            temp_state[port_id] = 0;
            break;
    }

	static uint8_t temp_state_temp[PORT_NUM] = {0};
    if (temp_state_temp[port_id] != temp_state[port_id]) {
        PRINT((LOG_POWER | INFO), "protocol.dpdm %d %d -> %d " NEWLINE, id, temp_state_temp[port_id], temp_state[port_id]);
		temp_state_temp[port_id] = temp_state[port_id];
    }
}

void protocol_typec_cc1_cc2_status_det(uint8_t id) {
    static uint16_t temp_cc_timer[CC_NUM];
    if (systick_state_keep(((1)
    && (protocol.typec[id].out.cc1_cc2_status_steady != protocol.typec[id].out.cc1_cc2_status)
    ), &temp_cc_timer[id], 20)) {
        protocol.typec[id].out.cc1_cc2_status_steady = protocol.typec[id].out.cc1_cc2_status;
    }
}

void protocol_typec_ctrl(uint8_t id) {
    if (id >= CC_NUM) {
        return;
    }
    if (settings_in_ram.hardware.port_type[id] == PORT_TYPE_TYPEC) {
        protocol_typec_cc1_cc2_status_det(id);
        protocol_dead_battery_charge(id);
        // cc角色配置
        
        if (0) {
        } else if ((settings_in_ram.typec.ch[id].dead_battery_charge_en) && (!protocol.typec[id].set.not_dead_battery)) {
            protocol.typec[id].set.role = CC_ROLE_SNK;
        #if SC2016_SC2017_3C1A
        } else if (port[id].out.src.cc_dis || settings_in_ram.ctrl[id].port_hiccup
        || ((id == 1)&&(port[CC2_PORT].out.src.cc_dis || settings_in_ram.ctrl[CC2_PORT].port_hiccup))) {
        #else
        } else if (port[id].out.src.cc_dis || settings_in_ram.ctrl[id].port_hiccup) {
        #endif
            protocol.typec[id].set.role = CC_ROLE_DIS;
        } else {
            protocol.typec[id].set.role = settings_in_ram.ctrl[id].port_role;
        }
        if (protocol.typec[id].set.role_temp != protocol.typec[id].set.role) {
            uint8_t temp_role;
            if (protocol.typec[id].set.role == CC_ROLE_DRP) {
                if (settings_in_ram.typec.ch[id].try_source_time) {
                    temp_role = CC_ROLE_TRYSRC;
                } else if (settings_in_ram.typec.ch[id].try_sink_time) {
                    temp_role = CC_ROLE_TRYSNK;
                }
            } else {
                temp_role = protocol.typec[id].set.role;
            }

            typec_api_config_role(id,temp_role);
            PRINT((LOG_PD | INFO), "typec_role: %d %d %d %d %d %d %d " NEWLINE, 
	            id,
	            settings_in_ram.ctrl[id].port_role,
	            settings_in_ram.typec.ch[id].dead_battery_charge_en,
	            protocol.typec[id].set.not_dead_battery,
	            protocol.typec[id].set.role_temp,
	            protocol.typec[id].set.role,
                temp_role);
            protocol.typec[id].set.role_temp = protocol.typec[id].set.role;
        }

        // CC rp
        if ((protocol.typec[id].set.role == CC_ROLE_SRC) || (protocol.typec[id].set.role == CC_ROLE_DRP)) {
            protocol.typec[id].set.rp = settings_in_ram.typec.ch[id].rp;
            if (protocol.typec[id].set.rp_temp != protocol.typec[id].set.rp) {
                protocol.typec[id].set.rp_temp = protocol.typec[id].set.rp;
                typec_api_config_rp_src(id,settings_in_ram.typec.ch[id].rp * 1500);
                PRINT((LOG_PD | INFO), "typec_rp: %d %d " NEWLINE, id, settings_in_ram.typec.ch[id].rp * 1500);
            }
        }
        typec_contract_loop(id);
        pd_contract_loop(id);
    }
}

void protocol_pd_ctrl(uint8_t id) {
    if (id >= PD_NUM) {
        return;
    }
    // 有C口才跑pd loop
    if (settings_in_ram.hardware.port_type[id] == PORT_TYPE_TYPEC) {
        // DPDM使能除能PD协议
        if (protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_PD_DIS)) {
            protocol.pd[id].set.pd_en = 0;
        } else {
            protocol.pd[id].set.pd_en = settings_in_ram.pd.ch[id].pd_en;
        }

        if (protocol.pd[id].set.pd_en_temp != protocol.pd[id].set.pd_en) {
            protocol.pd[id].set.pd_en_temp = protocol.pd[id].set.pd_en;
            if (protocol.pd[id].set.pd_en) {
                pd_api_enable(id,true);
            } else {
                pd_api_enable(id,false);
            }
            protocol.pd[id].out.voltage_mv = DEFAULT_PD_RESET_VOLT;
            protocol.pd[id].out.current_ma = DEFAULT_PD_RESET_CURR;
            protocol.pd[id].out.cv_update = true;
            PRINT((LOG_PD | INFO), "pd_en: %d %d " NEWLINE, id, protocol.pd[id].set.pd_en);
        }
    }

}


void protocol_dead_battery_charge(uint8_t id) {
    if (!settings_in_ram.typec.ch[id].dead_battery_charge_en) {
        return;
    }
    static uint16_t temp_timer[CC_NUM] = {0};
    if (systick_state_keep(((1)
    && (protocol.typec[id].out.role != PORT_SINK)
    ), &temp_timer[id], 1000)) {
        protocol.typec[id].set.not_dead_battery = 1;
    }
}

bool protocol_direct_charge_det(uint8_t id) {
    if ((0) || (OUT_SCP == protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE)) || (OUT_VOOC == protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE)) ||
        (OUT_UFCS == protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE)) || (protocol_pd_out(id, PD_pps_flag))) {
        return true;
    } else {
        return false;
    }
}

uint8_t protocol_pd_request_pdo(uint8_t id, enum pdo_type pdo_type, uint16_t request_volt, uint16_t request_curr) {
    #if SC2016_SC2017_3C1A
    id = protocol_port_id_to_typec_id(id);
    #endif
    if(protocol_port_id_no_pd_phy(id)) {
        return false;
    }
		uint8_t pd_id;
    pd_id = protocol_port_id_to_pd_id(id);
    if(pdo_type == PDO_TYPE_FIXED) {
        for (int8_t i = protocol.pd[pd_id].out.recv_src_pdo_count - 1; i >= 0; i--) {
            uint32_t pdo;
            uint16_t pdo_max_vol;
            uint16_t pdo_max_cur;
            uint16_t pdo_min_vol;
            pdo = protocol.pd[pd_id].out.recv_src_pdo[i];
            if ((PDO_TYPE_VAL(pdo) == PDO_TYPE_FIXED) && (pdo != 0)) {
                pdo_max_vol = PDO_FIXED_EXTRACT_VOLT(pdo);
                pdo_max_cur = PDO_FIXED_EXTRACT_CURR(pdo);
                if (pdo_max_vol <= request_volt) {
                    bool result = pd_api_snk_request_pdo(id,(((i + 1) << 29) | (pdo_max_cur << 16) | (pdo_max_vol)));
                    if(result == true) {
                        PRINT((LOG_PD | INFO), "pd_request: %d %d %d %d %d " NEWLINE, id, i,
                            protocol.pd[pd_id].out.recv_src_pdo_count, pdo_max_vol, pdo_max_cur);
                    }
                    return result;
                }
            }
        }
    } else if(pdo_type == PDO_TYPE_APDO) {
        for (int8_t i = 0; i < protocol.pd[pd_id].out.recv_src_pdo_count; i++) {
            uint32_t pdo;
            uint16_t pdo_max_vol;
            uint16_t pdo_max_cur;
            uint16_t pdo_min_vol;
            pdo = protocol.pd[pd_id].out.recv_src_pdo[i];
            if ((PDO_TYPE_VAL(pdo) == PDO_TYPE_APDO) && (pdo != 0) && (APDO_TYPE_VAL(pdo) == APDO_SPR_PPS)) {
                pdo_max_vol = APDO_PPS_EXTRACT_MAX_VOLT(pdo);
                pdo_min_vol = APDO_PPS_EXTRACT_MIN_VOLT(pdo);
                pdo_max_cur = APDO_PPS_EXTRACT_CURR(pdo);
                request_volt = MAX(pdo_min_vol, request_volt);
                if((i == protocol.pd[pd_id].out.recv_src_pdo_count - 1) && (pdo_max_vol < request_volt)) {
                    request_volt = pdo_max_vol;
                }
                if (pdo_max_vol >= request_volt) {
                    bool result = pd_api_snk_request_pdo(id,(((i + 1) << 29) | (pdo_max_cur << 16) | (request_volt)));
                    if(result == true) {
                        PRINT((LOG_PD | INFO), "pps_request: %d %d %d %d %d " NEWLINE, id, i,
                            protocol.pd[pd_id].out.recv_src_pdo_count, pdo_max_vol, pdo_max_cur);
                    }
                    return result;
                }
            }
        }
        return 2;
    }
    return false;
}

void protocol_init(uint8_t id) {
    PRINT((LOG_PD | INFO), "protocol_adc_init: %d " NEWLINE, id);

    if (settings_in_ram.hardware.port_type[id] == PORT_TYPE_TYPEC) {
        if (id < CC_NUM) {
            typec_init(id);
            if (settings_in_ram.typec.ch[id].dead_battery_charge_en) {
                protocol.typec[id].set.role_temp = protocol.typec[id].set.role = CC_ROLE_SNK;
                typec_api_config_role(id,CC_ROLE_SNK);
            } else {
                uint8_t temp_role;
                protocol.typec[id].set.role_temp = protocol.typec[id].set.role = settings_in_ram.ctrl[id].port_role;
                if (protocol.typec[id].set.role == CC_ROLE_DRP) {
                    if (settings_in_ram.typec.ch[id].try_source_time) {
                        temp_role = CC_ROLE_TRYSRC;
                    } else if (settings_in_ram.typec.ch[id].try_sink_time) {
                        temp_role = CC_ROLE_TRYSNK;
                    }
                } else {
                    temp_role = protocol.typec[id].set.role;
                }             
                typec_api_config_role(id,temp_role);
            }
            typec_api_config_toggle(id,CC_TG_PRD_85ms,CC_TG_DUTY_50);
        }
        // 应该移动到typec的初始化里面，建议PD协议不应该在应用层直接初始化 (id_pd(id) 
        if (id < PD_NUM) {
            pd_init(id);
        }

        PRINT((LOG_PD | INFO), "protocol_typec_pd_init: %d %d %d " NEWLINE, id, settings_in_ram.ctrl[id].port_role, settings_in_ram.typec.ch[id].dead_battery_charge_en);
    }
}



void protocol_dpdm_set(uint8_t id, uint8_t msg, uint8_t val) {
    id = port_dpdm_id[id];
    if(id == 0xff) {
        return;
    }
    switch(msg) {
    case SYS_DPDM_EVENT_SET_PD_CV_UPDATE:
        protocol.dpdm[id].out.cv_update = val;
        break;
    default:
        break;
    }
}

uint32_t protocol_dpdm_out(uint8_t id, uint8_t msg) {
    
    id = port_dpdm_id[id];
    if(id == 0xff) {
        return 0;
    }
    switch(msg) {
    case SYS_DPDM_EVENT_SET_DPDM_STATE:
        return protocol.dpdm[id].out.state;
    case SYS_DPDM_EVENT_SET_APPLE_STATE:
       return protocol.dpdm[id].out.apple_mode;
    case SYS_DPDM_EVENT_SET_VBUS:
        return protocol.dpdm[id].out.vbus;
    case SYS_DPDM_EVENT_SET_IBUS:
        return protocol.dpdm[id].out.ibus;
    case SYS_DPDM_EVENT_SET_MOS:
        return protocol.dpdm[id].out.mos;
    case SYS_DPDM_EVENT_SET_PD_DIS:
        return protocol.dpdm[id].out.pd_dis;
    case SYS_DPDM_EVENT_SET_PD_CV_UPDATE:
        return protocol.dpdm[id].out.cv_update;
    default:
        break;
    }
    return 0;
}





void protocol_pd_set(uint8_t id, uint8_t msg, uint32_t val) {
    #if SC2016_SC2017_3C1A
    id = protocol_port_id_to_typec_id(id);
    #endif
    if(protocol_port_id_no_pd_phy(id)) {
        return;
    }
    id = protocol_port_id_to_pd_id(id);
    switch (msg) {
        case PD_none:

            break;
        case PD_pd_flag:
            protocol.pd[id].out.pd_support = val;
            break;
        case PD_received_source_cap:
            protocol.pd[id].out.recv_source_cap = val;
            break;
        case PD_volt_or_curr_update:
            protocol.pd[id].out.cv_update = val;
            break;
        case PD_sink_not_suport_dr_swap:
            settings_in_ram.pd.ch[id].sink_not_suport_dr_swap = val;
            break;
        default:
            break;
    }
}

uint32_t protocol_pd_out(uint8_t id, uint8_t msg) {
    #if SC2016_SC2017_3C1A
    id = protocol_port_id_to_typec_id(id);
    #endif
    if(protocol_port_id_no_pd_phy(id)) {
        return 0;
    }
    id = protocol_port_id_to_pd_id(id);
    switch (msg) {
        case PD_none:

            break;
        case PD_pd_flag:
            return protocol.pd[id].out.pd_support;
        case PD_pps_flag:
            return (protocol.pd[id].out.pd_support && (protocol.pd[id].out.req_pdo_type == PDO_REQ_SPR_PPS));
        case PD_voltage_mv:
            return protocol.pd[id].out.voltage_mv;
        case PD_current_ma:
            return protocol.pd[id].out.current_ma;
        case PD_volt_or_curr_update:
            return protocol.pd[id].out.cv_update;
        case PD_sink_pdo0:
            return protocol.pd[id].out.recv_src_pdo[0];
        case PD_sink_pdo_count:
            return protocol.pd[id].out.recv_src_pdo_count;
        case PD_received_source_cap:
            return protocol.pd[id].out.recv_source_cap;
        case PD_mi_flag:
            return protocol.pd[id].out.xiaomi_verify;
        case PD_req_pdo_type:
            return protocol.pd[id].out.req_pdo_type;
        case PD_data_role:
            return protocol.pd[id].out.data_role;
        case PD_is_pd_en:
            return protocol.pd[id].set.pd_en;
        default:
            break;
    }
    return 0;
}

void protocol_pd_out_reset(uint8_t id) {
    if(protocol_port_id_no_pd_phy(id)) {
        return;
    }
    id = protocol_port_id_to_pd_id(id);
    memset(&protocol.pd[id].out, 0, sizeof(STRUCT_PROTOCOL_PD_OUT));
    protocol.pd[id].out.voltage_mv = 5000;
    protocol.pd[id].out.current_ma = 3000;
}

uint32_t protocol_typec_out(uint8_t id, uint8_t msg) {
    #if SC2016_SC2017_3C1A
    uint8_t port_id = id;
    id = protocol_port_id_to_typec_id(id);
    #endif
    if (id >= CC_NUM) {
        return 0;
    }
    #if SC2016_SC2017_3C1A
    uint8_t can_return_true = 0;
    can_return_true = (id == 0)
    || ((port_id == 1) && ((protocol.typec[id].out.bmc_pin == PIN_CC1) || (protocol.typec[id].out.cc1_cc2_status_steady == 0X22)))
    || ((port_id == CC2_PORT) && ((protocol.typec[id].out.bmc_pin == PIN_CC2) || (protocol.typec[id].out.cc1_cc2_status_steady == 0X22)));
    if(!can_return_true) {
        return 0;
    }
    if((protocol.typec[id].out.cc1_cc2_status_steady == 0X22)
    &&((msg == TYPEC_role) || (msg == TYPEC_gate))) {
        return 1;
    }
    #endif
    switch (msg) {
        case PD_none:
            break;
        case TYPEC_role:
            return protocol.typec[id].out.role;
        case TYPEC_gate:
            // if(protocol_pd_out(id, PD_is_pd_en)) {
                return protocol.typec[id].out.gate;
            // } else {
            //     return protocol.typec[id].out.gate || 
            //     (protocol.typec[id].out.role == PORT_SOURCE && protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE) == OUT_SCP);
            // }
        case TYPEC_set_role:
            return  protocol.typec[id].set.role;
        default:
            break;
    }
    return 0;

}

void protocol_cmd_ctrl(uint8_t id) {
    if(settings_in_ram.ctrl[id].ctrl_bits[3]) {
    if(settings_in_ram.ctrl[id].pd_api_src_send_src_cap) {
        settings_in_ram.ctrl[id].pd_api_src_send_src_cap = 0;
        pd_api_src_pdo_init(id);
        pd_api_src_send_src_cap(id);
    }
    if(settings_in_ram.ctrl[id].pd_api_send_soft_reset) {
        pd_api_send_soft_reset(id);
        settings_in_ram.ctrl[id].pd_api_send_soft_reset = 0;
    }
    if(settings_in_ram.ctrl[id].pd_api_send_hard_reset) {
        pd_api_send_hard_reset(id);
        settings_in_ram.ctrl[id].pd_api_send_hard_reset = 0;
    }
    if(settings_in_ram.ctrl[id].pd_api_pwr_swap) {
        pd_api_pwr_swap(id);
        settings_in_ram.ctrl[id].pd_api_pwr_swap = 0;
    }
    if(settings_in_ram.ctrl[id].pd_api_data_swap) {
        pd_api_data_swap(id);
        settings_in_ram.ctrl[id].pd_api_data_swap = 0;
    }
    if(settings_in_ram.ctrl[id].pd_api_get_sink_cap_ext) {
        pd_api_get_sink_cap_ext(id);
        settings_in_ram.ctrl[id].pd_api_get_sink_cap_ext = 0;
    }
    if(settings_in_ram.ctrl[id].pd_api_get_battery_cap) {
        pd_api_get_sink_battery_cap(id);
        settings_in_ram.ctrl[id].pd_api_get_battery_cap = 0;
    }
    if(settings_in_ram.ctrl[id].pd_api_get_battery_status) {
        pd_api_get_sink_battery_status(id);
        settings_in_ram.ctrl[id].pd_api_get_battery_status = 0;
    }
    if(settings_in_ram.ctrl[id].pd_api_vconn_swap) {
        pd_api_vconn_swap(id);
        settings_in_ram.ctrl[id].pd_api_vconn_swap = 0;
    }
    }
    if(settings_in_ram.ctrl[id].ctrl_bits[4]) {
    if(settings_in_ram.ctrl[id].pd_api_get_battery_cap) {
        pd_api_get_sink_battery_cap(id);
        settings_in_ram.ctrl[id].pd_api_get_battery_cap = 0;
    }
    if(settings_in_ram.ctrl[id].pd_api_get_battery_status) {
        pd_api_get_sink_battery_status(id);
        settings_in_ram.ctrl[id].pd_api_get_battery_status = 0;
    }
    }
    
    if(settings_in_ram.ctrl[id].sys_reset) {
        settings_in_ram.ctrl[id].sys_reset = 0;
        while (1)
        {
            NVIC_SystemReset();
        }
    }
}


void protocol_pps_compatibility_ctrl(uint8_t id) {
    static uint16_t temp_timer[PD_NUM] = {0};
    if(!settings_in_ram.pd.ch[id].pps_disable_count) {
        return;
    }
    if(port[id].out.steady_role == PORT_SOURCE) {
        if (systick_state_keep(((1)
        && (protocol.pd[id].out.hardreset_softreset_count)
        ), &temp_timer[id], settings_in_ram.pd.ch[id].pps_disable_time * 1000)) {
            protocol.pd[id].out.hardreset_softreset_count = 0;
        }
        if(protocol.pd[id].out.hardreset_softreset_count >= settings_in_ram.pd.ch[id].pps_disable_count) {
            settings_in_ram.pd.ch[id].pps_disable_flag = 1;
            PRINT((LOG_PD | INFO), "pps_disable_flag: %d " NEWLINE, id);
        }
    } else {
        settings_in_ram.pd.ch[id].pps_disable_flag = 0;
        protocol.pd[id].out.hardreset_softreset_count = 0;
    }
}

void protocol_get_apple_pid_and_battery_message(uint8_t id) {
    static uint8_t temp_state[PD_NUM] = {0};
    static uint16_t temp_timer[PD_NUM] = {0};
    if((1)
    &&(!settings_in_ram.pd.ch[id].src_support_apple_pid_and_battery)
    &&(!settings_in_ram.pd.ch[id].spr_avs1_en)
    &&(!settings_in_ram.pd.ch[id].spr_avs2_en)
    &&(!settings_in_ram.pd.ch[id].spr_avs3_en)
    ) {
        return;
    }
    if((port[id].out.role != PORT_SOURCE) || (!protocol.pd[id].out.pd_support)) {
        temp_state[id] = 0;
        temp_timer[id] = 0;
        return;
    }
    switch (temp_state[id])
    {
    case 0:
        if(systick_timeout(&temp_timer[id], 10)) {
            pd_api_get_sink_cap_ext(id);//get vid pid
            temp_state[id] = 1;
        }
        break;
    case 1:
        if((settings_in_ram.pd.ch[id].src_support_apple_pid_and_battery) && (protocol.pd[id].out.sink_vid == 0X5AC)) {//0X5AC是apple的vid，是
            pd_api_get_sink_battery_cap(id);//读apple设备总容量，单位是0.1w/h
            temp_state[id] = 2;
        }
        break;
    case 2:
        if(protocol.pd[id].out.message_update_flag & (1<<SYS_PD_EVENT_SNK_BATTERY_CAP)) {
            protocol.pd[id].out.message_update_flag &= ~(1<<SYS_PD_EVENT_SNK_BATTERY_CAP);
            temp_state[id] = 3;
        }
        break;
    case 3:
        if(systick_timeout(&temp_timer[id], 1000)) {
            pd_api_get_sink_battery_status(id);//读apple设备当前容量，，单位是0.1w/h
            temp_state[id] = 4;
        }
        break;
    case 4:
        if(protocol.pd[id].out.message_update_flag & (1<<SYS_PD_EVENT_SNK_BATTERY_STATUS)) {
            protocol.pd[id].out.message_update_flag &= ~(1<<SYS_PD_EVENT_SNK_BATTERY_STATUS);
            //当前容量/总容量=当前电量百分比，注意百分比值，需要加1，即百分比后的小数点的数按进位处理。
            PRINT((LOG_PD | INFO), "protocol_get_apple_pid_and_battery_message: %d %d %d " NEWLINE, id,
            protocol.pd[id].out.sink_battery_cap,
            protocol.pd[id].out.sink_battery_status);
            temp_state[id] = 5;
        }
        break;
    case 5:
        if(systick_timeout(&temp_timer[id], 10000)) {//隔10S读一次总容量和当前容量
            temp_state[id] = 1;
        }
        break;
    default:
        break;
    }
}

/******************************
phy_path2：

功能：控制第二个DPDM协议引擎（AFCP1/UFCP1）连接到哪一个物理DPDM引脚组。
可能的取值：
0：AFCP1/UFCP1 连接到 DPDM1。
1：AFCP1/UFCP1 连接到 DPDM2。

phy_path1：
功能：控制第一个DPDM协议引擎（AFCP0/UFCP0）连接到哪一个物理DPDM引脚组。
可能的取值：
0：AFCP0/UFCP0 连接到 DPDM0。
1：AFCP0/UFCP0 连接到 DPDM3。
****************************************/
void user_dpdm_ctrl(void)
{
    #if 1 
    static uint8_t  lock = 0;
        
    if(get_port_role(2)!=PORT_NONE)
    {
        if(get_port_role(3)==PORT_NONE)
        {
             if(lock==0)
             {
                 hal_gpio_output(GPIO0,DISABLE);
                 port_dpdm_id[0] = 0x00;
                 port_dpdm_id[1] = 0x01;
                 port_dpdm_id[2] = 0x02;
                 port_dpdm_id[3] = 0xff; 
                 lock = 1;
             }
        }
    }
    else if(get_port_role(3)!=PORT_NONE)
    {
        if(get_port_role(2)==PORT_NONE)
        {
             if(lock==0)
             {
                 hal_gpio_output(GPIO0,ENABLE);
                 port_dpdm_id[0] = 0x00;
                 port_dpdm_id[1] = 0x01;
                 port_dpdm_id[2] = 0xff;
                 port_dpdm_id[3] = 0x02; 
                 lock = 1;
             }
        }
    }
    
    if(lock)
    {
        if((get_port_role(2)==PORT_NONE)&&(get_port_role(3)==PORT_NONE))
        {
            lock = 0;
            hal_gpio_output(GPIO0,DISABLE);
            port_dpdm_id[0] = 0x00;
            port_dpdm_id[1] = 0x01;
            port_dpdm_id[2] = 0x02;
            port_dpdm_id[3] = 0xff;  
        }
    }
    #endif

    if((port[2].out.role)||(port[3].out.role))
    {
        settings_in_ram.dpdm.comm.phy_path2 = 1;
    } 
    else 
    {
        settings_in_ram.dpdm.comm.phy_path2 = 0;
    }
    settings_in_ram.dpdm.comm.phy_path1 = 0;
}

/*
settings_in_ram.pd.comm.phy_path只分配C2/C3 
C1是固定的
*/
void user_pd_ctrl(void)
{
    if(get_port_role(1)!=PORT_NONE)
    {
        settings_in_ram.pd.comm.phy_path = 0;
    }
    else if(get_port_role(2)!=PORT_NONE)
    {
        settings_in_ram.pd.comm.phy_path = 1;
    }
    else
    {
        settings_in_ram.pd.comm.phy_path = 0;
    }
}

void protocol_module(void) {  
#if defined(SC2016)
    user_pd_ctrl();
    user_dpdm_ctrl();
#endif
    function_loop(protocol_typec_ctrl, CC_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(protocol_pd_ctrl, PD_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(protocol_dpdm_ctrl, DPDM_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(protocol_cmd_ctrl, PD_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(protocol_pps_compatibility_ctrl, PD_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
    function_loop(protocol_get_apple_pid_and_battery_message, PD_NUM, (uint8_t*)settings_in_ram.hardware.port_type);
}
