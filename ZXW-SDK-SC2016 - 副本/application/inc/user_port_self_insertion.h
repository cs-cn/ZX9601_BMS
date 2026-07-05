#ifndef __USER_PORT_SELF_INSERTION_H
#define __USER_PORT_SELF_INSERTION_H

#include "public.h"
#include "ports.h"

struct Port_self_insertion_info {
    uint32_t port_plug_timestamp[PORT_NUM];
    uint8_t flag;
};


extern struct Port_self_insertion_info Port_self_insertion;

void check_port_connections(void);

#endif
