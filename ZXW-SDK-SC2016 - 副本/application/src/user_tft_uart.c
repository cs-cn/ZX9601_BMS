#include "all.h"

#if ENABLE_USER_TFT_UART

uart_tx_packet_t buffer_tx =
{
    .raw = {0}
};

// 定义UART控制结构体实例
uart_control_t uart_ctrl = 
{
    .rx_buffer = {0},
    .rx_index = 0,
    .rx_complete_flag = 0,
    .rx_state = UART_RX_IDLE,
    .tx_state = UART_SEND_IDLE,
    .tx_index = 0,
    .tx_timer = 0
};

 
void user_tft_uart_init(void)
{
    hal_uart_open(SC2006_UART_ID, UART_115200);
    hal_uart_config_tx(SC2006_UART_ID, UART_TX_GPIO0);
    //user_uart_config_rx_pin(SC2006_UART_ID, UART_RX_GPIO1);
    //hal_uart_config_rx(SC2006_UART_ID, ENABLE);
    hal_uart_enable_intr(SC2006_UART_ID, UART_IE_RX_BYTE_DONE);
}

static void user_tx_buffer_init(void)
{
    uint8_t source_id = 0;
    uart_ctrl.tx_index = 0;
    uart_ctrl.tx_state = UART_SEND_DATA;

    memset(&buffer_tx, 0, sizeof(uart_tx_packet_t));


    buffer_tx.fields.Data_header = 0xA5;
    buffer_tx.fields.Data_length = sizeof(buffer_tx.fields) - 1;
    buffer_tx.fields.port_role = sys_ctrt.port_role;
    buffer_tx.fields.C1_power = user_ports[0].actual_power_w;
    buffer_tx.fields.C2_power = user_ports[1].actual_power_w;
    buffer_tx.fields.A1_power = user_ports[2].actual_power_w;
    buffer_tx.fields.A2_power = user_ports[3].actual_power_w;
    buffer_tx.fields.battery_soc = (get_battery_capacity_percent() + 5) / 10;

    for (uint8_t id = 0; id < 2; id++)
    {
        if ((port[id].out.role == PORT_SOURCE) && (protocol.pd[id].out.pd_support))
        {
            source_id = id;
            break;
        }
    }

    buffer_tx.fields.PD0_pid = protocol.pd[source_id].out.sink_pid;
    buffer_tx.fields.PD0_vid = protocol.pd[source_id].out.sink_vid;
    buffer_tx.fields.PD0_cap = protocol.pd[source_id].out.sink_battery_cap;

    // NTC1
    if (sys_ctrt.bat_ntc_temp >= 0)
    {
        buffer_tx.fields.NTC1_data.bits.sign = 1;
        buffer_tx.fields.NTC1_data.bits.temp_val = (uint8_t)sys_ctrt.bat_ntc_temp;
    }
    else
    {
        buffer_tx.fields.NTC1_data.bits.sign = 0;
        buffer_tx.fields.NTC1_data.bits.temp_val = (uint8_t)(-sys_ctrt.bat_ntc_temp);
    }

    // NTC2
    if (sys_ctrt.pcb_ntc_temp >= 0)
    {
        buffer_tx.fields.NTC2_data.bits.sign = 1;
        buffer_tx.fields.NTC2_data.bits.temp_val = (uint8_t)sys_ctrt.pcb_ntc_temp;
    }
    else
    {
        buffer_tx.fields.NTC2_data.bits.sign = 0;
        buffer_tx.fields.NTC2_data.bits.temp_val = (uint8_t)(-sys_ctrt.pcb_ntc_temp);
    }

    uint8_t crc = 0;
    
    for (int i = 0; i < buffer_tx.fields.Data_length; i++)
    {
        crc += buffer_tx.raw[i];
    }
    buffer_tx.fields.crc_data = crc;
}

void user_tft_uart_send(void)
{
    switch (uart_ctrl.tx_state)
    {
    case UART_SEND_IDLE:
        user_tx_buffer_init();
        break;
    case UART_SEND_DATA:
        if (uart_ctrl.tx_index < TX_BUF_LEN)
        {
            hal_uart_put_char(SC2006_MASTER_UART_ID, buffer_tx.raw[uart_ctrl.tx_index]);
            uart_ctrl.tx_index++;
        }
        else
        {
            uart_ctrl.tx_state = UART_SEND_WAIT;
        }
        break;
    case UART_SEND_WAIT:
        if (systick_timeout(&uart_ctrl.tx_timer, 100))
        {
            uart_ctrl.tx_state = UART_SEND_IDLE;
        }
        break;
    default:
        break;
    }
}

#endif
