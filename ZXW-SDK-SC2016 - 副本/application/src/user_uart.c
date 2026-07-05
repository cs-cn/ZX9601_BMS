#include "all.h"

#if ENABLE_USER_UART

SYS_Info_t sys_uart;

#if LOG_EN
#define UART_SOFT_COM 0
#endif

// 定义UART状态管理结构体
typedef struct
{
    uint8_t i;
    uint8_t state;
    uint16_t timer;
} uart_tx_state_t;

// 定义接收状态枚举
typedef enum
{
    RX_IDLE,
    RX_RECV_DATA
} rx_state_t;

typedef struct
{
    rx_state_t state;
    uint8_t index;
    uint8_t read_ok_flag;
    uint8_t uart_rx_Cnt;
} uart_rx_state_t;

// UART发送状态结构体实例
static uart_tx_state_t uart_tx_state = {0, 0, 0};

// UART接收状态结构体实例
static uart_rx_state_t uart_rx_state = {RX_IDLE, 0, 0, 0};

tx_packet_t buffer_tx = {
    .raw = {0}};

rx_packet_t buffer_rx = {
    .raw = {0}};

uint8_t uart_rec_buf[RX_BUF_LEN] = {0};



uint8_t data_temp = 0;

void slave_receive_data(void)
{
    // 从机AB端口
    //buffer_rx.fields.header    = 0xAA;
    //buffer_rx.fields.device_id = 0xAA;
    //buffer_rx.fields.command   = 0xAA;
    //buffer_rx.fields.length    = 0x001;
    //buffer_rx.fields.bat_level = 0x99;
    //data_temp = buffer_rx.fields.bat_level;
    //buffer_rx.fields.crc_data  = crc8_calculate(buffer_rx.raw,TX_BUF_LEN-1);
    buffer_rx.data.port_temp  = 0x01;
    buffer_rx.data.shell_temp = 0x01;
}



void user_sys_data(void)
{
    sys_uart.data.port_status = sys_ctrt.port_role;
    sys_uart.data.port_power[0] = user_ports[0].actual_power_w;
    sys_uart.data.port_power[1] = user_ports[1].actual_power_w;
    sys_uart.data.port_power[2] = user_ports[2].actual_power_w; 
    sys_uart.data.port_power[3] = user_ports[3].actual_power_w;
    
    sys_uart.data.key_info = key[0].send_flag;
    key[0].send_flag = 0; 
    
    sys_uart.data.mcu_status  = 0x00;
    
    if(sys_ctrt.low_current_mode)
    {
       sys_uart.data.mcu_status |=0x01;
    }
    
    sys_uart.data.mcu_error   = 0x00;
    if((protect[0].software_uvp1)||(protect[1].software_uvp1)||(protect[2].software_uvp1)||(protect[3].software_uvp1))
    {
       sys_uart.data.mcu_error |= 0x01;
    }
    
    if((protect[0].software_uvp2)||(protect[1].software_uvp2)||(protect[2].software_uvp2)||(protect[3].software_uvp2))
    {
       sys_uart.data.mcu_error |= 0x02;
    }
    
    if((protect[0].software_ovp1)||(protect[1].software_ovp1)||(protect[2].software_ovp1)||(protect[3].software_ovp1))
    {
       sys_uart.data.mcu_error |= 0x04;
    }
    
    if((protect[0].software_ovp2)||(protect[1].software_ovp2)||(protect[2].software_ovp2)||(protect[3].software_ovp2))
    {
       sys_uart.data.mcu_error|= 0x08;
    }
    
    if((protect[0].software_ocp1)||(protect[1].software_ocp1)||(protect[2].software_ocp1)||(protect[3].software_ocp1))
    {
       sys_uart.data.mcu_error |= 0x10;
    }
    
    if((protect[0].software_ocp2)||(protect[1].software_ocp2)||(protect[2].software_ocp2)||(protect[3].software_ocp2))
    {
       sys_uart.data.mcu_error|= 0x20;
    }
    
    sys_uart.data.pcb_temp     = 0x01;
}




void user_uart_send(void)
{
    uint8_t crc_data = 0;
    
    switch (uart_tx_state.state)
    {
    case 0:
        uart_tx_state.i = 0;
       
        buffer_tx.fields.header    = 0xAA;
        buffer_tx.fields.device_id = 0x01;
        buffer_tx.fields.command   = 0x01;   
        buffer_tx.fields.length    = sizeof(bms);
        bms_send_data();
        uart_tx_state.timer = 0; 
        uart_tx_state.state = 1;
       
        sys_ctrt.locked_bms_read = 1;
        break;
    case 1:
        if(uart_tx_state.i < TX_BUF_LEN)
        {
            hal_uart_put_char(SC2006_UART_ID, buffer_tx.raw[uart_tx_state.i]);
            uart_tx_state.i++;
        }
        else
        {
           uart_tx_state.i = 0;
           uart_tx_state.state = 2;
        }
        break;
        
   case 2:
        if(uart_tx_state.i <sizeof(bms))
        {
            hal_uart_put_char(SC2006_UART_ID, bms.raw[uart_tx_state.i]);
            uart_tx_state.i++;
        }
        else
        {
           crc_data = crc8_calculate(bms.raw,sizeof(bms)); 
           hal_uart_put_char(SC2006_UART_ID,crc_data);
           uart_tx_state.timer = 0;
           sys_ctrt.locked_bms_read = 0; 
           uart_tx_state.state = 3;
        }
        break;
    case 3:
        if (systick_timeout(&uart_tx_state.timer, 500))
        {
            uart_tx_state.state = 4;
        }
        break; 
    case 4:
        uart_tx_state.i = 0;
        buffer_tx.fields.header    = 0xAA;
        buffer_tx.fields.device_id = 0x01;
        buffer_tx.fields.command   = 0x02;
        buffer_tx.fields.length    = sizeof(sys_uart);
        user_sys_data();
        uart_tx_state.state = 5;
    case 5:
        if(uart_tx_state.i < TX_BUF_LEN)
        {
            hal_uart_put_char(SC2006_UART_ID, buffer_tx.raw[uart_tx_state.i]);
            uart_tx_state.i++;
        }
        else
        {
           uart_tx_state.i = 0;
           uart_tx_state.state = 6;
        }
        break;
   case 6:
        if(uart_tx_state.i <sizeof(sys_uart))
        {
            hal_uart_put_char(SC2006_UART_ID, sys_uart.raw[uart_tx_state.i]);
            uart_tx_state.i++;
        }
        else
        {
           crc_data = crc8_calculate(sys_uart.raw,sizeof(sys_uart)); 
           hal_uart_put_char(SC2006_UART_ID,crc_data);
           uart_tx_state.state = 7;
           uart_tx_state.timer = 0;
        }
        break;
    case 7:
        if (systick_timeout(&uart_tx_state.timer, 500))
        {
            uart_tx_state.state = 0;
        }
        break; 
    default:
        break;
    }
}




void user_uart_config_rx_pin(uint8_t id, UART_RX_PIN pin)
{
    UART_TypeDef *uart = UART(id);
    uart->CTRL |= UART_CTRL_TX_IO_EN;
    (UART_RX_GPIO3 == pin) ? (uart->CTRL |= UART_CTRL_RX_IO_SEL) : (uart->CTRL &= ~UART_CTRL_RX_IO_SEL);
}

void user_uart_init(void)
{
     
#if UART_SOFT_COM
    hal_gpio_mode(0, GPIO_MODE_OUTPUT);
#else
    hal_uart_open(SC2006_UART_ID, UART_115200);
    hal_uart_config_tx(SC2006_UART_ID, UART_TX_GPIO2);
#endif
    user_uart_config_rx_pin(SC2006_UART_ID, UART_RX_GPIO3);
    hal_uart_config_rx(SC2006_UART_ID, ENABLE);
    hal_uart_enable_intr(SC2006_UART_ID, UART_IE_RX_BYTE_DONE);
    hal_uart_register_callback(SC2006_UART_ID,UART2_IRQHandler_callback);
}

static inline void uart_delay(uint32_t usec)
{
    volatile uint32_t t = usec;
    while (t--)
    {
        __NOP();
    }
}

#if UART_SOFT_COM
void Master_gpio_put_char(GPIO_PIN pin, char ch)
{
    uint16_t chr = ((uint16_t)ch << 1) | 0x200; // add 1bit start and 1bit stop
    hal_gpio_mode(pin, GPIO_MODE_OUTPUT);
    __disable_irq();
    for (uint8_t i = 0; i < 10; i++)
    {
        uart_delay(5); // 115200
        if (chr & 0x01)
        {
            hal_gpio_output(pin, ENABLE);
        }
        else
        {
            hal_gpio_output(pin, DISABLE);
        }
        chr >>= 1;
    }
    __enable_irq();
}
#endif

#if 0
void user_uart_send(void)
{
    switch (uart_tx_state.state)
    {
    case 0:
        uart_tx_state.i = 0;
        uart_tx_state.state = 1;
        master_send_data();
        break;
    case 1:
        if (uart_tx_state.i < TX_BUF_LEN)
        {
#if UART_SOFT_COM
            Master_gpio_put_char(GPIO0, buffer_tx.raw[uart_tx_state.i]);
#else
            hal_uart_put_char(SC2006_UART_ID, buffer_tx.raw[uart_tx_state.i]);
#endif
            uart_tx_state.i++;
        }
        else
        {
            uart_tx_state.state = 2;
        }
        break;
    case 2:
        if (systick_timeout(&uart_tx_state.timer, 2000))
        {
            uart_tx_state.state = 0;
        }
        break;
    default:
        break;
    }
}
#endif

void user_uart_receive(void)
{
    uint8_t j = 0;
    uint8_t crc_temp = 0;
    uint8_t uart_rec_crc = 0;

    if (uart_rx_state.read_ok_flag)
    {
        uart_rx_state.read_ok_flag = 0;

        // 使用正确的CRC8校验算法替换原来的累加方式
        crc_temp = crc8_calculate(uart_rec_buf, RX_BUF_LEN-1); // 计算CRC
        uart_rec_crc = uart_rec_buf[RX_BUF_LEN - 1]; // 最后一个字节是CRC
        
        if (crc_temp == uart_rec_crc)
        {
            for (j = 0; j < RX_BUF_LEN; j++)
            {
                buffer_rx.raw[j] = uart_rec_buf[j];
            }
            // 只调用一次slave_receive_data处理完整数据包
            slave_receive_data();
        }
    }
}

void UART2_IRQHandler_callback(uint8_t id)
{
    volatile uint32_t flags;
    volatile uint8_t data;

    flags = __hal_uart_get_intr_flag(id);

    if (flags & UART_IF_RX_BYTE_DONE)
    {
        data = __hal_uart_get_rx_data(id);

        __hal_uart_clear_intr_flag(id, UART_IC_RX_BYTE_DONE);

        switch (uart_rx_state.state)
        {
        case RX_IDLE:
            if (data == 0xAA)
            {
                uart_rec_buf[uart_rx_state.index++] = data;
                uart_rx_state.state = RX_RECV_DATA;
            }
            break;

        case RX_RECV_DATA:
            uart_rec_buf[uart_rx_state.index++] = data;
            if (uart_rx_state.index >= RX_BUF_LEN)
            {
                uart_rx_state.state = RX_IDLE;
                uart_rx_state.index = 0;
                uart_rx_state.read_ok_flag = 1;
            }
            break;
        }
    }
}

void USER_DEBUG_PRINT(void)
{

    PRINT((LOG_POWER | INFO), "TX Packet Raw Data (Hex):" NEWLINE);
    for (int i = 0; i < TX_BUF_LEN; i++)
    {
        PRINT((LOG_POWER | INFO), "0x%02X ", buffer_tx.raw[i]);
    }
    PRINT((LOG_POWER | INFO), NEWLINE);

    PRINT((LOG_POWER | INFO), "RX Packet Raw Data (Hex):" NEWLINE);
    for (int i = 0; i < RX_BUF_LEN; i++)
    {
        PRINT((LOG_POWER | INFO), "0x%02X ",uart_rec_buf[i]);
    }
    PRINT((LOG_POWER | INFO), NEWLINE);
}

#endif
