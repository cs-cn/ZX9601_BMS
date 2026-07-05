#ifndef __USER_TFT_UART_H
#define __USER_TFT_UART_H


#include "public.h"

#define SC2006_UART_ID 2

#define TX_BUF_LEN  17
#define RX_BUF_LEN   4

// 添加发送状态机枚举
typedef enum {
    UART_SEND_IDLE,
    UART_SEND_DATA,
    UART_SEND_WAIT
} uart_send_state_t;

// 添加接收状态机枚举
typedef enum {
    UART_RX_IDLE,
    UART_RX_RECEIVING
} uart_rx_state_t;

// 添加UART控制结构体
typedef struct {
    uint8_t rx_buffer[RX_BUF_LEN];
    uint8_t rx_index;
    uint8_t rx_complete_flag;
    uart_rx_state_t rx_state;
    uart_send_state_t tx_state;
    uint8_t tx_index;
    uint16_t tx_timer;
} uart_control_t;


typedef union
{
    uint8_t raw;
    struct
    {
        uint8_t temp_val : 7; // Bit0~6 温度
        uint8_t sign     : 1; // Bit7 1正0负
    } bits;
} NTC_Data_t;

#pragma pack(push, 1)
typedef union
{
    uint8_t raw[TX_BUF_LEN];
    struct
    {
        uint8_t   Data_header;
        uint8_t   Data_length;
        uint8_t   port_role;  
        uint8_t   C1_power;  
        uint8_t   C2_power;  
        uint8_t   A1_power;  
        uint8_t   A2_power;  
        uint8_t   battery_soc;  
        uint16_t   PD0_pid;  
        uint16_t   PD0_vid;  
        uint16_t   PD0_cap;   
        NTC_Data_t NTC1_data;   // NTC1
        NTC_Data_t NTC2_data;   // NTC2
        uint8_t  crc_data;
    } fields;
    
} uart_tx_packet_t;


extern uart_tx_packet_t buffer_tx;

// 声明UART控制结构体实例
extern uart_control_t uart_ctrl;

void user_tft_uart_init(void);
void user_tft_uart_send(void);

#endif
