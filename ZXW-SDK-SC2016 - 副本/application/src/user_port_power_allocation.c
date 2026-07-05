#include "all.h"

#if ENABLE_POWER_ALLOCATION

#if 0
void init_bat_bugget_level(void)
{
    uint16_t current_voltage = 0;
    uint8_t  target_level=0;


    current_voltage = get_battery_voltage();
    
    // 计算目标等级
    if(current_voltage >= 1800)
    {
        target_level = 2;
    }
    else if(current_voltage >= 1500)
    {
        target_level = 1;
    }
    else
    {
        target_level = 0;
    }
    sys_ctrt.bat_budget_level = target_level;
}


void check_bat_bugget_level(void)
{
    uint16_t current_voltage = 0;
    uint8_t  target_level=0;


    current_voltage = get_battery_voltage();
    
    // 计算目标等级
    if(current_voltage >= 1800)
    {
        target_level = 2;
    }
    else if(current_voltage >= 1500)
    {
        target_level = 1;
    }
    else
    {
        target_level = 0;
    }


     if(target_level > sys_ctrt.bat_budget_level)
     {
        ;
     }
     else 
     {
        sys_ctrt.bat_budget_level = target_level;
     }


     if(sys_ctrt.charge_port<=4) //充电允许恢复
     {
        sys_ctrt.bat_budget_level = target_level;
     }
}



void port_power_standard_budget(void)
{
    uint8_t port_role_temp = 0x00;
    uint8_t last_port_role_temp = 0x00;

    port_role_temp = sys_ctrt.port_role&0x0F;


    if(port_role_temp==0)
    {
       if(sys_ctrt.bat_budget_level==2)
       {
            sys_ctrt.power_budget_max = 166;
       }
       if(sys_ctrt.bat_budget_level==1)
       {
            sys_ctrt.power_budget_max = 134;
       }
       if(sys_ctrt.bat_budget_level==0)
       {
            sys_ctrt.power_budget_max = 106;
       }
    }


    if(port_role_temp!=last_port_role_temp)
    {
       if(sys_ctrt.port_role_source_num<=2)
       {
            if(get_port_role(0)==PORT_SOURCE)
            {

                if(sys_ctrt.power_budget_remaining>=100)
                {
                    user_ports[0].power_budget = 100;
                }
                else if(sys_ctrt.power_budget_remaining>=66)
                {
                    user_ports[0].power_budget = 66;
                }
                else if(sys_ctrt.power_budget_remaining>=30)
                {
                    user_ports[0].power_budget = 30;
                }
                else
                {
                    user_ports[0].power_budget = sys_ctrt.power_budget_remaining;
                }
                
                sys_ctrt.power_budget_remaining = sys_ctrt.power_budget_remaining-user_ports[0].power_budget;
            }

            if(get_port_role(1)==PORT_SOURCE)
            {
                if(sys_ctrt.power_budget_remaining>=140)
                {
                    user_ports[1].power_budget = 140;
                }
                else if(sys_ctrt.power_budget_remaining>=100)
                {
                    user_ports[1].power_budget = 100;
                }
                else if(sys_ctrt.power_budget_remaining>=66)
                {
                    user_ports[1].power_budget = 66;
                }
                else if(sys_ctrt.power_budget_remaining>=30)
                {
                    user_ports[1].power_budget = 30;
                }
                else
                {
                    user_ports[1].power_budget = sys_ctrt.power_budget_remaining;
                }
                sys_ctrt.power_budget_remaining = sys_ctrt.power_budget_remaining-user_ports[1].power_budget;
            }
            if(get_port_role(2)==PORT_SOURCE)
            {
                if(sys_ctrt.power_budget_remaining>=100)
                {
                    user_ports[2].power_budget = 100;
                }
                else if(sys_ctrt.power_budget_remaining>=66)
                {
                    user_ports[2].power_budget = 66;
                }
                else if(sys_ctrt.power_budget_remaining>=30)
                {
                    user_ports[2].power_budget = 30;
                }
                else
                {
                    user_ports[2].power_budget = sys_ctrt.power_budget_remaining;
                }
                sys_ctrt.power_budget_remaining = sys_ctrt.power_budget_remaining-user_ports[2].power_budget;
            }

            if(get_port_role(3)==PORT_SOURCE)
            {
                if(sys_ctrt.power_budget_remaining>=33)
                {
                    user_ports[3].power_budget = 33;
                }
                else
                {
                    user_ports[3].power_budget = sys_ctrt.power_budget_remaining;
                }
                sys_ctrt.power_budget_remaining = sys_ctrt.power_budget_remaining-user_ports[3].power_budget;
            }
       }
       else if(sys_ctrt.port_role_source_num<=3)
       {
           if(port_role_temp==0x07)
           {
                user_ports[0].power_budget = 33;
                user_ports[1].power_budget = 100;
                user_ports[2].power_budget = 33;
           }
           else if(port_role_temp==0x0B)
           {
                user_ports[0].power_budget = 33;
                user_ports[1].power_budget = 100;
                user_ports[3].power_budget = 33;
           }
           else if(port_role_temp==0x0D)
           {
                user_ports[0].power_budget = 100;
                user_ports[2].power_budget = 33;
                user_ports[3].power_budget = 33;
           }
           else if(port_role_temp==0x0E)
           {
                user_ports[1].power_budget = 100;
                user_ports[2].power_budget = 33;
                user_ports[3].power_budget = 33;
           }
       }
       else
       {
            user_ports[0].power_budget = 33;
            user_ports[1].power_budget = 100;
            user_ports[2].power_budget = 33;
            user_ports[3].power_budget = 33;
       }
        last_port_role_temp = port_role_temp;
    }
}
#endif
#define DEFAULT_SOURCE_POWER_BUDGET 30
#define DIS_CHARFE_OTP_TEMP     58
#define DIS_CHARFE_OTP_TEMP_RE  53
#define DIS_CHARFE_UTP_TEMP    -10
#define DIS_CHARFE_UTP_TEMP_RE -5

#define DEFAULT_SINK_POWER_BUDGET 18
#define CHARFE_OTP_TEMP    45
#define CHARFE_OTP_TEMP_RE 40
#define CHARFE_UTP_TEMP    0
#define CHARFE_UTP_TEMP_RE 5

static void handle_source_port_power_budget(uint8_t id, int8_t temp);
static void handle_sink_port_power_budget(uint8_t id, int8_t temp);

void handle_source_port_otp_utp_check(int8_t temp)
{
    if (temp >= DIS_CHARFE_OTP_TEMP)
    {
        sys_ctrt.discharge_OTP = 1;
    }

    if (temp <= DIS_CHARFE_UTP_TEMP)
    {
        sys_ctrt.discharge_UTP = 1;
    }
}

void handle_sink_port_otp_utp_check(int8_t temp)
{
    if (temp >= CHARFE_OTP_TEMP)
    {
        sys_ctrt.charge_OTP = 1;
    }

    if (temp <= CHARFE_UTP_TEMP)
    {
        sys_ctrt.charge_UTP = 1;
    }
}

void handle_port_otp_utp_recover(int8_t temp)
{
    if (sys_ctrt.discharge_OTP)
    {
        if (temp <= DIS_CHARFE_OTP_TEMP_RE)
        {
            sys_ctrt.discharge_OTP = 0;
        }
    }

    if (sys_ctrt.discharge_UTP)
    {
        if (temp >= DIS_CHARFE_UTP_TEMP_RE)
        {
            sys_ctrt.discharge_UTP = 0;
        }
    }

    if (sys_ctrt.charge_OTP)
    {
        if (temp <= CHARFE_OTP_TEMP_RE)
        {

            sys_ctrt.charge_OTP = 0;
        }
    }

    if (sys_ctrt.charge_UTP)
    {
        if (temp >= CHARFE_UTP_TEMP_RE)
        {
            sys_ctrt.charge_UTP = 0;
        }
    }
}
void port_power_power_budget_management(void)
{
    int8_t bat_temp = get_sys_bat_temp();
    int8_t pcb_temp = get_sys_pcb_temp();

    handle_source_port_otp_utp_check(bat_temp);
    handle_sink_port_otp_utp_check(bat_temp);

    for (int id = 0; id < 2; id++)
    {
        if (get_port_steady_role(id) == PORT_SOURCE)
        {
            handle_source_port_power_budget(id, bat_temp);
        }
        else if ((get_port_steady_role(id) == PORT_SINK) && (sys_ctrt.charge_port == id))
        {
            handle_sink_port_power_budget(id, bat_temp);
        }
    }
    
    handle_port_otp_utp_recover(bat_temp);
}

static void handle_source_port_power_budget(uint8_t id, int8_t temp)
{
    typedef struct
    {
        uint8_t mode;     // 1:指定的降功率模式
        int8_t threshold; // 触发降功率温度阈值
        int8_t recovery;  // 恢复温度阈值
        uint8_t powerA;   // 降功率后的功率值->端口A
        uint8_t powerB;   // 降功率后的功率值->端口B
    }discharge_power_thresholds_struct;

    static discharge_power_thresholds_struct discharge_power_thresholds[4];
    static int8_t discharg_power_budget_state = 0;

    /* Demand:多口放电功率不同 */
    if((get_port_steady_role(0) == PORT_SOURCE) && (get_port_steady_role(1) == PORT_SOURCE) && (get_port_steady_role(2) == PORT_SOURCE))
    {
        discharge_power_thresholds_struct typeB[] = {
            {2, -100, -90, 0 , 0},   // 低温-2 低于0度 5度恢复 设置12W 0度包含 -1 度才降額，恢復不包含，写5度就是5度恢复
            {2, -100, -90, 0 , 0},   // 低温-1 低于0度 5度恢复 设置12W
            {2, 37  , 32 , 45, 0},   // 高温+1 超过41度 38度恢复 24W
            {2, 45  , 40 , 30, 0}    // 高温+2 超过46度 44度恢复 12W
        };
        memcpy(discharge_power_thresholds, typeB, sizeof(typeB));
    }
    else if((get_port_steady_role(0) == PORT_SOURCE) && (get_port_steady_role(1) == PORT_SOURCE))
    {
        discharge_power_thresholds_struct typeA[] = {
            {1, -100, -90, 0 , 0},   // 低温-2 低于0度 5度恢复 设置12W 0度包含 -1 度才降額，恢復不包含，写5度就是5度恢复
            {1, -100, -90, 0 , 0},   // 低温-1 低于0度 5度恢复 设置12W
            {1, 43  , 38 , 45, 30},   // 高温+1 超过38度 33度恢复 24W
            {1, 50  , 45 , 30, 20}    // 高温+2 超过46度 44度恢复 12W
        };     
        memcpy(discharge_power_thresholds, typeA, sizeof(typeA));
    }
    else if((get_port_steady_role(0) == PORT_SOURCE) && (get_port_steady_role(2) == PORT_SOURCE))
    {
        discharge_power_thresholds_struct typeB[] = {
            {2, -100, -90, 0 , 0},   // 低温-2 低于0度 5度恢复 设置12W 0度包含 -1 度才降額，恢復不包含，写5度就是5度恢复
            {2, -100, -90, 0 , 0},   // 低温-1 低于0度 5度恢复 设置12W
            {2, 37  , 32 , 45, 0},   // 高温+1 超过41度 38度恢复 24W
            {2, 45  , 40 , 30, 0}    // 高温+2 超过46度 44度恢复 12W
        };
        memcpy(discharge_power_thresholds, typeB, sizeof(typeB));
    }
    else
    {
        discharge_power_thresholds_struct typeC[] = {
            {2, -100, -90, 0, 0},   // 低温-2 低于0度 5度恢复 设置12W 0度包含 -1 度才降額，恢復不包含，写5度就是5度恢复
            {2, -100, -90, 0 , 0},   // 低温-1 低于0度 5度恢复 设置12W
            {2, 48 , 40 , 14, 0},   // 高温+1 超过41度 38度恢复 24W
            {2, 100 , 95 , 0,  0}    // 高温+2 超过46度 44度恢复 12W
        };
        memcpy(discharge_power_thresholds, typeC, sizeof(typeC));        
    }

    /* 情况1：系统级过温或低温保护触发，强制关闭功率 */
    if ((sys_ctrt.discharge_OTP) || (sys_ctrt.discharge_UTP))
    {
        user_ports[id].power_budget_output = 0;
        discharg_power_budget_state = 0;
    }
    /* 情况2：温度处于低温-2区间 */
    else if (temp <= discharge_power_thresholds[0].threshold)
    {
        user_ports[id].power_budget_output = discharge_power_thresholds[0].powerA;
        discharg_power_budget_state = -2;
    }
    /* 情况3：温度处于低温-1区间 */
    else if (temp <= discharge_power_thresholds[1].threshold)
    {
        /* 如果之前处于更低的温度区间（-2区间），需要检查是否达到恢复条件 */
        if (discharg_power_budget_state <= -2)
        {
            /* 达到低温恢复条件：温度≥x，恢复到-1区间的功率 */
            if (temp >= discharge_power_thresholds[0].recovery)
            {
                user_ports[id].power_budget_output = discharge_power_thresholds[1].powerA;
                discharg_power_budget_state = -1;
            }
            /* 未达到恢复条件，保持-2区间的功率 */
            else
            {
                user_ports[id].power_budget_output = discharge_power_thresholds[0].powerA;
                discharg_power_budget_state = -2;
            }
        }
        /* 不是从更低温度区间过来的，直接应用-1区间的功率 */
        else
        {
            user_ports[id].power_budget_output = discharge_power_thresholds[1].powerA;
            discharg_power_budget_state = -1;
        }
    }
    /* 情况4：温度处于正常区间或高温+1区间的边界 */
    else if (temp <= discharge_power_thresholds[2].threshold)
    {
        /* 如果之前处于低温区间（-1或-2），检查是否达到低温恢复条件 */
        if (discharg_power_budget_state <= -1)
        {
            if (temp >= discharge_power_thresholds[1].recovery)
            {
                user_ports[id].power_budget_output = DEFAULT_SOURCE_POWER_BUDGET;
                discharg_power_budget_state = 0;
            }
            else
            {
                user_ports[id].power_budget_output = discharge_power_thresholds[1].powerA;
                discharg_power_budget_state = -1;
            }
        }
        /* 如果之前处于高温区间（+1或+2），检查是否达到高温恢复条件 */
        else if (discharg_power_budget_state >= 1)
        {
            /* 达到高温恢复条件，恢复到正常功率 */
            if (temp <= discharge_power_thresholds[2].recovery)
            {
                user_ports[id].power_budget_output = DEFAULT_SOURCE_POWER_BUDGET;
                discharg_power_budget_state = 0;
            }
            /* 未达到恢复条件，保持高温+1区间的功率 */
            else
            {
                if(discharge_power_thresholds[id].mode == 1)
                {
                    user_ports[0].power_budget_output = discharge_power_thresholds[2].powerA;
                    user_ports[1].power_budget_output = discharge_power_thresholds[2].powerB;
                }
                else if(discharge_power_thresholds[id].mode == 2)
                {
                    user_ports[id].power_budget_output = discharge_power_thresholds[2].powerA;
                }
                discharg_power_budget_state = 1;
            }
        }
        /* 既不是从低温来也不是从高温来，处于正常区间 */
        else
        {
            user_ports[id].power_budget_output = DEFAULT_SOURCE_POWER_BUDGET;
            discharg_power_budget_state = 0;
        }
    }
    /* 情况5：温度处于高温+2区间的边界，具体取决于模式） */
    else if (temp <= discharge_power_thresholds[3].threshold)
    {
        /* 如果之前处于更高的温度区间（+2），检查是否达到恢复条件 */
        if (discharg_power_budget_state >= 2)
        {
            if (temp <= discharge_power_thresholds[3].recovery)
            {
                if(discharge_power_thresholds[id].mode == 1)
                {
                    user_ports[0].power_budget_output = discharge_power_thresholds[2].powerA;
                    user_ports[1].power_budget_output = discharge_power_thresholds[2].powerB;
                }
                else if(discharge_power_thresholds[id].mode == 2)
                {
                    user_ports[id].power_budget_output = discharge_power_thresholds[2].powerA;
                }
                discharg_power_budget_state = 1;
            }
            else
            {
                if(discharge_power_thresholds[id].mode == 1)
                {
                    user_ports[0].power_budget_output = discharge_power_thresholds[3].powerA;
                    user_ports[1].power_budget_output = discharge_power_thresholds[3].powerB;
                }
                else if(discharge_power_thresholds[id].mode == 2)
                {
                    user_ports[id].power_budget_output = discharge_power_thresholds[3].powerA;
                }
                discharg_power_budget_state = 2;
            }
        }
        /* 不是从更高温度区间过来的，进入高温+1区间 */
        else
        {
            if(discharge_power_thresholds[id].mode == 1)
            {
                user_ports[0].power_budget_output = discharge_power_thresholds[2].powerA;
                user_ports[1].power_budget_output = discharge_power_thresholds[2].powerB;
            }
            else if(discharge_power_thresholds[id].mode == 2)
            {
                user_ports[id].power_budget_output = discharge_power_thresholds[2].powerA;
            }
            discharg_power_budget_state = 1;
        }
    }
    /* 情况6：温度超过最高阈值，进入高温+2区间 */
    else
    {
        if(discharge_power_thresholds[id].mode == 1)
        {
            user_ports[0].power_budget_output = discharge_power_thresholds[3].powerA;
            user_ports[1].power_budget_output = discharge_power_thresholds[3].powerB;
        }
        else if(discharge_power_thresholds[id].mode == 2)
        {
            user_ports[id].power_budget_output = discharge_power_thresholds[3].powerA;
        }
        discharg_power_budget_state = 2;
    }
}

static void handle_sink_port_power_budget(uint8_t id, int8_t temp)
{
    //
    // 格式: {温度阈值, 恢复温度, 设置功率}
    // 低温: 降功率温度15度, 恢复温度20度, 设置功率6瓦
    static const struct
    {
        int8_t threshold; // 触发降功率温度阈值
        int8_t recovery;  // 恢复温度阈值
        uint8_t power;    // 降功率后的功率值
    } charge_power_thresholds[] = {
        {-100, -90, 0 }, // 低温-2  低于15度，20度恢复 设置功率15W
        {10, 15, 12 }, // 低温-1  低于15度，20度恢复 设置功率15W
        {40  , 35 , 12}, // 高温+1  高于40度且低于45度，30度恢复，设置功率15W
        {100  , 90 , 30}  // 高温+2  高于45度，35度恢复，设置功率12W
    };

    static int8_t charg_power_budget_state = 0;

    if ((sys_ctrt.discharge_OTP) || (sys_ctrt.discharge_UTP))
    {
        user_ports[id].power_budget_input = 0;
        charg_power_budget_state = 0;
    }
    else if (temp <= charge_power_thresholds[0].threshold)
    {
        user_ports[id].power_budget_input = charge_power_thresholds[0].power;
        charg_power_budget_state = -2;
    }
    else if (temp <= charge_power_thresholds[1].threshold)
    {
        if (charg_power_budget_state <= -2)
        {
            if (temp >= charge_power_thresholds[0].recovery)
            {
                user_ports[id].power_budget_input = charge_power_thresholds[1].power;
                charg_power_budget_state = -1;
            }
            else
            {
                user_ports[id].power_budget_input = charge_power_thresholds[0].power;
                charg_power_budget_state = -2;
            }
        }
        else
        {
            user_ports[id].power_budget_input = charge_power_thresholds[1].power;
            charg_power_budget_state = -1;
        }
    }
    else if (temp <= charge_power_thresholds[2].threshold)
    {
        if (charg_power_budget_state <= -1)
        {
            if (temp >= charge_power_thresholds[1].recovery)
            {
                user_ports[id].power_budget_input = DEFAULT_SINK_POWER_BUDGET;
                charg_power_budget_state = 0;
            }
            else
            {
                user_ports[id].power_budget_input = charge_power_thresholds[1].power;
                charg_power_budget_state = -1;
            }
        }
        else if (charg_power_budget_state >= 1)
        {
            if (temp <= charge_power_thresholds[2].recovery)
            {
                user_ports[id].power_budget_input = DEFAULT_SINK_POWER_BUDGET;
                charg_power_budget_state = 0;
            }
            else
            {
                user_ports[id].power_budget_input = charge_power_thresholds[2].power;
                charg_power_budget_state = 1;
            }
        }
        else
        {
            user_ports[id].power_budget_input = DEFAULT_SINK_POWER_BUDGET;
            charg_power_budget_state = 0;
        }
    }
    else if (temp <= charge_power_thresholds[3].threshold)
    {
        if (charg_power_budget_state >= 2)
        {
            if (temp <= charge_power_thresholds[3].recovery)
            {
                user_ports[id].power_budget_input = charge_power_thresholds[2].power;
                charg_power_budget_state = 1;
            }
            else
            {
                user_ports[id].power_budget_input = charge_power_thresholds[3].power;
                charg_power_budget_state = 2;
            }
        }
        else
        {
            user_ports[id].power_budget_input = charge_power_thresholds[2].power;
            charg_power_budget_state = 1;
        }
    }
    else
    {
        user_ports[id].power_budget_input = charge_power_thresholds[3].power;
        charg_power_budget_state = 2;
    }
}

void soc_update_power_budget(void)
{
#if ENABLE_PORT_BYPASS
    if (bypass_ctrt.flag)
    {
        return;
    }
#endif
    static uint8_t once_flag[PORT_NUM] = {0};
    static uint8_t chg_cnt[PORT_NUM] = {0};

    for (int id = 0; id < PORT_NUM; id++)
    {
        uint8_t role = get_port_steady_role(id);

        if (role == PORT_NONE)
        {
            user_ports[id].power_budget_output = 0;
            user_ports[id].power_budget_input  = 0;
            user_ports[id].power_budget_output_last = 0;
            user_ports[id].power_budget_input_last = 0;
            user_ports[id].chg_timer = 0;
            once_flag[id] = 0;
            chg_cnt[id] = 0;
        }

        /* source power budget */
        if (role == PORT_SOURCE)
        {
            // if (get_battery_capacity_percent() >= 80)
            // {
            //     if (user_ports[id].power_budget_output >= 30)
            //     {
            //         user_ports[id].power_budget_output = 30;
            //     }
            // }else if (get_battery_capacity_percent() >= 30)
            // {
            //     if (user_ports[id].power_budget_output >= 20)
            //     {
            //         user_ports[id].power_budget_output = 20;
            //     }
            // }
            // else
            // {
            //     user_ports[id].power_budget_output = 10;
            // }
            
            if (user_ports[id].power_budget_output != user_ports[id].power_budget_output_last)
            {

                PRINT((LOG_POWER | INFO), 
                      "power_budget_output_update: %d %d" NEWLINE,
                      id,
                      user_ports[id].power_budget_output);

                user_ports[id].power_budget_output_last = user_ports[id].power_budget_output;

                update_power_budget_output(id, user_ports[id].power_budget_output_last);
            }
        }

        /* sink power budget */
        else if ((role == PORT_SINK) && (sys_ctrt.charge_port == id))
        {
            // if (user_ports[id].power_budget_input > 12 &&  get_battery_capacity_percent() <= 30)
            // {
            //     user_ports[id].power_budget_input = 12;
            // }
            
            // if (sys_ctrt.change_reduced_power >= 10)
            // {
            //     user_ports[id].power_budget_input = 12;
            // }

            if (!once_flag[id] && systick_timeout(&user_ports[id].chg_timer, 60000))
            {
                if (++chg_cnt[id] >= 10)
                {
                    once_flag[id] = 1;
                }
            }else if (once_flag[id])
            {
                user_ports[id].power_budget_input = 15;
            }
            
            if (user_ports[id].power_budget_input != user_ports[id].power_budget_input_last)
            {
                PRINT((LOG_POWER | INFO),
                      "power_budget_input_update: %d %d" NEWLINE,
                      id,
                      user_ports[id].power_budget_input);

                user_ports[id].power_budget_input_last = user_ports[id].power_budget_input;

                update_power_budget_input(id, user_ports[id].power_budget_input_last);
            }
        }
    }
}

void update_power_budget_input(uint8_t id, uint8_t power)
{
    sys_ctrt.charge_power = power;

    settings_in_ram.charge[id].input_watt_pd = power;
    settings_in_ram.charge[id].input_watt_dpdm = MIN(power, settings_in_rom.settings.charge[id].input_watt_dpdm);
    settings_in_ram.charge[id].input_watt_afcp = power;

    port[id].out.snk.cv_update = true;
}

void update_power_budget_output(uint8_t id, uint8_t power)
{
    if(power <= 10){
        sys_ctrt.dis_chg_close_fast_chg = 1;
    }else{
        sys_ctrt.dis_chg_close_fast_chg = 0;
        power_limit_pdo_set(id, power);
        if ((1) && (settings_in_rom.port[id].change_pdo_error_det_time) 
        && ((protocol_pd_out(id, PD_pd_flag)) || (protocol_dpdm_out(id, SYS_DPDM_EVENT_SET_DPDM_STATE) <= OUT_QC2_5V)))
        {
            settings_app.port[id].hiccup_trig = 2;
        }
        else
        {
            settings_app.port[id].hiccup_trig = 1;
        }
    }
}


#endif
