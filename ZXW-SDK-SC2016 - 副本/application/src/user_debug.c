#include "all.h"

#if ENABLE_DEBUG_MODE

// 新增函数：一次性打印缓存的所有寄存器值
void iicm_print_cached_registers(uint8_t im)
{
      PRINT((LOG_IICM | INFO), "IICM %d Registers: ", im);
      for (uint8_t i = 0; i <= (0x17); i++)
      {
            PRINT((LOG_IICM | INFO), "%X:%X ", 0x00 + i, iicm[im].read.reg_temp[i]);
      }
      PRINT((LOG_IICM | INFO), NEWLINE);
}

void port_print(void)
{
      for (uint8_t id = 0; id < PORT_NUM; id++)
      {
            PRINT((LOG_POWER | INFO), "port_adc: %d %d %d %d ", id, *adcval.port[id].vpwr_mv, *adcval.port[id].vmon_mv,
                  *adcval.port[id].imon_ma);
            PRINT((LOG_POWER | INFO), "power_protocol: %d %d %d ", id, power[id].protocol.voltage_mv,
                  power[id].protocol.current_ma);
            PRINT((LOG_POWER | INFO), "power_target: %d %d %d ", id, power[id].target.voltage_mv,
                  power[id].target.current_ma);
            PRINT((LOG_POWER | INFO), "port: %d %d %d %d", id, port[id].in.state, port[id].out.role,
                  port[id].in.protect_lock);
    
            #if ENABLE_SOFT_PROJECT
            PRINT((LOG_POWER | INFO), "protect: %d %d %d %d", id, protect[id].software_flags,protect[id].temp_software_flags,protect[id].state);
            #endif

            PRINT((LOG_POWER | INFO), "" NEWLINE);
      }
}

void power_drive_print(void)
{
      for (uint8_t ip = 0; ip < 2; ip++)
      {

            PRINT((LOG_POWER | INFO), "power_drive: %d %d %d %d %d %d %d" NEWLINE, ip,
                  power[ip].drive.voltage_mv,
                  power[ip].drive.current_ma,
                  power[ip].drive.vinreg_voltage,
                  power[ip].drive.pstop_en,
                  power[ip].drive.role,
                  power[ip].drive.adc_total_output_curr);
      }
      
      
}

void print_sys_data(void)
{
      PRINT((LOG_APP | INFO), "ntc_data: %d %d %d %d %d %d" NEWLINE,
            sys_ctrt.bat_ntc_temp,
            sys_ctrt.pcb_ntc_temp,
            sys_ctrt.charge_OTP,
            sys_ctrt.charge_UTP,
            sys_ctrt.discharge_OTP,
            sys_ctrt.discharge_UTP);

      PRINT((LOG_APP | INFO), "sys_ctrt.port_role: %x " NEWLINE,
            sys_ctrt.port_role);
    

      PRINT((LOG_APP | INFO), "capacity: %d %d" NEWLINE,
            *adcval.battery_voltage,
            get_battery_capacity_percent());

      #if ENABLE_USER_DISPLAY
      PRINT((LOG_APP | INFO), "display: %d %d" NEWLINE, display.mode, protect[0].trig);
      #endif
    
      PRINT((LOG_APP | INFO), "discharge_budget: %d %d %d %d" NEWLINE,
            user_ports[0].power_budget_output,
            user_ports[1].power_budget_output,
            user_ports[0].power_budget_input,
            user_ports[1].power_budget_input);

#if ENABLE_PORT_BYPASS
      PRINT((LOG_APP | INFO), "bypass_ctrt.state:%d" NEWLINE, bypass_ctrt.state);
      PRINT((LOG_APP | INFO), "bypass_ctrt.flag:%d" NEWLINE, bypass_ctrt.flag);
      PRINT((LOG_APP | INFO), "bypass_ctrt.port_mos_flag[0]:%d" NEWLINE, bypass_ctrt.port_mos_flag[0]);
      PRINT((LOG_APP | INFO), "bypass_ctrt.port_mos_flag[1]:%d" NEWLINE, bypass_ctrt.port_mos_flag[1]);
      PRINT((LOG_APP | INFO), "bypass_ctrt.port_mos_flag[2]:%d" NEWLINE, bypass_ctrt.port_mos_flag[2]);
      PRINT((LOG_APP | INFO), "bypass_ctrt.port_mos_flag[3]:%d" NEWLINE, bypass_ctrt.port_mos_flag[3]);
#endif

      PRINT((LOG_APP | INFO), "power_share :%d" NEWLINE, sys_ctrt.power_share);

      PRINT((LOG_APP | INFO), "Fast_charging_protocol_EN:%d" NEWLINE, sys_ctrt.Fast_charging_protocol_EN);

      PRINT((LOG_APP | INFO), "charge_port :%d" NEWLINE, sys_ctrt.charge_port);

      for (int id = 0; id < PORT_NUM; id++)
      {
            PRINT((LOG_POWER | INFO), "actual_power_Calculated: %d %d %d %d" NEWLINE, id,
                  *user_ports[id].actual_voltage_mv,
                  *user_ports[id].actual_current_ma,
                  user_ports[id].actual_power_w);
      }

      PRINT((LOG_APP | INFO), "gate: %d %d %d %d  mos_en %d %d %d %d" NEWLINE,

            power[0].gate,
            power[1].gate,
            power[2].gate,
            power[3].gate,

            user_ports[0].port_mos_en,
            user_ports[1].port_mos_en,
            user_ports[2].port_mos_en,
            user_ports[3].port_mos_en 
            );


#if ENABLE_PORT_SELF_INSERTION
      PRINT((LOG_APP | INFO), "Port_self_insertion: %d %d %d %d %d" NEWLINE,

            sys_ctrt.timestamp,
            Port_self_insertion.port_plug_timestamp[0],
            Port_self_insertion.port_plug_timestamp[1],
            Port_self_insertion.port_plug_timestamp[2],
            Port_self_insertion.flag);
#endif
      
      PRINT((LOG_POWER | INFO), "power_sel: %d,%d,%d,%d" NEWLINE,
            user_ports[0].power_sel,
            user_ports[1].power_sel,
            user_ports[2].power_sel,
            user_ports[3].power_sel
            );
          
          
      PRINT((LOG_POWER | INFO), "pd phy: %d" NEWLINE,
            settings_in_ram.pd.comm.phy_path
            );    
          
          
      PRINT((LOG_POWER | INFO), "dpdm phy: %d %d %d %d" NEWLINE,
            settings_in_ram.dpdm.comm.phy_path1,
            settings_in_ram.dpdm.comm.phy_path2,
            port_dpdm_id[2],
            port_dpdm_id[3]
            );    
      PRINT((LOG_POWER | INFO), "ima: %d %d %d %d %d" NEWLINE,adc_ctrl.value[ADC_IBUS]
            ,adc_ctrl.value[ADC_IMONA],adc_ctrl.value[ADC_IMONB],adc_ctrl.value[ADC_IMONC],adc_ctrl.value[ADC_IMOND]); 
          
}

void debug_print(void)
{
      static uint16_t dbg_timer = 0;
      if (systick_timeout(&dbg_timer, 2000))
      {

#if LOG_EN
            PRINT((LOG_APP | INFO), "master" NEWLINE);
            port_print();
            power_drive_print();
            print_sys_data();      
            //USER_DEBUG_PRINT();        
            //iicm_print_cached_registers(0);
            //iicm_print_cached_registers(1);
            //battery_print_aging_info();
//             bms_debug_print();
            //test_crc8_validation();
            port_power_binding_print_timed();
#endif
      }
}

#endif
