
#include "all.h"

//协议主动更新系统的参数
//src时协议直接上报给应用层电压电流值
//sink时应用主动request成功的值
bool sys_api_dpdm_event_notify(uint8_t dpdm_id,enum sys_info_event type,uint32_t value) {
    // PRINT((LOG_DPDM | INFO), "DPDM[%d] api[%d]set: %x" NEWLINE, dpdm_id, type, value);
    COMPILE_TIME_ASSERT(sizeof(union sys_api_data) <= sizeof(uint32_t));
    union sys_api_data info = {.reserve = value};
    bool result = true;
    switch(type) {
    case SYS_DPDM_EVENT_SET_DPDM_STATE:
        //协议主动更新当前的协议类型,不再主动调用 dpdm_get_info(0, DPDM_STATE),
        if(protocol.dpdm[dpdm_id].out.state != info.dpdm_state) {
            protocol.dpdm[dpdm_id].out.state = info.dpdm_state;
            PRINT((LOG_APP | INFO), "SYS[%d] set dpdm:%d" NEWLINE, dpdm_id, value);
        }
        break;
    case SYS_DPDM_EVENT_SET_APPLE_STATE:
        protocol.dpdm[dpdm_id].out.apple_mode = value;
        break;
    case SYS_DPDM_EVENT_SET_VBUS_IBUS: //dpdm_get_info(id, DPDM_CV_UPDATE) 
        if(protocol.dpdm[dpdm_id].out.vbus != info.power.vbus ||
            protocol.dpdm[dpdm_id].out.ibus != info.power.ibus) {
            protocol.dpdm[dpdm_id].out.vbus = info.power.vbus;
            protocol.dpdm[dpdm_id].out.ibus = info.power.ibus;
            protocol.dpdm[dpdm_id].out.cv_update = true;
            PRINT((LOG_APP | INFO), "SYS[%d] VBUS:%d IBUS:%d" NEWLINE, dpdm_id, info.power.vbus,info.power.ibus);    
        }
        break;
    case SYS_DPDM_EVENT_SET_VBUS:
        protocol.dpdm[dpdm_id].out.vbus = info.vbus;
        protocol.dpdm[dpdm_id].out.cv_update = true;
        break;
    case SYS_DPDM_EVENT_SET_IBUS:
        protocol.dpdm[dpdm_id].out.ibus = info.ibus;
        protocol.dpdm[dpdm_id].out.cv_update = true;
        break;
    case SYS_DPDM_EVENT_SET_MOS:
        //协议需要主动关闭MOS时，不再主动调用 dpdm_get_info(id, DPDM_MOS)
        protocol.dpdm[dpdm_id].out.mos = info.mos_en; // 1 = disable pd,0 = enable pd
        break;
    case SYS_DPDM_EVENT_SET_PD_DIS:
        //协议需要主动关闭PD，不再主动调用 dpdm_get_info(id, DPDM_PD_DIS)
        protocol.dpdm[dpdm_id].out.pd_dis = info.pd_dis;
        break;
    default:
        break;
    }
    return result;
}


void sys_api_typec_event_notify(uint8_t typec_id,uint8_t type,uint32_t value) {
    if(type != SYS_TYPEC_EVENT_CC_STATUS)//SYS_TYPEC_EVENT_CC_STATUS一直会打印，
    PRINT((LOG_TYPEC | INFO), "sys typec[%d] api[%d]set: %x" NEWLINE, typec_id, type, value);
    switch (type) {
    case SYS_TYPEC_EVENT_ATTACH:
        protocol.typec[typec_id].out.role = value;
        break;
    case SYS_TYPEC_EVENT_DETACH:
        protocol.typec[typec_id].out.role = PORT_NONE;
        protocol_pd_out_reset(typec_id);
        pd_api_src_send_avs_pdo(typec_id, false);
        break;
    case SYS_TYPEC_EVENT_DISCHARGE:
        if(value) {
            power_discharge_trig(typec_id, POWER_DIS_ALL);
        }            
        break;
    case SYS_TYPEC_EVENT_CC_STATUS:
        /*
        enum cc_state {
            CC_OPEN = 0,
            CC_RA,
            CC_RD,
            CC_RP_USB,
            CC_RP_1P5,
            CC_RP_3P0,
            CC_UNKNOWN
        };
        */
       //高4位为CC1,低4位为CC2，CC_RD表示我们作source外了下拉，CC_RP_USB/1P5/3P0是我们作sink时接的上拉值。
       //在这里可以判断是否是两个CC都插入了，注意这里的值要经过去抖才能使用。
        protocol.typec[typec_id].out.cc1_cc2_status = value;
        break;
    case SYS_TYPEC_EVENT_CONTROL_NGATE:
        protocol.typec[typec_id].out.gate = value;
        break;
    case SYS_TYPEC_EVENT_CONTROL_BMC_PIN:
        protocol.typec[typec_id].out.bmc_pin = value;
        break;
    default:
        break;
    }
}

//settings_in_ram.pd.comm.phy_path == 1 ,typec_id = 2
void sys_api_pd_event_notify(uint8_t typec_id,uint8_t type,uint32_t value) {
    PRINT((LOG_PD | INFO), "sys PD[%d] api[%d]set: %x" NEWLINE, typec_id, type, value);
    uint8_t pd_id = typec_id;
    if (pd_id > 1) {
        pd_id = 1;
    }
    protocol.pd[pd_id].out.message_update_flag |= (1 << type);
    switch(type) {
    case SYS_PD_EVENT_ACTIVE:
        // m_port->pd_active = value;
        break;
    case SYS_PD_EVENT_SOFTRESET:
        protocol.pd[pd_id].out.voltage_mv = 5000;
        protocol.pd[pd_id].out.current_ma = 3000;
        protocol.pd[pd_id].out.cv_update = true;
        protocol.pd[pd_id].out.hardreset_softreset_count ++;
        break;
    case SYS_PD_EVENT_HARDRESET:
        protocol.pd[pd_id].out.voltage_mv = 5000;
        protocol.pd[pd_id].out.current_ma = 3000;
        protocol.pd[pd_id].out.cv_update = true;
        protocol.pd[pd_id].out.hardreset_softreset_count ++;
        break;
    case SYS_PD_EVENT_DATA_ROLE:
        protocol.pd[pd_id].out.data_role = value;//enum data_role
        break;
    case SYS_PD_EVENT_REQ_PDO_TYPE:
        protocol.pd[pd_id].out.req_pdo_type = value;//enum pd_rdo_type
        break;
    case SYS_PD_EVENT_NOTICE_PD_CONFIRM: // PD confirm
        protocol.pd[pd_id].out.pd_support = value;
        break;
    case SYS_PD_EVENT_DISCHARGE:
        if(value) {
            power_discharge_trig(typec_id, POWER_DIS_ALL);
        }
        break;
    case SYS_PD_EVENT_SET_REQ_POS:
        protocol.pd[pd_id].out.req_pos = value;
        break;
    case SYS_PD_EVENT_SET_VBUS_IBUS: // PD request voltage and current output from user        
        protocol.pd[pd_id].out.voltage_mv = value >> 16;
        protocol.pd[pd_id].out.current_ma = value & 0x7fff;
        protocol.pd[pd_id].out.cv_update = true;

        uint8_t temp_pps_watt;
        uint16_t temp_pps_curr;
        uint8_t pps_mum;
        uint8_t pdo_bits;
        pdo_bits = settings_in_ram.pd.ch[pd_id].ch_bits[0]&0x7f;
        pps_mum = protocol.pd[pd_id].out.req_pos;
        if (protocol.pd[pd_id].out.req_pdo_type == PDO_REQ_SPR_PPS) {
            for (uint8_t i = 0; i < 7; i++) {
                if (pdo_bits & (1<<i)) {
                    if((pps_mum > 0)) {
                        pps_mum --;
                    }
                    if((i > 3)) {
                        if (pps_mum == 0) 
                        pps_mum = i - 4;
                        break;
                    }
                }                
            }
            if(pps_mum == 0) {
                temp_pps_watt = settings_in_ram.pd.ch[pd_id].pps1_power_limited_watt;
            } else if(pps_mum == 1) {
                temp_pps_watt = settings_in_ram.pd.ch[pd_id].pps2_power_limited_watt;
            } else if(pps_mum == 2) {
                temp_pps_watt = settings_in_ram.pd.ch[pd_id].pps3_power_limited_watt;
            }
            if(temp_pps_watt) {
                temp_pps_curr = (uint32_t)temp_pps_watt * 1000000 / protocol.pd[pd_id].out.voltage_mv;
                protocol.pd[pd_id].out.current_ma = MIN(temp_pps_curr, protocol.pd[pd_id].out.current_ma);
                PRINT((LOG_APP | INFO), "temp_pps_curr: %d %d %d " NEWLINE, pd_id, temp_pps_watt, protocol.pd[pd_id].out.current_ma);
            }            
        }
        break;
    case SYS_PD_EVENT_RECOVER_VSAFE5V: // HardRst完成后需要输出5V
        protocol.pd[pd_id].out.current_ma = 3000;
        protocol.pd[pd_id].out.voltage_mv = 5000;
        protocol.pd[pd_id].out.cv_update = true;
        break;
    case SYS_PD_EVENT_CONTROL_NGATE:
        protocol.typec[typec_id].out.gate = value;
        break;
    case SYS_PD_EVENT_RECEIVED_SOURCE_CAP:
        protocol.pd[pd_id].out.recv_src_pdo_count = 0;
        protocol.pd[pd_id].out.recv_source_cap = true;
        break;
    case SYS_PD_EVENT_XIAOMI_VERIFY:
        protocol.pd[pd_id].out.xiaomi_verify = value;
        /*
        bit 0: xiaomi cable 加密成功
        bit 1: xiaomi 100W 加密成功
        bit 2: xiaomi 120W 加密成功
        bit 3: xiaomi 200mA 取消补偿
        bit 4->7: xiaomi cable 电流能力,3,4,5,6A
        */
        break;
    case SYS_PD_EVENT_REPORT_PDO:
        if (!protocol.pd[pd_id].out.recv_src_pdo_count) {
            memset8((uint8_t*)&protocol.pd[pd_id].out.recv_src_pdo, 0, sizeof(protocol.pd[pd_id].out.recv_src_pdo));
        }
        protocol.pd[pd_id].out.recv_src_pdo[protocol.pd[pd_id].out.recv_src_pdo_count] = value;
        protocol.pd[pd_id].out.recv_src_pdo_count++;
        break;
    case SYS_PD_EVENT_CABLE_INFO:
		{
            uint32_t *ptr = (uint32_t *)value;
            protocol.pd[pd_id].out.cable_id_header_vdo = ptr[1];
            protocol.pd[pd_id].out.cable_id_header_xid = ptr[2];
            protocol.pd[pd_id].out.cable_product_vdo = ptr[3];
            protocol.pd[pd_id].out.cable_product_type_vdo = ptr[4];
		}
        break;
    case SYS_PD_EVENT_SNK_CAPS:
        break;
    case SYS_PD_EVENT_SNK_CAPS_EXT:
        {
            uint32_t *ptr = (uint32_t *)value;
            for(uint8_t i = 0;i < 6;i++) {
                PRINT((LOG_APP | INFO), "cap ext:%d,%X " NEWLINE, i,ptr[i]);
            }
            protocol.pd[pd_id].out.sink_vid = ptr[0] & 0xFFFF;
            protocol.pd[pd_id].out.sink_pid = ptr[0] >> 16;
            if(ptr[4] & 0x2000) {//读到手机支持AVS才会发AVS的档位，提高兼容性，要发pd_api_get_sink_cap_ext才能获取
                pd_api_src_send_avs_pdo(pd_id, true);
                pd_api_src_pdo_init(pd_id);
                pd_api_src_send_src_cap(pd_id);
                PRINT((LOG_APP | INFO), "AVS_SUPPORT:%X " NEWLINE, ptr[4]);
            }
        }
        break;
    case SYS_PD_EVENT_SNK_BATTERY_CAP:
        {
            uint32_t *ptr = (uint32_t *)value;
            for(uint8_t i= 0;i < 2;i++) {
                PRINT((LOG_APP | INFO), "sink battery cap: %d,%X " NEWLINE, i,ptr[i]);
            }
            protocol.pd[pd_id].out.sink_battery_cap = ptr[1] & 0xFFFF;
        }
        break;
    case SYS_PD_EVENT_SNK_BATTERY_STATUS:
        protocol.pd[pd_id].out.sink_battery_status = value >> 16;
        PRINT((LOG_APP | INFO), "sink battery status: %X " NEWLINE, value);
        break;
    case SYS_PD_EVENT_SNK_EPR_ALIVE://role = sink, EPR的状态
        break;
    default:
        break;
    }
}

//协议需要从系统获取参数
uint32_t sys_api_get_info(uint8_t id,enum sys_info_get type) {
    // union sys_api_data info = {0};
    #if SC2016_SC2017_3C1A
    if(id == 1) {
        if(((typec_ctrl[id].bmc_pin == PIN_CC2) && (protocol.typec[id].out.role))
        || (((protocol.typec[id].out.cc1_cc2_status_steady&0X0F) >= CC_RP_USB) && ((protocol.typec[id].out.cc1_cc2_status_steady&0X0F) <= CC_RP_3P0))) {
            id = CC2_PORT;
        }
    }
    #endif
    switch(type) {
    //协议获取系统电压电流，避免之前使用指针的方式
    case SYS_INFO_VPWR:
        return *adcval.port[id].vpwr_mv;
    case SYS_INFO_VMON:
        return *adcval.port[id].vmon_mv;
    case SYS_INFO_IBUS:
    case SYS_INFO_IMON:
        return *adcval.port[id].imon_ma;
    case SYS_INFO_ILIMIT:
        return power[id].target.current_ma;
    //MOS
    case SYS_INFO_MOS:
        return protocol.dpdm[id].out.mos;
    //PD
    case SYS_INFO_PD_DIS:
        return protocol.dpdm[id].out.pd_dis;
    //当前的CC,CV状态
    case SYS_INFO_CC_CV_STATE:
        return power[id].status.is_in_cc_status;
    //温度
    case SYS_INFO_PORT_TEMP:
    case SYS_INFO_TEMP_INNER:
    case SYS_INFO_BATTERY:
        return 25;
    //调压调流是否完成
    case SYS_INFO_ADJUST_READY:
        return SYS_ADJUST_NOT_READY;
    default:
        break;
    }
    return 0;
}

