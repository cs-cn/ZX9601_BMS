#ifndef __USER_DPDM_UART_H_
#define __USER_DPDM_UART_H_

#include "types.h"


/* dpdm0和dpdm3共用uart0，dpdm1和dpdm2共用uart1 */
#define DPDM0    0
#define DPDM1    1
#define DPDM2    2
#define DPDM3    3
#define DPDM_UART0    0
#define DPDM_UART1    1


#define SERIAL_MAX_COMM_BUFFER_SIZE   (64)
#define SERIAL_MAX_MESSAGE_SIZE       (SERIAL_MAX_COMM_BUFFER_SIZE)
#define UART_UART_TX_FIFO_INIT_CNT    1

enum serial_rx_state {
    SERIAL_RX_STATE_SOF = 0,
    SERIAL_RX_STATE_DATA,
};

enum serial_tx_rx_packet_state {
    SERIAL_TX_RX_PACKET_IDLE,
    SERIAL_TX_RX_PACKET_BUSY,
};

enum serial_tx_isr_type {
    SERIAL_TX_STATE_NULL,
    SERIAL_TX_STATE_INIT,
    SERIAL_TX_STATE_ING,
    SERIAL_TX_STATE_EXIT,
};

typedef struct {
    uint8_t buf[SERIAL_MAX_COMM_BUFFER_SIZE]; /* data buffer     */
} __attribute__((packed)) uart_data_msg_s;

union serial_comm_msg {
    uart_data_msg_s data;
    uint8_t stream[SERIAL_MAX_MESSAGE_SIZE];
};

struct serial_port {
    //rx msg
    volatile enum serial_rx_state rx_state;
    volatile bool rx_busy;
    volatile uint16_t rx_length;
    volatile uint16_t rx_isr_tick;
    union serial_comm_msg recv_msg;

    //tx msg
    volatile uint8_t tx_fifo_pos;
    volatile uint8_t tx_busy;
    volatile uint16_t tx_length;
    volatile uint16_t tx_msg_tick;
    union serial_comm_msg send_msg;
};

struct user_dpdm_uart
{
    uint8_t dpdm_id;
    uint8_t uart_id;
    uint8_t protocol_dpdm_reset;
};

extern struct user_dpdm_uart user_dpdm_uart;
extern struct serial_port serial_port;

// void serial_msg_send(uint8_t uart_id,uint8_t *data,uint16_t data_len);
bool serial_msg_recv(uint8_t uart_id);
void serial_protocol(uint8_t uart_id);
void serial_state_reset(uint8_t uart_id);
void serail_port_init(uint8_t dpdm_id,uint8_t uart_id);

void serial_msg_send(uint8_t uart_id);
void user_dpdm_uart_send_cut(void);

#endif 
