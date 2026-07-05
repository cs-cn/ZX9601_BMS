#ifndef __USER_DISPLAY_H__
#define __USER_DISPLAY_H__

#include "public.h"

#define UI_MODE UI_LED_L
#define UI_MODE_LED_SINGLE    0 
#define UI_MODE_LED_MULTIPLE  1
#define UI_MODE_LED_188       0
#define DISPLAY_CHECK_TIME	5000
#define FAST_MODE_EN    1
#define HARD_LED_NUM 4

#if(UI_MODE_LED_188)
#define BIT_OFFSET_NONE (20)
#define BIT_OFFSET_B1 (0)
#define BIT_OFFSET_C1 (1)
#define BIT_OFFSET_A2 (2)
#define BIT_OFFSET_B2 (3)
#define BIT_OFFSET_C2 (4)
#define BIT_OFFSET_D2 (5)
#define BIT_OFFSET_E2 (6)
#define BIT_OFFSET_F2 (7)
#define BIT_OFFSET_G2 (8)
#define BIT_OFFSET_A3 (9)
#define BIT_OFFSET_B3 (10)
#define BIT_OFFSET_C3 (11)
#define BIT_OFFSET_D3 (12)
#define BIT_OFFSET_E3 (13)
#define BIT_OFFSET_F3 (14)
#define BIT_OFFSET_G3 (15)
#define BIT_OFFSET_K1 (16)
#define BIT_OFFSET_K2 (17)
#define BIT_OFFSET_PERSENT (17)

////////////////////////////////////////////////////////////////////////
////根据硬件电路和规格书修改
#define IO_LED0_NUM        (GPIO3)
#define IO_LED1_NUM        (GPIO2)
#define IO_LED2_NUM        (GPIO7)
#define IO_LED3_NUM        (GPIO6)
#define IO_LED4_NUM        (GPIO1)
/*       
                 A2         A3
        B1    F2    B2   F3    B3   K1
                 G2         G3
        C1    E2    C2   E3    C3   K2
                 D2         D3

IO_LED0_NUM需要修改

管脚对应关系（查看数码管规格书），数组数据代表两个管脚对应的数码管段(0表示脚1,1脚2)。
如：display_arrange[2][3] = BIT_OFFSET_A3, 表示3低4高，A3亮。BIT_OFFSET_NONE表示未定义。
        \阳极  
      阴极  1   2   3   4   5
        1           B1  C1  A2
        2   B2      C2  D2  E2
        3   F2  G2      A3  B3
        4   C3  D3  E3      F3
        5   G3  K1      K2
*/
static uint8_t display_arrange[5][5] = {
    {BIT_OFFSET_NONE, BIT_OFFSET_NONE, BIT_OFFSET_B1,   BIT_OFFSET_C1,  BIT_OFFSET_A2  },
    {BIT_OFFSET_B2,   BIT_OFFSET_NONE, BIT_OFFSET_C2,   BIT_OFFSET_D2,  BIT_OFFSET_E2  },
    {BIT_OFFSET_F2,   BIT_OFFSET_G2,   BIT_OFFSET_NONE, BIT_OFFSET_A3,  BIT_OFFSET_B3  },
    {BIT_OFFSET_C3,   BIT_OFFSET_D3,   BIT_OFFSET_E3,   BIT_OFFSET_NONE,BIT_OFFSET_F3  },
    {BIT_OFFSET_G3,   BIT_OFFSET_K1,   BIT_OFFSET_NONE, BIT_OFFSET_K2,  BIT_OFFSET_NONE},
};
#elif(UI_MODE_LED_MULTIPLE)
	#if(!UI_MODE_LED_SINGLE)
    #define IO_LED1_NUM        (GPIO2)
    #define IO_LED2_NUM        (GPIO0)
    #define IO_LED3_NUM        (GPIO1)

#define BIT_OFFSET_NONE (10)
#define BIT_OFFSET_LED1 (0)
#define BIT_OFFSET_LED2 (1)
#define BIT_OFFSET_LED3 (2)
#define BIT_OFFSET_LED4 (3)
#define BIT_OFFSET_LED5 (4)
#define BIT_OFFSET_LED6 (5)

/*
         1   2    3
    1        2    4
    2    1        5
    3    3   6
*/
static uint8_t display_arrange[3][3] = {
    {BIT_OFFSET_NONE, BIT_OFFSET_LED3, BIT_OFFSET_NONE},
    {BIT_OFFSET_LED4, BIT_OFFSET_NONE, BIT_OFFSET_LED1},
    {BIT_OFFSET_LED5, BIT_OFFSET_LED2, BIT_OFFSET_NONE},
};
// static uint8_t display_arrange[3][3] = {
//     {BIT_OFFSET_NONE, BIT_OFFSET_LED2, BIT_OFFSET_NONE},
//     {BIT_OFFSET_LED1, BIT_OFFSET_NONE, BIT_OFFSET_LED4},
//     {BIT_OFFSET_NONE, BIT_OFFSET_LED3, BIT_OFFSET_NONE},
// };
    #else
    #define IO_LED1_NUM        (GPIO0)
    #define IO_LED2_NUM        (GPIO1)
    #define IO_LED3_NUM        (GPIO3)	
    #define IO_LED4_NUM        (GPIO4)

		#define BIT_OFFSET_LED1 (0)
		#define BIT_OFFSET_LED2 (1)
		#define BIT_OFFSET_LED3 (2)
		#define BIT_OFFSET_LED4 (3)
	#endif
#endif
////////////////////////////////////////////////////////////////////////////////

typedef enum{
    PERCENT = 0x01,
    ONE = 0x02,
    TEN = 0x04,
    HUNDERD = 0x08,
    ALL = 0x0f,
}Uint_E;

typedef enum{
    UI_188 = 0,
    UI_LED_L = 1,
    UI_LED_X,
}UI_MODE_E;

typedef enum
{
    DISPLAY_NONE = 0,
    DISPLAY_POWERON,
    DISPLAY_POWEROFF,
    DISPLAY_CAPACITY,
    DISPLAY_DISCHARGE,
    DISPLAY_EOC,
    DISPLAY_LOWBAT,
    DISPLAY_CHARGE,
    DISPLAY_CHECK,
    DISPLAY_ALARM,
    DISPLAY_LOW_CURRENT,
    DISPLAY_RESET,
}ENUM_DISPLAY_MODE;

typedef enum
{
    DISPLAY_LED_STYLE_NONE = 0,
    DISPLAY_LED_STYLE_POWERON,
    DISPLAY_LED_STYLE_POWEROFF,
    DISPLAY_LED_STYLE_CHECK_CAPACITY,
    DISPLAY_LED_STYLE_FLICKER_ALL,
    DISPLAY_LED_STYLE_FLICKER_CAPACITY,
    DISPLAY_LED_STYLE_ALL_ON,
    DISPLAY_LED_STYLE_ALL_OFF,
    DISPLAY_LED_STYLE_BITS1,
    DISPLAY_LED_STYLE_BITS2,
    DISPLAY_LED_STYLE_BITS3,
    DISPLAY_LED_STYLE_BITS4,
    DISPLAY_LED_STYLE_BITS5,
    DISPLAY_LED_STYLE_DELAY1,
    DISPLAY_LED_STYLE_DELAY2,
    DISPLAY_LED_STYLE_DELAY3,
    DISPLAY_LED_STYLE_DELAY4,
    DISPLAY_LED_STYLE_DELAY5,
    DISPLAY_LED_STYLE_NEXT,

    DISPLAY_188_STYLE_FLICKER_CAPACITY,
    DISPLAY_188_STYLE_CHECK_CAPACITY,
    DISPLAY_188_STYLE_FLICKER_ALARM,

    DISPLAY_LED_STYLE_FLICKER_LOWBAT,
}ENUM_DISPLAY_STYLE;

typedef struct
{
    uint8_t state;
    uint16_t timer;
    uint8_t flag;
    int8_t count;
    int8_t array_count;
}STRUCT_DISPLAY_STYLE;

typedef struct
{
    uint8_t capacity_bit;
    uint8_t all_bit;
    uint8_t capacity_num;
}STRUCT_DISPLAY_LED;

typedef struct
{
    uint8_t fc_flag;
    uint32_t scan_bit;
    uint32_t scan_bit_drive;
    uint8_t check_capacity_flag;
}STRUCT_DISPLAY_COMMON;


typedef struct
{
    uint16_t timer;
    ENUM_DISPLAY_MODE mode;
    ENUM_DISPLAY_MODE mode_old;
    STRUCT_DISPLAY_STYLE style;
    uint8_t protect_state;
    
    STRUCT_DISPLAY_LED led;
    STRUCT_DISPLAY_COMMON common;  
    
}STRUCT_DISPLAY;

extern STRUCT_DISPLAY display;


void display_scan_timer_init(void);
void display_module(void);

#endif
