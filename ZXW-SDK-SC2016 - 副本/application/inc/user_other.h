#ifndef __USER_OTHER_H_
#define __USER_OTHER_H_

#include "public.h"

typedef struct
{
    uint16_t pid;
    uint8_t apple_Version;
} LookupTable_t;

// 查找表（pid -> apple_Version）
static const LookupTable_t lookup_table[] = {
    {0x750B, 1}, // iphone SE二代
    {0x7507, 2}, // iphone SE三代

    {0x7509, 3}, // iphone 13mini
    {0x7509, 4}, // iphone 13Pro
    {0x750A, 5}, // iphone 13Pro Max

    {0x750E, 6}, // iphone 14
    {0x750D, 7}, // iphone 14Plus
    {0x750E, 8}, // iphone 14Pro
    {0x750F, 9}, // iphone 14Pro Max

    {0x7510, 10}, // iphone 15
    {0x7511, 11}, // iphone 15Plus
    {0x7512, 12}, // iphone 15Pro
    {0x7513, 13}, // iphone 15Pro Max

    {0x7515, 14}, // iphone 16
    {0x7515, 15}, // iphone 16Plus
    {0x7517, 16}, // iphone 16Pro
    {0x7517, 17}, // iphone 16Pro Max
    {0x751C, 18}, // iphone 16e

    {0x751B, 19}, // iphone 17
    {0x7519, 20}, // iphone 17Pro
    {0x7519, 21}, // iphone 17Pro Max
};

#define TABLE_SIZE (sizeof(lookup_table) / sizeof(lookup_table[0]))

struct sys_battery_info
{
    uint8_t Number;
    uint16_t level;
    uint16_t eoc_voltage;
    uint16_t cut_off_voltage;
 
    union
    {
        struct
        {
            uint8_t high_voltage_project : 1;
            uint8_t bat_project_rec : 7;
        };
        uint8_t project_software_flags;
    };

    union
    {
        struct
        {
            uint8_t eoc : 1;
            uint8_t cut_off : 1;
            uint8_t charge_trickle : 1;
            uint8_t dead_bat_set : 1;
            uint8_t state_flags_rec : 4;
        };
        uint8_t state_flags;
    };
};
extern struct sys_battery_info sys_bat;

struct sys_ctrt_info
{
    uint32_t timestamp;                // 系统时间戳 单位 1MS
    uint8_t Fast_charging_protocol_EN; // 快充协议开关位
    uint8_t power_share;
    uint8_t user_protect_ignore; // 保护忽略
    uint8_t charge_power;        // 系统充电功率
    uint8_t port_role;           // 系统端口角色
    uint8_t port_role_source_num;
    uint8_t charge_port;         // 系统充电端口
    uint8_t low_current_mode;    // 小电流模式
    uint8_t manual_shutdown;     // 手动关机标志位
    uint8_t porject_shutdown;    // 保护关机标志位
    uint8_t dcdc_off;            // DCDC开关标志
    uint8_t locked_bms_read;
    uint8_t bypass_current;

    int8_t bat_ntc_temp; // 电池温度
    int8_t pcb_ntc_temp; // PCB温度

    uint8_t power_budget_max;       // 最大功率
    uint8_t power_budget_remaining; // 剩余功率
    uint8_t bat_budget_level;

    uint16_t low_current_mode_time; // 小电流时间
    uint16_t user_protect_ignore_time;
    
    uint8_t change_reduced_power;
    uint16_t change_timer;

    uint8_t    dis_chg_close_fast_chg;       
    uint16_t lsnss_selector_time;
    uint8_t    *SC8815_IIC00;
    union
    {
        struct
        {
            uint8_t power_1 : 1;
            uint8_t power_2 : 1;
            uint8_t power_3 : 1;
            uint8_t power_4 : 1;
            uint8_t reserved_bit : 4;
        };
        uint8_t dcdc_pstop;
    };
    union
    {
        struct
        {
            uint8_t charge_OTP : 1;    // otp
            uint8_t charge_UTP : 1;    // utp
            uint8_t discharge_OTP : 1; // otp
            uint8_t discharge_UTP : 1; // utp
            uint8_t ntc_reserve : 4;
        };
        uint8_t ntc_project_software_flags;
    };
};
extern struct sys_ctrt_info sys_ctrt;

typedef struct
{
    uint16_t *actual_voltage_mv; // 端口实际电压
    uint16_t *actual_current_ma; // 端口实际电流

    union
    {
        struct
        {
            uint16_t port_mos_en : 1;
            uint16_t light_load_flag : 1;
            uint16_t power_sel : 2;
            uint16_t last_power_sel : 2;
            uint16_t eoc : 1;
            uint16_t cut_off : 1;
            uint16_t charge_trickle : 1;
            uint16_t dead_bat_set : 1;
        };
        uint16_t port_clrl;
    };

    uint8_t actual_power_w;
    uint8_t power_budget_state;
    uint8_t power_budget_output;
    uint8_t power_budget_output_last;
    uint8_t power_budget_input;
    uint8_t power_budget_input_last;
    uint16_t chg_timer;
} PortData;

extern PortData user_ports[PORT_NUM];

void init_1817A_check(void);
void print_sys_data(void);
void fast_charge_management(void);
void Port_light_load_detection(void); // 1S
void init_8815A_check(void);
void get_value_by_pid(uint16_t pid, uint16_t sink_battery_cap, uint16_t sink_battery_status);
void update_system_port_role(void);
void battery_system_init(void);
void dead_batter_fun(void);
#endif
