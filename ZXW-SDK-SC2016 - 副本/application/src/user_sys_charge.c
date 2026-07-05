#include "all.h"

/**************************************
方法1：通过计算协议功率确认充电端口
方法2：先插入的充电端口为实际充电端口
*************************************/
#define CHOOSE_CHARGE_PORT_ALGORITHM 2

static uint8_t find_charge_port(void)
{
#if CHOOSE_CHARGE_PORT_ALGORITHM == 1

    uint32_t max_power = 0;
    uint8_t max_index = 0xff;

    // 遍历所有端口，找出功率最大的充电端口
    for (int id = 0; id < PORT_NUM; id++)
    {
        uint32_t port_power = 0;

        if (get_port_role(id) == PORT_SINK)
        {
            port_power = get_port_protocol_voltage(id) * get_port_protocol_current(id);

            if (port_power > max_power)
            {
                max_power = port_power;
                max_index = id;
            }
        }
    }

    if (max_power > 0)
    {
        return max_index;
    }
    else
    {
        return 0xff; // 没有找到有效的充电端口
    }

#elif CHOOSE_CHARGE_PORT_ALGORITHM == 2

    for (int id = 0; id < PORT_NUM; id++)
    {
        if (get_port_steady_role(id) == PORT_SINK)
        {
            return id; // 端口编号从1开始
        }
    }
    return 0xff;
#else

#error "Invalid method choice. Please define METHOD_CHOICE as 1 or 2."
#endif
}

void sys_charge_port_select(void)
{
    sys_ctrt.charge_port = find_charge_port();
    if (sys_ctrt.charge_port != 0xff)
    {
        if (systick_timeout(&sys_ctrt.change_timer, 60000) && (sys_ctrt.change_reduced_power < 10))
        {
            sys_ctrt.change_reduced_power += 1;
        }
    }else{
        sys_ctrt.change_reduced_power = 0;
        sys_ctrt.change_timer = 0;
    }
}

void charge_bat_eoc_det(void)
{
    static uint16_t eoc_time = 0;
    
    if(sys_ctrt.charge_port<2)
    {
       if (systick_state_keep(*adcval.port[sys_ctrt.charge_port].imon_ma<=300, &eoc_time, 60000))
        {
            sys_bat.eoc = 1;
        }
    }
    else
    {
        sys_bat.eoc = 0;
        eoc_time    = 0;
    }
}



#define TRICKLE_VOLTAGE  11300
#define TRICKLE_VOLTAGE_RE 11500

void trickle_chare_limit(void)
{
    static uint16_t trickle_time = 0;
    static uint16_t trickle_remove_time = 0;

    if(sys_ctrt.charge_port<2)
    {
        if (systick_state_keep(get_battery_voltage() < TRICKLE_VOLTAGE, &trickle_time, 500))
        {
            sys_bat.charge_trickle = 1;
        }
        else if (systick_state_keep(get_battery_voltage() >= TRICKLE_VOLTAGE_RE, &trickle_remove_time, 500))
        {
            sys_bat.charge_trickle = 0;
        }
    }
    else
    {
        sys_bat.charge_trickle = 0;
        trickle_time = 0;
        trickle_remove_time = 0;
    }
}






