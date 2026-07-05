#ifndef __USER_PORT_BYPASS_H
#define __USER_PORT_BYPASS_H


#include "public.h"

struct bypass_ctrt_info
{
	uint8_t  state;
	uint8_t  flag;
	uint8_t  port_mos_flag[PORT_NUM];
    uint8_t  last_port_role[PORT_NUM];
    uint8_t  port_uabA_IN;
    uint8_t  port_uabA_IN_load;

};
extern struct bypass_ctrt_info  bypass_ctrt;


// 旁路管理函数
void bypass_manage(void);

#endif
