#ifndef __USER_UART_H
#define __USER_UART_H

#include "public.h"
// #include "device.h"
// #include "config.h"

#define SC2006_UART_ID 2

#define TX_BUF_LEN 4
#define RX_BUF_LEN 7


#pragma pack(push, 1)
typedef union
{
    uint8_t raw[TX_BUF_LEN];

    struct
    {
        uint8_t header;
        uint8_t device_id;
        
        uint8_t command;
        uint8_t length;
    } fields;

} tx_packet_t;
#pragma pack(pop)



#pragma pack(push, 1) // 开始1字节对齐
typedef struct
{
    uint8_t port_status;         // 端口输入输出状态，高4位输入，低4位输出
    uint8_t port_power[4];       // 各端口功率，单位：W（0~255）
    uint8_t  key_info  ;         //按键信息
    uint32_t mcu_status;         // MCU状态标志位
    uint32_t mcu_error;          // MCU异常报错标志位
    uint8_t pcb_temp;            // PCB温度，单位：℃
} SYS_Struct_t;
#pragma pack(pop) 

#pragma pack(push, 1) 
typedef union {
    uint8_t raw[sizeof(SYS_Struct_t)]; 
    SYS_Struct_t data; 
} SYS_Info_t;
#pragma pack(pop)

extern SYS_Info_t sys_uart;


#pragma pack(push, 1)
typedef struct
{
    uint8_t header;
    uint8_t device_id; 
    uint8_t command;
    uint8_t length;        
    uint8_t port_temp;
    uint8_t shell_temp;
    uint8_t crc_data;
}rx_struct_t;
#pragma pack(pop)


#pragma pack(push, 1) 
typedef union {
    uint8_t raw[sizeof(rx_struct_t)]; 
    rx_struct_t data; 
} rx_packet_t;
#pragma pack(pop)



extern tx_packet_t buffer_tx;
extern rx_packet_t buffer_rx;

void user_uart_init(void);
void user_uart_send(void);
void USER_DEBUG_PRINT(void);
void user_uart_receive(void);
void master_and_slave_share_data(void);
void portio_switch_5ms(void);
void UART2_IRQHandler_callback(uint8_t id);

#endif
