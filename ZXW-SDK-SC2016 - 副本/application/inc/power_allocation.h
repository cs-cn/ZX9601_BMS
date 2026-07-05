#ifndef __POWER_ALLOCATION_H
#define __POWER_ALLOCATION_H

#include "public.h"


enum {
    OUTPUT_DEFAULT = 0,
    OUTPUT_10W,
    OUTPUT_15W,
    OUTPUT_20W,
    OUTPUT_30W,
    OUTPUT_45W,
    OUTPUT_60W,
    OUTPUT_65W,
    OUTPUT_100W,
    OUTPUT_140W,
};

void power_allocation_ctrl_for_port0(void);
void power_allocation_ctrl_for_port1(void);
void power_allocation_ctrl_for_port2(void);
void power_allocation_ctrl_for_port3(void);
void power_allocation_ctrl_for_all_port(void);
void power_allocation_table_num_para(uint8_t id, uint8_t table_num);

#endif
