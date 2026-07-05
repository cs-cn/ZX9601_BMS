#ifndef __USER_NTC_H__
#define __USER_NTC_H__

#include "public.h"

#define NTCB >=
#define NTCS <=
#define NTC_L_NUM    50
#define NTC_H_NUM    90

#define NTC_3380 0
#define NTC_3950 1


typedef struct
{
    uint16_t adc_smooth;
    uint8_t  reading_completed;
    uint8_t  state;
    uint16_t timer;
    int8_t   temperature;
    uint8_t  ntc_cur;
    uint8_t  ntc_current_change;
} STRUCT_NTC;

extern STRUCT_NTC ntc[NTC_NUM];

void ntc_init(void);                 // 添加的初始化函数声明
void ntc_module(void);
void ntc_close_curr_source(void); 



#endif

