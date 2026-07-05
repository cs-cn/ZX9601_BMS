#include "all.h"

#if ENABLE_IICS_APP

STRUCT_IICS iics;


void iics_write_ctrl(void) {

    //write data
    static uint8_t temp_state = 0;
    static uint16_t temp_timer = 0;

    uint8_t temp_num = 0;
    uint16_t temp_addr = 0;
    switch (temp_state)
    {
    case 0:
        if (systick_state_keep(((1)
        && (iics.reg_temp.data.trig)
        ), &temp_timer, 1)) {
            temp_state = 1;
        }
        break;
    case 1:
        temp_num = iics.reg_temp.data.num;
        temp_addr = iics.reg_temp.data.addr;
        if (iics.reg_temp.data.cmd) {//write cmd
            if (iics.reg_temp.data.crc_dis) {//crc_dis
                settings_covered_by_bytes(temp_addr, iics.reg_temp.data.data, temp_num);
                iics.reg_temp.data.trig = 0;
            } else {
                if (crc8_calc(iics.reg_temp.data.bytes, iics.reg_temp.data.num + 4, 0x07, 0x00)
                == iics.reg_temp.data.bytes[iics.reg_temp.data.num + 4]) {
                    settings_covered_by_bytes(temp_addr, iics.reg_temp.data.data, temp_num);
                iics.reg_temp.data.trig = 0;
                    temp_state = 0;
                }
                if (systick_state_keep(((1)
                ), &temp_timer, 4)) {
                    iics.reg_temp.data.bytes[0] = 0;
                    iics.reg_temp.data.trig = 0;
                    temp_state = 0;
                }
            }
        } else {
            iics.reg_temp.data.trig = 0;
            if(iics.reg_temp.data.type == IICS_DATA_TYPE_SETTINGS) {
                settings_get_bytes(temp_addr, iics.reg_temp.data.data, temp_num);
            }
            if(iics.reg_temp.data.type == IICS_DATA_TYPE_ADC) {
                memcpy8(iics.reg_temp.data.data, (uint8_t*)(((uint8_t*)&adc_ctrl) + temp_addr), temp_num);
            }
            if(iics.reg_temp.data.type == IICS_DATA_TYPE_PROTOCOL_PD) {
                memcpy8(iics.reg_temp.data.data, (uint8_t*)(((uint8_t*)&protocol.pd[0].out) + temp_addr), temp_num);
            }
            
            iics.reg_temp.data.bytes[iics.reg_temp.data.num + 4] = 
            crc8_calc(iics.reg_temp.data.bytes, iics.reg_temp.data.num + 4, 0x07, 0x00);
            temp_state = 0;
        }
        break;
    default:
        temp_state = 0;
        break;
    }
    if (iics.reg_temp.data.trig) {
        
    }
}

void iics_read_port_status(uint8_t id) {
    iics.reg_temp.port.role = port[id].out.role;
    iics.reg_temp.port.steady_role = port[id].out.steady_role;
    iics.reg_temp.port.gate = power[id].gate;
    iics.reg_temp.port.port_id = id;    
    iics.reg_temp.port.protocol_pd_flag = protocol_pd_out(id, PD_pd_flag);
    iics.reg_temp.port.protocol_pd_type = protocol_pd_out(id, PD_req_pdo_type);
    iics.reg_temp.port.protocol_data_role = protocol_pd_out(id, PD_data_role);
    iics.reg_temp.port.protocol_volt = power[id].protocol.voltage_mv;
    iics.reg_temp.port.protocol_curr = power[id].protocol.current_ma;
    iics.reg_temp.port.vbus_pwr = *adcval.port[id].vpwr_mv;
    iics.reg_temp.port.vbus_mon = *adcval.port[id].vmon_mv;
    iics.reg_temp.port.ibus = *adcval.port[id].imon_ma;
    iics.reg_temp.port.protect_falg = 0;
    iics.reg_temp.port.protocol_dpdm = protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE);
}

void iics_read_ctrl(void) {
    uint8_t temp_port_id;
    if (systick_timeout(&iics.read.timer, 100)) {
        temp_port_id = iics.reg_temp.port.port_id;
        if (!iics.reg_temp.port.port_id_fix) {
            while (1)
            {
                temp_port_id ++;
                if (temp_port_id >= PORT_NUM) {
                    temp_port_id = 0;
                }
                if (settings_in_ram.hardware.port_type[temp_port_id]) {
                    iics_read_port_status(temp_port_id);
                    break;                    
                }
            }
        }
        iics_read_port_status(iics.reg_temp.port.port_id);
        iics.reg_temp.port.crc = crc8_calc(iics.reg_temp.port.bytes, sizeof(iics.reg_temp.port.bytes) - 1, 0x07, 0x00);
        
        iics.reg_temp.read.heartbeat++;
        iics.reg_temp.read.crc = crc8_calc(iics.reg_temp.read.bytes, sizeof(iics.reg_temp.read.bytes) - 1, 0x07, 0x00);
    }
}

void iics_init(void) {
    if (settings_in_rom.iics.pin == 0) {
        return;
    }
    hal_iic_s_deinit(); 
    hal_iic_s_init(IIC_S_SRAM, settings_in_rom.iics.addr);
    hal_iic_enable_intr(ENABLE, 0X04);//从机地址匹配才会唤醒
    hal_pmu_set_wakeup(IIC_S_WAKEUP, ENABLE);
    hal_ate_config_test_iic_io(settings_in_rom.iics.pin - 1);    
    hal_iic_s_set_sram_addr((uint32_t *)iics.reg_temp.bytes, sizeof(STRUCT_IICS_REG));
}

void iics_module(void) {
    if (settings_in_rom.iics.pin == 0) {
        return;
    }
    iics_write_ctrl();
    iics_read_ctrl();
}
#endif
