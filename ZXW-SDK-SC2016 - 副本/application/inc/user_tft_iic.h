#ifndef __USER_TFT_IIC_H__
#define __USER_TFT_IIC_H__

#include "public.h"

typedef struct
{
    union
    {
        struct
        {
            uint8_t num : 4;
            uint8_t trig : 1;
            uint8_t crc_dis : 1;
            // uint8_t cmd :1;
            uint8_t : 0;
        };
        uint8_t bytes[1];
    };
} STRUCT_TFT_IICS_REG_DATA;

typedef struct
{
    union
    {
        struct
        {
            //    bit6 bit5 bit4    bit3  bit2  bit1  bit0
            //----    -C2in-C1in----     -Aout--C2out-C1out
            uint8_t port_status;
            uint8_t power_C1;
            uint8_t power_C2;
            uint8_t power_A;
            uint8_t mcu_percent; // 主控电量计百分比
            //      bit5    bit4   bit3  bit2  bit1   bit0
            //      低电    满电    低温  高温  过流
            uint8_t protect_status;
            uint8_t pcb_temp;
            uint8_t CV_current;
            uint8_t bat_temp;
            // bit0
            //	单击
            uint8_t event;

            uint8_t r_crc;
            // 0x0b
            STRUCT_TFT_IICS_REG_DATA data; // bit4:    1:写
            uint8_t tft_percent;
            //
            // 单击事件响应
            uint8_t result;
            uint8_t w_crc;
        };
        uint8_t bytes[15];
    };
} STRUCT_TFT_IICS_REG;

typedef struct
{
    uint8_t port_status;
    uint8_t power_C1;
    uint8_t power_C2;
    uint8_t power_A;
    uint8_t mcu_percent; // 主控电量计百分比
    //      bit5    bit4   bit3  bit2  bit1   bit0
    //      低电    满电    低温  高温  过流
    uint8_t protect_status;
    uint8_t pcb_temp;
    uint8_t CV_current;
    uint8_t bat_temp;

    uint8_t r_crc;
    uint16_t read_update_tiemr;
} STRUCT_TFT_DATA;

typedef struct
{
    STRUCT_TFT_IICS_REG reg_temp;
    STRUCT_TFT_DATA tft_data;
} STRUCT_TFT_IICS;

extern STRUCT_TFT_IICS tft_iic_temp;

void tft_iics_init(void);
void tft_iics_module(void);

#endif
