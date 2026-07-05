#ifndef __USER_INIT_H_
#define __USER_INIT_H_

#if ENABLE_2016_INIT            
#define TYPEC_NUM             2


#define CELL_MAH_PIN (1 << 11)//PA3
#define DISPLAY_PIN  (1 << 7)//PD7


typedef struct {
    uint8_t cell_num;//电池个数
    uint8_t cell_mah;//电池容量
    uint8_t cell_max_volt;//电池最大电压
    uint8_t cell_max_watt;//电池最大功率
    uint8_t display_mode;//1-LED,2-数码管
    uint32_t full_capacity;//1-LED,2-数码管
}User_init_t;


/*
    2s  4.2V   27000Ω     45w
        4.3V   24000Ω     45w
        4.35V  22000Ω     45w
        4.4V   20000Ω     45w


    3s  4.2V   13000Ω     65w
        4.3V   12000Ω     65w
        4.35V  11000Ω     65w
        4.4V   10000Ω     65w


    4s  4.2V   3900Ω    100w
        4.3V   3000Ω    100w
        4.35V  2000Ω    100w
        4.4V   1000Ω    100w

*/
extern User_init_t User_init;
void User_init_config(void);

#endif 
#endif 

