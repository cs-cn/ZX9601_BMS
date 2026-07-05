#include  "all.h"

/*************************
端口电压电流采样初始化
*************************/
void port_power_actual_updata(void)
{
    #if USER_2016
    user_ports[0].actual_voltage_mv = adcval.port[0].vmon_mv;
    user_ports[0].actual_current_ma = adcval.port[0].imon_ma;

    user_ports[1].actual_voltage_mv = adcval.port[1].vmon_mv;
    user_ports[1].actual_current_ma = adcval.port[1].imon_ma;

    user_ports[2].actual_voltage_mv = adcval.port[2].vmon_mv;
    user_ports[2].actual_current_ma = adcval.port[2].imon_ma;

    user_ports[3].actual_voltage_mv = adcval.port[3].vmon_mv;
    user_ports[3].actual_current_ma = adcval.port[3].imon_ma;
    #else
    user_ports[0].actual_voltage_mv = adcval.port[0].vmon_mv;
    user_ports[0].actual_current_ma = adcval.port[0].imon_ma;
    
    user_ports[1].actual_voltage_mv = adcval.port[1].vmon_mv;
    user_ports[1].actual_current_ma = adcval.port[1].imon_ma;
    
    user_ports[2].actual_voltage_mv = adcval.port[2].vmon_mv;
    user_ports[2].actual_current_ma = adcval.port[2].imon_ma;
    
    user_ports[3].actual_voltage_mv = adcval.port[3].vmon_mv;
    user_ports[3].actual_current_ma = adcval.port[3].imon_ma;

    #endif
}




// 功率计算器
uint32_t calculate_port_power_fast(uint32_t voltage_mv, uint32_t current_ma)
{
    return (voltage_mv * current_ma + 0x80000) >> 20;
}

/**************************************
计算端口实际功率
*************************************/
uint8_t calculate_port_power(uint8_t port_id)
{
    if (user_ports[port_id].port_mos_en)
    {
        return (uint8_t)calculate_port_power_fast(
            *user_ports[port_id].actual_voltage_mv,
            *user_ports[port_id].actual_current_ma);
    }
    else
    {
        return 0;
    }
}

#if defined(SC2006)

// 端口电流采样方向
// 由于只有一个运放，需要分时复用
void handle_port_role_changes(void)
{
    switch (sys_ctrt.lsnss_selector_time)
    {
    case 0:
        if (get_port_role(3) == PORT_SINK)
        {
            hal_analog_csns_lssns_set(ENABLE, CSNS_LSSNS_DIR_N2P, CSNS_LSSNS_AGPIO7);
        }
        else
        {
            hal_analog_csns_lssns_set(ENABLE, CSNS_LSSNS_DIR_P2N, CSNS_LSSNS_AGPIO7);
        }
        break;

    case 26:
        if(get_port_role(2) == PORT_SINK)
        {
            hal_analog_csns_lssns_set(ENABLE, CSNS_LSSNS_DIR_N2P, CSNS_LSSNS_AGPIO8);
        }
        else
        {
            hal_analog_csns_lssns_set(ENABLE, CSNS_LSSNS_DIR_P2N, CSNS_LSSNS_AGPIO8); // Assuming different AGPIO for port1
        }
        break;
    }

    if (sys_ctrt.lsnss_selector_time < 50)
    {
        sys_ctrt.lsnss_selector_time++;
    }
    else
    {
        sys_ctrt.lsnss_selector_time = 0;
    }
}

#endif


void port_actual_power_Calculated(void)
{
    static uint8_t port_id = 0;

    // 计算当前端口的实际功率
    port_power_actual_updata();
    user_ports[port_id].actual_power_w = calculate_port_power(port_id);

    // 移动到下一个端口，如果超出端口数量则回到第一个端口
    port_id++;
    if (port_id >= PORT_NUM)
    {
        port_id = 0;
    }
}
