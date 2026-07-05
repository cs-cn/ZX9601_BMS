#ifndef __USER_8570_BMS_H_
#define __USER_8570_BMS_H_

#if ENABLE_8570_BMS
#include "public.h"

#define BMS_POLL_STEP 1  // 每次轮询读取的寄存器数量
#define BMS_REG_TOTAL 23 // 总寄存器数量

#define BMS_IIC_ID 1  // IIC编号
#define BMS_ADDR 0x55 // BMS地址

#define BMS_REG_RSOC 0x2C        // 剩余容量百分比 RSOC
#define BMS_REG_VOLTAGE 0x08     // 电池总压 BAT voltage
#define BMS_REG_CURRENT 0x0C     // 电池电流（充电正，放电负）
#define BMS_REG_TEMPERATURE 0x06 // 温度（Kelvin*10，需要/10-273.1）

#define BMS_REG_CELL_VOLTAGE_2 0x36 // 第2节电芯电压
#define BMS_REG_CELL_VOLTAGE_1 0x34 // 第1节电芯电压

#define BMS_REG_CYCLE_COUNT 0x2A     // 循环次数 Cycle count
#define BMS_REG_FULL_CHARGE_CAP 0x12 // 满充容量 Full charge capacity
#define BMS_REG_REMAINING_CAP 0x10   // 剩余容量 Remaining capacity

#define BMS_REG_RSOH  0x2E              // 电池健康度百分比 RSOH
#define BMS_REG_DESIGN_CAP 0x3C       // 设计容量
#define BMS_REG_FULL_CHARGE_VOLTAGE 0x30       // 满充电压

#define BMS_REG_VOLT_ERR_COUNT     0xDA   // 电压异常数量
#define BMS_REG_VOLT_ERR_DATA      0xD6   // 电压异常数据
#define BMS_REG_TEMP_ERR_COUNT     0xD9   // 温度异常数量
#define BMS_REG_TEMP_ERR_DATA      0xD5   // 温度异常数据
#define BMS_REG_NEW_NATION  0x44              // 新国标寄存器


typedef struct
{
    uint32_t timestamp;       // 时间戳
    uint16_t  num;          // 异常数量
    uint8_t  index;          // 异常索引
    union
    {
        struct
        {
            uint16_t cell1_mv;
            uint16_t cell2_mv;
        } voltage;
        struct
        {
            uint16_t type;  // 0x0000 静置过温，0x0001 为充电过温，0x0002 为放电过温
            uint16_t value; // 温度值 需要/10
        } temperature;
    } info;
} BMS_Error_type;
typedef struct
{
    /* 异常记录  */
    BMS_Error_type error_v;      // 电压异常
    BMS_Error_type error_t;      // 温度异常

    /* RTC 时间 */
    uint32_t rtc_datetime;

    /* 16bit 数据 */
    uint16_t voltage;              
    int16_t  current;              
    int16_t  Temperature;          

    uint16_t cell_voltage1;        
    uint16_t cell_voltage2;        

    uint16_t cycle_count;          
    uint16_t full_charge_capacity; 
    uint16_t remaining_capacity;   

    uint16_t design_capacity;      
    uint16_t full_charge_voltage;  

    /* 8bit 数据 */
    uint8_t rsoc;                  
    uint8_t rsoh;                  
    uint8_t set_rtc_flag;          

} BMS_Data_t;



extern BMS_Data_t bms;

void BMS_8570_TASK(void);


#endif
#endif
