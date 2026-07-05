#ifndef __USER_WIRELESS_H_
#define __USER_WIRELESS_H_

#include "public.h"

#define Wireless_Port_ID 2 // 端口编号

#define LED_CHG 1     // 充电灯模式
#define LED_DIS_CHG 2 // 放电灯模式

#define WIRELESS_BASE_VOLTAGE_MV 5000
#define WIRELESS_HIGH_CURRENT_MA 3000

/*无线充调压状态*/
#define WIRELESS_POWER_NORMAL 0        // 关闭放电
#define WIRELESS_POWER_CHG_FOLLOW 1    // 充电随充电口电压
#define WIRELESS_POWER_DISCHG_FOLLOW 2 // 放电随放电口电压
#define WIRELESS_POWER_IIC 3           // IIC读取

/*无线充端口状态*/
typedef enum
{
    PORT_WIRELESS_INIT = 0,
    PORT_WIRELESS_CHECK_OUTPUT,
    PORT_WIRELESS_SOURCE_WORKING,
    PORT_WIRELESS_HICCUP,
} PORT_WIRELESS_T;

/*无线充调压状态*/
typedef enum
{
    WIRELESS_STATE_IDLE,      // 空闲状态，无线模块未工作
    WIRELESS_STATE_BUSY,      // 忙碌状态，
    WIRELESS_STATE_FOD,       // 异物检测状态
    WIRELESS_STATE_UPDATA,    // 升级/更新状态
    WIRELESS_STATE_RECONNECT, // 重连状态
} WIRELESS_STATE_T;

typedef enum
{
    WATT_5W = 5,   // 5W 功率
    WATT_10W = 10, // 10W 功率
    WATT_15W = 15, // 15W 功率
    WATT_25W = 25  // 25W 功率
} ALLOW_WATT_T;

typedef struct
{
    union
    {
        __packed struct
        {
            // Byte0
            uint8_t Write_Enable : 1;   // 写使能
            uint8_t Wireless_state : 3; // 无线充状态
            uint8_t aligning : 4;       // 对齐
            // Byte1
            uint16_t Request_V; // 设置电压 单位20mv
            // Byte3
            uint8_t W_CRC8; // Byte0 - Byte2
            // Byte4
            uint8_t allow_watt : 6;          // 允许功率 单位0.5W
            uint8_t allow_pressure_flag : 1; // 是否允许调压
            uint8_t Write_update : 1;        // 更新使能
            // Byte5
            uint8_t percent : 7;   // 电量百分比 单位1%
            uint8_t reserved1 : 1; // 保留
            // Byte6
            uint8_t voltage; // 电池电压 单位20mv
            // Byte7
            uint8_t R_CRC8; // Byte4 - Byte6
        };
        uint8_t bytes[8];
    };
} WIRELESS_IICS_REG;

typedef struct
{
    uint8_t power_flag;     // 0：限制5V 1：随vbus电压 2：iic读取
    uint8_t real_state;     // 保持状态
    uint8_t iic_r_state;    // 读取iic状态
    uint8_t watt;           // 允许功率
    uint8_t allow_pressure; // 是否允许调压
    uint8_t updata_state;      // 升级状态
    uint16_t updata_timer;       // 升级计时
    uint16_t idle_ts;       // 延时置为空闲，防止IIC波动一直跳变
    uint16_t sleep_ts;      // 进入睡眠时间
    uint16_t iic_w_timer;   // 写入iic状态时间
    uint16_t iic_r_timer;   // 读取iic状态时间
} WIRELESS_WORK_T;          // 无线充工作类

typedef struct
{
    WIRELESS_IICS_REG reg_temp;
    WIRELESS_WORK_T wireless_work;
} WIRELESS_IICS_T;

extern WIRELESS_IICS_T wireless_iics_temp;

void wireless_iics_init(void);
void Wireless_iics_module(void);
void port_set_steady_role_wireless(uint8_t id);
void port_wireless_hiccup(uint8_t id);
void port_wireless_ctrl(uint8_t id);
void wireless_set_drive_state(uint8_t state);
uint8_t get_wireless_drive_state(void);
void user_wireless_led(uint32_t *scan_led, uint8_t state);
uint8_t port_work_one_chg_wireless(void);

#endif
