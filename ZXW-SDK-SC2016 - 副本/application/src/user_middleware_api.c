#include  "all.h"


int8_t get_sys_bat_temp(void)
{
    return sys_ctrt.bat_ntc_temp;
}
 
int8_t get_sys_pcb_temp(void)
{
    return sys_ctrt.pcb_ntc_temp;
}
 
 
uint8_t get_port_type(uint8_t id)
{
    if (id >= PORT_NUM) {
        return PORT_TYPE_NONE;
    }
    
    return settings_in_ram.hardware.port_type[id];
}

/**
 * @brief 获取指定端口的协议类型
 * @param id 端口ID
 * @return 协议状态值
 */
uint8_t get_port_protocol(uint8_t id)
{
    return protocol_dpdm_out(id,SYS_DPDM_EVENT_SET_DPDM_STATE);
}

/**
 * @brief 获取指定端口当前角色
 * @param id 端口ID
 * @return 端口角色值
 */
uint8_t get_port_role(uint8_t id)
{
    return port[id].out.role;
}

/**
 * @brief 获取指定端口的稳定角色
 * @param id 端口ID
 * @return 稳定角色值
 */
uint8_t get_port_steady_role(uint8_t id)
{
    return port[id].out.steady_role;
}

/**
 * @brief 获取指定端口的协议电压
 * @param id 端口ID
 * @return 电压值(mV)
 */
uint16_t get_port_protocol_voltage(uint8_t id)
{
    return power[id].protocol.voltage_mv;
}

/**
 * @brief 获取指定端口的协议电流
 * @param id 端口ID
 * @return 电流值(mA)
 */
uint16_t get_port_protocol_current(uint8_t id)
{
    return power[id].protocol.current_ma;
}

/**
 * @brief 获取指定端口的目标电压
 * @param id 端口ID
 * @return 目标电压值(mV)
 */
uint16_t get_port_target_voltage(uint8_t id)
{
    return power[id].target.voltage_mv;
}

/**
 * @brief 获取指定端口的目标电流
 * @param id 端口ID
 * @return 目标电流值(mA)
 */
uint16_t get_port_target_current(uint8_t id)
{
    return power[id].target.current_ma;
}

/**
 * @brief 获取指定端口的实际电压
 * @param id 端口ID
 * @return 实际电压值(mV)
 */
uint16_t get_port_actual_voltage(uint8_t id)
{
    return *user_ports[id].actual_voltage_mv;
}

/**
 * @brief 获取指定端口的实际电流
 * @param id 端口ID
 * @return 实际电流值(mA)
 */
uint16_t get_port_actual_current(uint8_t id)
{
    return *user_ports[id].actual_current_ma;
}

/**
 * @brief 获取系统错误状态
 */
uint8_t get_port_error_state(uint8_t id)
{
    #if ENABLE_SOFT_PROJECT
    
    return protect[id].trig;
    
    #else
    
    return 0;
    
    #endif
}

uint8_t get_sys_ntc_project_flag(void)
{
    return sys_ctrt.ntc_project_software_flags;
}

uint8_t get_port_project_flag(uint8_t id)
{
    #if ENABLE_SOFT_PROJECT
    
    return protect[id].software_flags;
    
    #else
    
    return 0;
    
    #endif
}

/**
 * @brief 设置指定通道的 PSTOP 状态
 * @param ip 通道索引
 * @param state 0: 禁止  1: 使能  ps:0 代表PSTOP可以被正常控制 1:代表PSTOP不能被正常控制。
 */
void set_power_pstop(uint8_t ip, uint8_t state)
{
    if (state)
        sys_ctrt.dcdc_pstop |=  (1 << ip);   // 置位
    else
        sys_ctrt.dcdc_pstop &= ~(1 << ip);   // 清零

    // if (!state)
    // {
    //     /* 增加校验 只有DCDC初步设置没问题后 才能开启对PSTOP的操控 */
    //     if(ip == 0 && (*sys_ctrt.SC8815_IIC00 == settings_in_ram.iicm[0].reg[0][1]))
    //     {
    //         sys_ctrt.dcdc_pstop &= ~(1 << ip);   // 清零
    //     }
    //     else
    //     {
    //         sys_ctrt.dcdc_pstop |=  (1 << ip);   // 置位
    //     }
    // }
    // else 
    //     sys_ctrt.dcdc_pstop |=  (1 << ip);   // 置位
}


/**
 * @brief 获取指定通道的 PSTOP 状态
 * @param ip 通道索引
 * @return 1: 使能  0: 禁止 ps:0 代表PSTOP可以被正常控制 1:代表PSTOP不能被正常控制。
 */
uint8_t get_power_pstop(uint8_t ip)
{
    return (sys_ctrt.dcdc_pstop >> ip) & 0x01;
}

uint16_t get_battery_capacity_percent(void)
{
    #if ENABLE_USER_CAPACITY
    return soc_out_data.soc / 100;
    #else 
    return  0;
    #endif
}


uint16_t get_battery_voltage(void)
{
    return *adcval.battery_voltage;
}
