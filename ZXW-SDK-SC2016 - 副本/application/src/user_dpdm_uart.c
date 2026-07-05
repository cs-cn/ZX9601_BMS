/* include ------------------------------------------------------------------*/
#include "all.h"
#if ENABLE_DPDM_UART

#include "public.h"
#include "sc2016_isr.h"
#include "sc2016_uart.h"
#include "sc2016_dpdm.h"

#include "types_dpdm.h"

/* private define -----------------------------------------------------------*/



/* private variables --------------------------------------------------------*/
struct serial_port serial_port = {0x00};
struct user_dpdm_uart user_dpdm_uart = {DPDM1,DPDM_UART1,0};


/* public function prototype ------------------------------------------------*/
void serial_tx_msg_fileds_isr(uint8_t id,enum serial_tx_isr_type type);
void serial_rx_msg_fileds_isr(uint8_t id,uint8_t recv_char);


/* private function prototype -----------------------------------------------*/



// void serial_msg_send(uint8_t uart_id, uint8_t *buf, uint16_t len)
// {
//     if(buf == NULL || len == 0)
//         return;

//     memcpy(serial_port.send_msg.stream, buf, len);

//     serial_port.tx_length = len;

//     serial_tx_msg_fileds_isr(uart_id, SERIAL_TX_STATE_INIT);

//     hal_uart_send_byte_asyn(uart_id, serial_port.send_msg.stream[0]);
// }

// //用户串口loop，仅用于演示
// void serial_protocol(uint8_t uart_id) {
//     //检测是否收到数据，收到数据后再原封不动发出去
//     if(serial_msg_recv(uart_id)) {
//         //把收到的数据搬运到发送数据的缓存中
//         memcpy(serial_port.send_msg.stream,serial_port.recv_msg.stream,serial_port.rx_length);
//         // 设置发送数据的长度
//         serial_port.tx_length = serial_port.rx_length;
//         //复位接受数据的状态机
//         serial_state_reset(uart_id);
//         //发送数据
//         serial_msg_send(uart_id,serial_port.send_msg.stream,serial_port.tx_length);
//     }
// }

const uint8_t test_data[] = {1,2,3,4,5,6,7,8,9,10};
//用户发送数据
void serial_msg_send(uint8_t uart_id) 
{
    memcpy(serial_port.send_msg.stream,test_data,sizeof(test_data));
    serial_port.tx_length = sizeof(test_data);
    serial_tx_msg_fileds_isr(uart_id,SERIAL_TX_STATE_INIT);
    hal_uart_send_byte_asyn(uart_id, serial_port.send_msg.stream[0]);
}

//复位接收状态机
void serial_state_reset(uint8_t uart_id) {
    serial_port.rx_length = 0;
    serial_port.rx_state = SERIAL_RX_STATE_SOF;
    serial_port.rx_busy = SERIAL_TX_RX_PACKET_IDLE;
}

//检测接收数据是否完成，最后1byte超时1ms后作为接收完成的逻辑
bool serial_msg_recv(uint8_t uart_id) {
    if (serial_port.rx_length != 0 && 
        SYSTICK16_INTERVAL(serial_port.rx_isr_tick) > 1 &&
        serial_port.rx_busy == SERIAL_TX_RX_PACKET_BUSY &&
        serial_port.tx_busy == SERIAL_TX_RX_PACKET_IDLE) {
        return true;
    }
    return false;
}

//发送数据接口，不要修改
void serial_tx_msg_fileds_isr(uint8_t id,enum serial_tx_isr_type type) {
    switch (type) {
    case SERIAL_TX_STATE_INIT:
        hal_uart_rx_data_en(id,false);
        serial_port.tx_busy = SERIAL_TX_RX_PACKET_BUSY;
        serial_port.tx_fifo_pos = UART_UART_TX_FIFO_INIT_CNT;
        break;
    case SERIAL_TX_STATE_ING:
        if(serial_port.tx_fifo_pos < serial_port.tx_length) {
            hal_uart_send_byte_asyn(id, serial_port.send_msg.stream[serial_port.tx_fifo_pos++]);
        } else {
            serial_tx_msg_fileds_isr(id,SERIAL_TX_STATE_EXIT);
        }
        SYSTICK16_SYNC(serial_port.tx_msg_tick);
        break;
    case SERIAL_TX_STATE_EXIT:
        if(serial_port.tx_busy == SERIAL_TX_RX_PACKET_BUSY) {
            hal_uart_rx_data_en(id, true);
            serial_port.tx_busy = SERIAL_TX_RX_PACKET_IDLE;
        }
        break;
    default:
        break;
    }
}

//接收接口数据，不要修改
void serial_rx_msg_fileds_isr(uint8_t id,uint8_t recv_char) {
    SYSTICK16_SYNC(serial_port.rx_isr_tick);
    switch (serial_port.rx_state) {
    case SERIAL_RX_STATE_SOF:
        serial_port.rx_length = 0;
        serial_port.rx_busy = SERIAL_TX_RX_PACKET_BUSY;
        // start uart frame interval(710us) detect
        serial_port.recv_msg.stream[serial_port.rx_length++] = recv_char;
        serial_port.rx_state = SERIAL_RX_STATE_DATA;
        break;
    case SERIAL_RX_STATE_DATA:
        if (serial_port.rx_length < SERIAL_MAX_MESSAGE_SIZE) {
            serial_port.recv_msg.stream[serial_port.rx_length++] = recv_char;
        }
        break;
    default:
        serial_port.rx_state = SERIAL_RX_STATE_SOF;
        break;
    }
}

//串口中断服务函数
void serial_irq_server(uint8_t id) {
    while (!__hal_uart_is_rx_fifo_empty(id)) {
        serial_rx_msg_fileds_isr(id,__hal_uart_get_rx_data(id));//rx
    }
    if(__hal_uart_get_tx_byte_done_flag(id)) {
        serial_tx_msg_fileds_isr(id,SERIAL_TX_STATE_ING);
    }
    __hal_uart_clear_intr_flag(id, __hal_uart_get_intr_flag(id));
}

/*
串口初始化
*/ 
void serail_port_init(uint8_t dpdm_id,uint8_t uart_id) 
{
    memset(&serial_port,0x00,sizeof(serial_port));

    hal_uart_open(uart_id, UART_2M);
    hal_uart_config_frame_gap(uart_id, true);
    __hal_uart_set_rx_timeout(uart_id, UART_TO_RX_TIMEOUT_1ms);

    hal_uart_config_dpdm(uart_id, true, true);
    hal_dpdm_out_register_config(dpdm_id, OUT_UFCS);
    __hal_dpdm_claim_oth_sel_only(dpdm_id, DPDM_SEL_UART);
    
    hal_uart_register_callback(uart_id, serial_irq_server);
    hal_uart_enable_intr(uart_id, UART_IE_RX_BYTE_DONE | UART_IE_TX_BYTE_DONE);

    if (dpdm_id == 0 || dpdm_id == 3)
    {
        hal_dpdm_sel_path(dpdm_id, settings_in_ram.dpdm.comm.phy_path1);
    }else{
        hal_dpdm_sel_path(dpdm_id, settings_in_ram.dpdm.comm.phy_path2);
    }
}


void user_dpdm_uart_send_cut(void)
{
    if (key[0].flag != KEY_4P)
    {
        return;
    }

    serail_port_init(user_dpdm_uart.dpdm_id, user_dpdm_uart.uart_id);
    serial_msg_send(user_dpdm_uart.uart_id);
    user_dpdm_uart.protocol_dpdm_reset = 1;
    // serial_protocol(user_dpdm_uart.uart_id);
}


#endif

