#ifndef __PROTECT_H__
#define __PROTECT_H__

#include "public.h"

typedef enum
{
    PROTECT_INPUT_UVP1 = 0, // 输入欠压保护1
    PROTECT_INPUT_UVP2,     // 输入欠压保护2
    PROTECT_INPUT_OVP1,     // 输入过压保护1
    PROTECT_INPUT_OVP2,     // 输入过压保护2
    PROTECT_INPUT_OCP1,     // 输入过流保护1
    PROTECT_INPUT_OCP2,     // 输入过流保护2
    PROTECT_OUTPUT_UVP1,    // 输出欠压保护1
    PROTECT_OUTPUT_UVP2,    // 输出欠压保护2
    PROTECT_OUTPUT_OVP1,    // 输出过压保护1
    PROTECT_OUTPUT_OVP2,    // 输出过压保护2
    PROTECT_OUTPUT_OCP1,    // 输出过流保护1
    PROTECT_OUTPUT_OCP2,    // 输出过流保护2
} PROTECT_TYPE;

typedef enum
{
    PROTECT_CHECK_TRIG = 0, // 检查保护触发
    PROTECT_CHECK_RE        // 检查保护恢复
} PROTECT_CHECK_MODE;


typedef struct
{
    uint8_t state;
    uint8_t trig;
    uint8_t flag;
	
    union
    {
        struct
        {
            uint8_t temp_software_ovp1 : 1;
            uint8_t temp_software_ovp2 : 1;
            uint8_t temp_software_uvp1 : 1;
            uint8_t temp_software_uvp2 : 1;
            uint8_t temp_software_ocp1 : 1;
            uint8_t temp_software_ocp2 : 1;
            uint8_t temp_software_dp   : 1;
            uint8_t temp_software_dm   : 1;
        };
        uint8_t temp_software_flags;
    };
    union
    {
        struct
        {
            uint8_t software_ovp1 : 1;
            uint8_t software_ovp2 : 1;
            uint8_t software_uvp1 : 1;
            uint8_t software_uvp2 : 1;
            uint8_t software_ocp1 : 1;
            uint8_t software_ocp2 : 1;
            uint8_t software_dp   : 1;
            uint8_t software_dm   : 1;
        };
        uint8_t software_flags;
    };
    union
    {
        struct
        {
            uint8_t hardware_ocp      : 1;
            uint8_t hardware_uvp      : 1;
            uint8_t hardware_ovp      : 1;
            uint8_t hardware_scp      : 1;
            uint8_t hardware_dpdmovp  : 1;
            uint8_t hardware_ccovp    : 1;
            uint8_t hardware_soft     : 1;
            uint8_t hardware_reserved : 1;
        };
        uint8_t hardware_flags;
    };
    
    union
    {
        struct
        {
            uint8_t cc_connect_frist_step : 1; //CC连接标志第一步判断->时间判断->短关mos
            uint8_t cc_connect_error_step : 1; //CC连接标志错误判断->长关mos
            uint8_t reserve_software_3 : 1;
            uint8_t reserve_software_4 : 1;
            uint8_t reserve_software_5 : 1;
            uint8_t reserve_software_6 : 1;
            uint8_t reserve_software_7 : 1;
        };
        uint8_t cc_connect_flags;
    };
    
    uint8_t power_flow_backward_flag;
    uint8_t error_lock;
    uint16_t power_flow_backward_timer;
    uint16_t timer;
    uint16_t time;
    uint16_t timer_tick;

} STRUCT_PROTECT;


// 电压阈值配置结构体
typedef struct {
    uint32_t protocol_voltage;     // 协议电压 (mV)
    uint32_t over_voltage_th;      // 固定过压保护阈值 (mV)
    uint32_t over_voltage_rec;     // 固定过压恢复阈值 (mV)
    uint32_t under_voltage_th;     // 固定欠压保护阈值 (mV)
    uint32_t under_voltage_rec;    // 固定欠压恢复阈值 (mV)
} VoltageThreshold;

// 电压状态标志
typedef struct {
    bool over_voltage;              // 过压标志
    bool under_voltage;             // 欠压标志
    bool over_voltage_recovery;     // 过压恢复标志
    bool under_voltage_recovery;    // 欠压恢复标志
} VoltageStatus;

typedef struct {
    VoltageStatus status;
    uint8_t port_id;
} PortStatus;



extern STRUCT_PROTECT protect[PORT_NUM];

void protect_module(void);
void protect_hardware_init(void);

void port_protect(void);
void print_projcet(void);

void user_protect_ignore_fun(void);

// 统一的输入保护检查函数 - 支持保护触发和恢复检查
bool check_input_protection_ex(uint8_t port_id, PROTECT_TYPE protect_type, uint32_t input_voltage, uint32_t protocol_voltage, uint32_t input_current, uint32_t protocol_current, PROTECT_CHECK_MODE mode);

// 统一的输出保护检查函数 - 只支持保护触发模式（适用于放电保护）
bool check_output_protection_ex(uint8_t port_id, PROTECT_TYPE protect_type, uint32_t output_voltage, uint32_t protocol_voltage, uint32_t output_current, uint32_t protocol_current);

#endif
