#include "all.h"

struct sys_ctrt_info sys_ctrt;
struct sys_battery_info sys_bat;

void battery_system_init(void)
{
    sys_bat.Number = 1;
    sys_bat.level  = 100; 
    sys_bat.eoc_voltage = 4450;     // 根据实际电池规格设置
    sys_bat.cut_off_voltage = 2750; // 根据实际电池规格设置
    sys_bat.project_software_flags = 0;
    sys_bat.state_flags = 0;
}

PortData user_ports[PORT_NUM];

// 轻负载检测相关配置
//***********************************************************************//
#define LIGHT_LOAD_CURRENT_TYPEC_MA 100 // Type-C端口轻负载电流阈值，单位：mA
#define LIGHT_LOAD_TIME_TYPEC_SEC 7200  // Type-C端口轻负载保护时间，单位：秒
#define LIGHT_LOAD_CURRENT_USBA_MA 100  // USB-A端口轻负载电流阈值，单位：mA
#define LIGHT_LOAD_TIME_USBA_SEC 30     // USB-A端口轻负载标志时间，单位：秒
#define LOW_CURRENT_MODE_TIME_SEC 7200  // 低电流模式持续时间，单位：秒
//***********************************************************************//

void Port_light_load_detection(void) // 1S
{
    uint8_t id = 0;
    static uint16_t light_load_time[PORT_NUM] = {0};

    if (sys_ctrt.low_current_mode)
    {
        if (++sys_ctrt.low_current_mode_time >= LOW_CURRENT_MODE_TIME_SEC)
        {
            sys_ctrt.low_current_mode_time = 0;
            sys_ctrt.low_current_mode = 0;
        }
        for (uint8_t id = 0; id < PORT_NUM; id++)
        {
            user_ports[id].light_load_flag = 0;
            light_load_time[id] = 0;
        }
        return;
    }

    for (id = 0; id < PORT_NUM; id++)
    {
        uint8_t port_type = get_port_type(id);
        uint16_t current_threshold = 0;
        uint16_t time_threshold = 0;

        // 根据端口类型设置阈值
        switch (port_type)
        {
        case PORT_TYPE_TYPEC:
            current_threshold = LIGHT_LOAD_CURRENT_TYPEC_MA;
            time_threshold = LIGHT_LOAD_TIME_TYPEC_SEC;
            break;
        case PORT_TYPE_USBA:
            current_threshold = LIGHT_LOAD_CURRENT_USBA_MA;
            time_threshold = LIGHT_LOAD_TIME_USBA_SEC;
            break;
        default:
            // 对于其他端口类型，重置计时器
            light_load_time[id] = 0;
            continue;
        }

        if (user_ports[id].port_mos_en)
        {
            if (get_port_actual_current(id) < current_threshold)
            {
                if (++light_load_time[id] >= time_threshold)
                {
                    user_ports[id].light_load_flag = 1;
                }
            }
            else
            {
                user_ports[id].light_load_flag = 0;
                light_load_time[id] = 0;
            }
        }
        else
        {
            user_ports[id].light_load_flag = 0;
            light_load_time[id] = 0;
        }
    }
}

uint8_t calculate_port_role_mask(void)
{
    uint8_t id = 0;
    uint8_t temp = 0;
    uint8_t temp_num = 0;

    // 构建端口角色掩码
    for (id = 0; id < PORT_NUM; id++)
    {
        if (get_port_steady_role(id) == PORT_SOURCE)
        {
            temp |= (0x01 << id); // SOURCE位掩码
            temp_num++;
        }
        else if (get_port_steady_role(id) == PORT_SINK)
        {
            temp |= (0x10 << id); // SINK位掩码
        }
    }

    sys_ctrt.port_role_source_num = temp_num;

    return temp;
}

void update_system_port_role(void)
{
    sys_ctrt.port_role = calculate_port_role_mask();
}

void fast_charge_management(void)
{
    static uint16_t timer = 0;

    if (is_power_supply_shared(1))
    {
        sys_ctrt.power_share = 1;
    }
    else
    {
        if (systick_state_keep((is_power_supply_shared(1) == 0), &timer, 5000))
        {
            sys_ctrt.power_share = 0;
        }
    }

#if ENABLE_PORT_BYPASS
    if ((bypass_ctrt.flag) ||
        (sys_ctrt.power_share) || 
        (sys_ctrt.dis_chg_close_fast_chg))
    {
        sys_ctrt.Fast_charging_protocol_EN = 0;
    }
    else
    {
        sys_ctrt.Fast_charging_protocol_EN = 1;
    }
#else
    if (sys_ctrt.power_share)
    {
        sys_ctrt.Fast_charging_protocol_EN = 0;
    }
    else
    {
        sys_ctrt.Fast_charging_protocol_EN = 1;
    }
#endif

    for (uint8_t id = 0; id < PORT_NUM; id++)
    {
        if (sys_ctrt.Fast_charging_protocol_EN == 0)
        {

#if 0
            if(get_port_role(id)==PORT_SOURCE)
            {
               settings_in_ram.typec.ch[id].rp = 1;//可以通过调整rp让苹果设备少拉电流
            }
#endif

            if (get_port_role(id) == PORT_SOURCE)
            {
#if ENABLE_USER_WIRELESS
                if (id == Wireless_Port_ID)
                {
                    if (get_wireless_drive_state() == WIRELESS_POWER_IIC)
                    {
                        wireless_set_drive_state(WIRELESS_POWER_DISCHG_FOLLOW);
                        settings_app.port[id].hiccup_trig = 1;
                        user_protect_ignore_fun();
                    }
                }
                else
                {
                    if (settings_in_ram.dpdm.ch[id].qc2_en)
                    {
                        port_fast_charging_ctrl(id, 0);
                        settings_app.port[id].hiccup_trig = 1;
#if ENABLE_SOFT_PROJECT
                        user_protect_ignore_fun();
#endif
                        PRINT((LOG_APP | INFO), "Fast_charging_protocol_EN_OFF" NEWLINE);
                    }
                }
#else
                if (settings_in_ram.dpdm.ch[id].qc2_en)
                {
                    port_fast_charging_ctrl(id, 0);
                    settings_app.port[id].hiccup_trig = 1;
                    user_protect_ignore_fun();
                    PRINT((LOG_APP | INFO), "Fast_charging_protocol_EN_OFF" NEWLINE);
                }
#endif
            }
        }
        else
        {
            if (settings_in_ram.dpdm.ch[id].qc2_en == 0)
            {
                port_fast_charging_ctrl(id, 1);
                settings_app.port[id].hiccup_trig = 1;

#if ENABLE_SOFT_PROJECT
                user_protect_ignore_fun();
#endif

                PRINT((LOG_APP | INFO), "Fast_charging_protocol_EN_ON" NEWLINE);
            }
#if ENABLE_USER_WIRELESS
            wireless_set_drive_state(WIRELESS_POWER_IIC);
#endif
        }
    }
}

#if ENABLE_DCDC_SELF_TEST
/********************************************************
8815A有概率初始化失败，因此每隔一段时间检查寄存器，
如果异常，则重新初始化。
********************************************************/
void init_8815A_check(void)
{
    static uint16_t rec_time = 0;

    if (systick_timeout(&rec_time, 250))
    {
        if (iicm[0].write.all_trig == 0)
        {
            if (sys_ctrt.SC8815_IIC00 != 0x19)
            {
                PRINT((LOG_APP | INFO), "iicm[0].write.all_trig");
                iicm[0].write.all_trig = 1;
            }
        }
    }
}
#endif

// 在死电池激活的情况下 IBT IBUS 最少设置1.5A
// 否则可能导致DCDC环路不工作
void dead_batter_fun(void)
{
    if ((get_battery_voltage() <= 2500) && (sys_ctrt.timestamp <= 5000))
    {
        sys_bat.dead_bat_set = 1;
    }
    else
    {
        sys_bat.dead_bat_set = 0;
    }
}


#if 0
// 查表函数（根据 pid 查 apple_Version)
void get_value_by_pid(uint16_t pid, uint16_t sink_battery_cap, uint16_t sink_battery_status)
{
    uint8_t battery_percentage = 0;
    for (uint8_t i = 0; i < TABLE_SIZE; i++)
    {
        if (lookup_table[i].pid == pid)
        {
            switch (lookup_table[i].apple_Version)
            {
            case 1:
                PRINT((LOG_POWER | INFO), "iPhone SE 2:");
                break;
            case 2:
                PRINT((LOG_POWER | INFO), "iPhone SE 3:");
                break;
            case 3:
                PRINT((LOG_POWER | INFO), "iPhone 13 mini:");
                break;
            case 4:
                PRINT((LOG_POWER | INFO), "iPhone 13 Pro:");
                break;
            case 5:
                PRINT((LOG_POWER | INFO), "iPhone 13 Pro Max:");
                break;
            case 6:
                PRINT((LOG_POWER | INFO), "iPhone 14:");
                break;
            case 7:
                PRINT((LOG_POWER | INFO), "iPhone 14 Plus:");
                break;
            case 8:
                PRINT((LOG_POWER | INFO), "iPhone 14 Pro:");
                break;
            case 9:
                PRINT((LOG_POWER | INFO), "iPhone 14 Pro Max:");
                break;
            case 10:
                PRINT((LOG_POWER | INFO), "iPhone 15:");
                break;
            case 11:
                PRINT((LOG_POWER | INFO), "iPhone 15 Plus:");
                break;
            case 12:
                PRINT((LOG_POWER | INFO), "iPhone 15 Pro:");
                break;
            case 13:
                PRINT((LOG_POWER | INFO), "iPhone 15 Pro Max:");
                break;
            case 14:
                PRINT((LOG_POWER | INFO), "iPhone 16:");
                break;
            case 15:
                PRINT((LOG_POWER | INFO), "iPhone 16 Plus:");
                break;
            case 16:
                PRINT((LOG_POWER | INFO), "iPhone 16 Pro:");
                break;
            case 17:
                PRINT((LOG_POWER | INFO), "iPhone 16 Pro Max:");
                break;
            case 18:
                PRINT((LOG_POWER | INFO), "iPhone 16e:");
                break;
            case 19:
                PRINT((LOG_POWER | INFO), "iPhone 17:");
                break;
            case 20:
                PRINT((LOG_POWER | INFO), "iPhone 17 Pro:");
                break;
            case 21:
                PRINT((LOG_POWER | INFO), "iPhone 17 Pro Max:");
                break;
            default:;
                break;
            }
            PRINT((LOG_POWER | INFO), " Battery Percentage: %d " NEWLINE,
                  (sink_battery_status * 100 + sink_battery_cap - 1) / sink_battery_cap);
            return;
        }
    }
}

#endif


