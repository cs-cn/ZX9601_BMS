#include "all.h"

#if ENABLE_PORT_SELF_INSERTION

struct Port_self_insertion_info Port_self_insertion;

void check_port_connections(void)
{
    static uint32_t port_disconnect_timestamp[PORT_NUM] = {0};
    static uint16_t check_time = 0;
    static uint16_t time[PORT_NUM] = {0};
    static uint8_t Cnt_time_port01 = 0;
    static uint8_t Cnt_time_port2 = 0;

    for (int id = 0; id < PORT_NUM; id++)
    {
        if (Port_self_insertion.port_plug_timestamp[id] == 0)
        {
            if ((get_port_role(id) == PORT_SOURCE) || (get_port_role(id) == PORT_SINK))
            {
                Port_self_insertion.port_plug_timestamp[id] = sys_ctrt.timestamp;
            }
        }

        if (systick_state_keep((get_port_role(id) == PORT_NONE), &time[id], 2000))
        {
            Port_self_insertion.port_plug_timestamp[id] = 0;
        }
    }

    // 检查端口对之间的自插拔情况
    for (int i = 0; i < PORT_NUM - 1; i++)
    {
        for (int j = i + 1; j < PORT_NUM; j++)
        {
            if ((Port_self_insertion.port_plug_timestamp[i] > 0) && (Port_self_insertion.port_plug_timestamp[j] > 0))
            {
                uint32_t time_diff;
                if (Port_self_insertion.port_plug_timestamp[i] > Port_self_insertion.port_plug_timestamp[j])
                {
                    time_diff = Port_self_insertion.port_plug_timestamp[i] - Port_self_insertion.port_plug_timestamp[j];
                }
                else
                {
                    time_diff = Port_self_insertion.port_plug_timestamp[j] - Port_self_insertion.port_plug_timestamp[i];
                }

                if (time_diff < 300)
                {
                    Port_self_insertion.flag = 1;
                    PRINT((LOG_APP | INFO), "Port %d and %d self-insertion detected" NEWLINE, i, j);
                }
            }
        }
    }

    
    if (Port_self_insertion.flag)
    {
        uint8_t connected_ports = 0;

        for (int id = 0; id < PORT_NUM; id++)
        {
            if (get_port_role(id) != PORT_NONE)
            {
                connected_ports++;
            }
        }
        
        if (systick_state_keep(((connected_ports < 2)), &check_time, 3000))
        {
             Port_self_insertion.flag = 0;
        }
    }
}






#endif
