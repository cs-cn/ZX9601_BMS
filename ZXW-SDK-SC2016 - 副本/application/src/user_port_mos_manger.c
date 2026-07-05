#include  "all.h"
void mos_matching_control(void)
{
    uint8_t id = 0;

    #if ENABLE_ONE_MOS
        set_power_pstop(0, DISABLE);
    #endif

    // 遍历所有四个端口
    for (int id = 0; id < PORT_NUM; id++)
    {
        if (power[id].gate)
        {
            user_ports[id].port_mos_en = 1;
        }
        else
        {
            user_ports[id].port_mos_en = 0;
        }

        if (get_port_role(id) == PORT_SINK)
        {
            if ((sys_bat.high_voltage_project) ||
                sys_ctrt.charge_OTP ||
                sys_ctrt.charge_UTP ||
                get_port_project_flag(id))
            {
            #if ENABLE_ONE_MOS
                set_power_pstop(0, ENABLE);
            #else
                user_ports[id].port_mos_en = 0;
            #endif
            }
        }

        if (get_port_role(id)== PORT_SOURCE)
        {
            if ((sys_bat.cut_off) ||
                sys_ctrt.discharge_OTP ||
                sys_ctrt.discharge_UTP ||
                 get_port_project_flag(id))
            {
                user_ports[id].port_mos_en = 0;
            }
        }

        if (sys_ctrt.charge_port == 0)
        {
           if(get_port_role(1)==PORT_SINK)
           {
               user_ports[1].port_mos_en = 0;
           }
           if(get_port_role(2)==PORT_SINK)
           {
               user_ports[2].port_mos_en = 0;
           }
        }
        else if (sys_ctrt.charge_port == 1)
        {
           if(get_port_role(0)==PORT_SINK)
           {
               user_ports[0].port_mos_en = 0;
           }
           
           if(get_port_role(2)==PORT_SINK)
           {
               user_ports[2].port_mos_en = 0;
           }
        }
        else if (sys_ctrt.charge_port == 2)
        {
           if(get_port_role(0)==PORT_SINK)
           {
               user_ports[0].port_mos_en = 0;
           }
           
           if(get_port_role(1)==PORT_SINK)
           {
               user_ports[1].port_mos_en = 0;
           }
        }

        #if ENABLE_PORT_BYPASS
        if (bypass_ctrt.port_mos_flag[0] == 0)
        {
            user_ports[0].port_mos_en = 0;
        }

        if (bypass_ctrt.port_mos_flag[1] == 0)
        {
            user_ports[1].port_mos_en = 0;
        }
        #endif
    }
}

void mos_drive_ctrl(void)
{
    static uint8_t prev_mos_state[PORT_NUM] = {0}; // Initialize all to OFF state
    static uint8_t temp_state[PORT_NUM] = {0};
    static uint16_t temp_timer[PORT_NUM] = {0};

    for (uint8_t id = 0; id < PORT_NUM; id++)
    {
        if (prev_mos_state[id] != user_ports[id].port_mos_en)
        {
            prev_mos_state[id] = user_ports[id].port_mos_en; // Update state record

            if(id < PORT_NUM)
            {
                if (user_ports[id].port_mos_en)
                {
                    hal_analog_ndrv_en(id, true);
                }
                else
                {
                    hal_analog_ndrv_en(id, false);
                    hal_analog_ndrv_conf(id, DISABLE, ENABLE);
                    power_discharge_trig(id, POWER_DIS_ALL);
                }
            }
            else
            {
                if (user_ports[id].port_mos_en)
                {
                   settings_in_ram.iicm[1].reg[SC8815_ADDR_ARRAY_0X0C][1] |= 0x40;
                }
                else
                {
                   settings_in_ram.iicm[1].reg[SC8815_ADDR_ARRAY_0X0C][1] &= ~0x40;
                }
            }
        }

        if(id<3)
        {
            switch (temp_state[id])
            {
            case 0:
                if (systick_state_keep(((user_ports[id].port_mos_en)), &temp_timer[id], 5))
                {
                    hal_analog_ndrv_conf(id, ENABLE, DISABLE);
                    temp_state[id] = 1;
                }
                break;
            case 1:
                if (!power[id].gate)
                {
                    temp_state[id] = 0;
                }
                break;
            default:
                break;
            }
        }
    }
}
