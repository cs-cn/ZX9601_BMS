#include "all.h"

#if ENABLE_PORT_BYPASS

struct bypass_ctrt_info bypass_ctrt;

// 宏定义参数
#define VOLTAGE_THRESHOLD_MV             5500
#define VOLTAGE_THRESHOLD_MV_9V           9500
#define BYPASS_ROLE_CHECK_PERIOD_MS      5000
#define DCDC_ON_DELAY_MS                 2000  //刚进边充边防模式 DCDC关闭时间
#define BYPASS_CURRENT_THRESHOLD_MA      1500
#define DCDC_ON_CURRENT_THRESHOLD_MA     1000
#define DCDC_ON_CURRENT_HOLD_MS          2000  //放电电流变小 允许充电的时间
#define BYPASS_CURRENT_LOW_THRESHOLD_MA  200
#define BYPASS_CURRENT_LOW_HOLD_MS       60000

// 函数声明
static void check_port_roles(void);
static void manage_port_mos(void);
static void manage_dcdc_and_bypass_current(void);

// 三个端口共用电源的情况
void bypass_manage(void)
{
    // 检查端口角色
    check_port_roles();
    
    // 管理端口MOS管
    manage_port_mos();
    
    // 管理DCDC和旁路电流
    // manage_dcdc_and_bypass_current();
}

/**
 * @brief 检查端口角色并更新bypass flag
 */
static void check_port_roles(void)
{
    static uint16_t timer_no_role = 0;
    static uint8_t last_port_role = 0;

    // 如果同时存在充电和放电角色，则设置flag为1
    if ((sys_ctrt.port_role & 0x0F) && (sys_ctrt.port_role & 0xF0)) 
    {
        bypass_ctrt.flag = 1;
        timer_no_role = 0; // 重置计时器
#if ENABLE_USER_WIRELESS
        if (port_work_one_chg_wireless())
        {
            bypass_ctrt.flag = 2;
        }
#endif
    }
    else if (systick_state_keep(1, &timer_no_role, BYPASS_ROLE_CHECK_PERIOD_MS))
    {
        bypass_ctrt.flag = 0;
        bypass_ctrt.state = 0;
        bypass_ctrt.port_uabA_IN = 0;
        bypass_ctrt.port_uabA_IN_load = 0;
    }

    if (last_port_role != sys_ctrt.port_role)
    {
        last_port_role = sys_ctrt.port_role;
        bypass_ctrt.state = 0;
    }
}

/**
 * @brief 管理端口MOS管状态
 * @relase: a.流程状态机示意 0-> 默认状态 1->持续检测充电端口进入(充电端口进入后，切除所有放电，保持充电) 2->判断放电端口后，再根据需求开启放电的mos
 */
static void manage_port_mos(void)
{
    static uint16_t temp_mv = 0;
    switch (bypass_ctrt.state)
    {
    case 0:
        if (bypass_ctrt.flag)
        {
            bypass_ctrt.state = 1;
            if (bypass_ctrt.flag == 1)
            {
                temp_mv = VOLTAGE_THRESHOLD_MV;
            }else if (bypass_ctrt.flag == 2)
            {
                temp_mv = VOLTAGE_THRESHOLD_MV_9V;
            }
        }
        else
        {
            // 默认打开所有端口的MOS管
            for (int i = 0; i < PORT_NUM; i++)
            {
                bypass_ctrt.port_mos_flag[i] = 1;
            }
        }
        break;
    case 1:
        if (get_port_steady_role(0) == PORT_SINK)
        {
            bypass_ctrt.port_mos_flag[0] = 1;
            bypass_ctrt.port_mos_flag[1] = 0;
            bypass_ctrt.port_mos_flag[2] = 0;
            #if USER_2016
            bypass_ctrt.port_mos_flag[3] = 0;
            #endif

            if(get_port_actual_voltage(0) <= temp_mv)
            {
                bypass_ctrt.state = 2;
            }
        }
        else if (get_port_steady_role(1)  == PORT_SINK)
        {
            bypass_ctrt.port_mos_flag[0] = 0;
            bypass_ctrt.port_mos_flag[1] = 1;
            bypass_ctrt.port_mos_flag[2] = 0;
            #if USER_2016
            bypass_ctrt.port_mos_flag[3] = 0;
            #endif
            if (get_port_actual_voltage(1) <= temp_mv)
            {
                bypass_ctrt.state = 2;
            }
        }
        #if USER_2016 && SC2016_SC2017_3C1A
        else if (get_port_role(2)  == PORT_SINK)
        {
            bypass_ctrt.port_mos_flag[0] = 0;
            bypass_ctrt.port_mos_flag[1] = 0;
            bypass_ctrt.port_mos_flag[2] = 1;
            #if USER_2016
            bypass_ctrt.port_mos_flag[3] = 0;
            #endif
            if (get_port_actual_voltage(2) <= temp_mv)
            {
                bypass_ctrt.state = 2;
            }
        }
        #endif
        else
        {
            // 两个端口都是充电todo
        }

        break;
    case 2:
        // 处理端口0
        if (get_port_role(0) == PORT_SOURCE)
        {
            if (get_port_actual_voltage(0) <= temp_mv)
            {
                bypass_ctrt.port_mos_flag[0] = 1;
            }
            else
            {
                bypass_ctrt.port_mos_flag[0] = 0;
            }
        }
        else if (get_port_steady_role(0) == PORT_SINK)
        {
            bypass_ctrt.port_mos_flag[0] = 1;
        }

        // 处理端口1
        if (get_port_steady_role(1) == PORT_SOURCE)
        {
            if (get_port_actual_voltage(1) <= temp_mv)
            {
                bypass_ctrt.port_mos_flag[1] = 1;
            }
            else
            {
                bypass_ctrt.port_mos_flag[1] = 0;
            }
        }
        else if (get_port_steady_role(1) == PORT_SINK)
        {
            bypass_ctrt.port_mos_flag[1] = 1;
        }
        #if USER_2016 && SC2016_SC2017_3C1A
        // 处理端口2 C口
        if (get_port_role(2) == PORT_SOURCE)
        {
            if (get_port_actual_voltage(2) <= temp_mv)
            {
                bypass_ctrt.port_mos_flag[2] = 1;
            }
            else
            {
                bypass_ctrt.port_mos_flag[2] = 0;
            }
        }
        else if (get_port_role(2) == PORT_SINK)
        {
            bypass_ctrt.port_mos_flag[2] = 1;
        }
        #else
        // 处理端口2
        if (get_port_steady_role(2) == PORT_SOURCE)
        {
            if ((get_port_actual_voltage(0) <= temp_mv) || (get_port_actual_voltage(1) <= temp_mv))
            {
                bypass_ctrt.port_mos_flag[2] = 1;
            }
            else
            {
                bypass_ctrt.port_mos_flag[2] = 0;
            }
            bypass_ctrt.port_uabA_IN = 1;
        }
        #endif
        #if USER_2016
        // 处理端口3
        if (get_port_steady_role(3) == PORT_SOURCE) 
        {
            if ((get_port_actual_voltage(0) <= temp_mv) || (get_port_actual_voltage(1) <= temp_mv))
            {
                bypass_ctrt.port_mos_flag[3] = 1;
            }
            else
            {
                bypass_ctrt.port_mos_flag[3] = 0;
            }
            bypass_ctrt.port_uabA_IN = 1;
        }
        #endif
        break;

    default:
        break;
    }
}

/**
 * @brief 管理DCDC和旁路电流
 */
static void manage_dcdc_and_bypass_current(void)
{
    static uint16_t dcdc_on_time = 0;
    static uint16_t bypass_current_time = 0;
    static uint8_t bypass_state = 0;

    if (bypass_ctrt.flag)
    {
        uint16_t out_current = 0;
        uint8_t  sink_port_exists = 0;
        
        switch (bypass_state)
        {
        case 0:
            sys_ctrt.dcdc_off = 1;
            if (systick_timeout(&dcdc_on_time, DCDC_ON_DELAY_MS))
            {
                bypass_state = 1;
            }
            break;

        case 1:
            // 计算输出电流总和
            for (int id = 0; id < PORT_NUM; id++)
            {
                if ((get_port_role(id) == PORT_SOURCE) && (user_ports[id].port_mos_en))
                {
                    out_current += get_port_actual_current(id);
                }
            }

            if (out_current > BYPASS_CURRENT_THRESHOLD_MA)
            {
                sys_ctrt.dcdc_off = 1;
            }

            if (systick_state_keep((out_current < DCDC_ON_CURRENT_THRESHOLD_MA), &dcdc_on_time, DCDC_ON_CURRENT_HOLD_MS))
            {
                sys_ctrt.dcdc_off = 0;
            }

            if (systick_state_keep((out_current < BYPASS_CURRENT_LOW_THRESHOLD_MA), &bypass_current_time, BYPASS_CURRENT_LOW_HOLD_MS))
            {
                sys_ctrt.bypass_current = 1;
            }

            if (sys_ctrt.dcdc_off)
            {
                sys_ctrt.bypass_current = 0;
            }

            // 检查是否还有端口在充电
           
            for (int id = 0; id < PORT_NUM ; id++)
            { 
                if (get_port_role(id) == PORT_SINK)
                {
                    sink_port_exists = 1;
                    break;
                }
            }

            if (!sink_port_exists)
            {
                sys_ctrt.dcdc_off = 0;
                bypass_state = 0;
            }
            break;

        default:
            bypass_state = 0;
            break;
        }
    }
    else
    {
        sys_ctrt.bypass_current = 0;
        sys_ctrt.dcdc_off = 0;

        dcdc_on_time = 0;
        bypass_state = 0;
        bypass_current_time = 0;
    }
}
#endif
