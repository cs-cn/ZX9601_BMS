#include "all.h"

#if ENABLE_USER_TFT_IIC

volatile STRUCT_TFT_IICS_REG mcu_iics_reg = {0}; // iics操作内存
// uint8_t IIC_DATA[6] = {0,1,2,3,4,5};
STRUCT_TFT_IICS tft_iic_temp = {0};

void tft_iics_write_ctrl(void)
{
    static uint8_t temp_state = 0;
    static uint16_t temp_timer = 0;

    uint8_t temp_num = 0;
    switch (temp_state)
    {
    case 0:
        if (systick_state_keep(mcu_iics_reg.data.trig, &temp_timer, 1))
        {
            temp_state = 1;
        }
        break;

    case 1:
        // temp_num = mcu_iics_reg.data.num;
        if (mcu_iics_reg.data.crc_dis)
        {
            // memcpy8((uint8_t *)&tft_iic_temp.reg_temp.mcu_percent,(uint8_t *)&mcu_iics_reg.mcu_percent,1);
            tft_iic_temp.reg_temp.tft_percent = mcu_iics_reg.tft_percent;
            tft_iic_temp.reg_temp.result = mcu_iics_reg.result;
            mcu_iics_reg.data.trig = 0;
            temp_state = 0;
        }
        else
        {
            if (crc8_calc((uint8_t *)&mcu_iics_reg.data, 3, 0x07, 0x00) == mcu_iics_reg.w_crc) // temp_num
            {
                tft_iic_temp.reg_temp.tft_percent = mcu_iics_reg.tft_percent;
                tft_iic_temp.reg_temp.result = mcu_iics_reg.result;
                mcu_iics_reg.data.trig = 0;
                temp_state = 0;
            }

            if (systick_state_keep((1), &temp_timer, 4))
            {
                mcu_iics_reg.data.bytes[0] = 0;
                temp_state = 0;
            }
        }
        break;

    default:
        break;
    }
}

void tft_iics_read_port_status(void)
{
    for (uint8_t id = 0; id < PORT_NUM; id++)
    {
        if (port[id].out.role != PORT_NONE)
        {
            if (port[id].out.role == PORT_SOURCE)
            {
                tft_iic_temp.reg_temp.port_status |= 0x01 << id;
                // mcu_iics_reg.port_status |= 0x01 << id;
            }
            else if (port[id].out.role == PORT_SINK)
            {
                tft_iic_temp.reg_temp.port_status |= 0x10 << id;
                // mcu_iics_reg.port_status |= 0x10 << id;
            }
        }
        else
        {
            tft_iic_temp.reg_temp.port_status &= ~(0x01 << id);
        }
    }

    tft_iic_temp.reg_temp.power_C1 = user_ports[0].actual_power_w;
    tft_iic_temp.reg_temp.power_C2 = user_ports[1].actual_power_w;
    tft_iic_temp.reg_temp.power_A = user_ports[2].actual_power_w;

    // mcu_iics_reg.power_C1 = user_ports[0].actual_power_w;
    // mcu_iics_reg.power_C2 = user_ports[1].actual_power_w;
    // mcu_iics_reg.power_A = user_ports[2].actual_power_w;

    // PRINT((LOG_APP | INFO), "TEST----status:%x---power:%d--%d------"NEWLINE,mcu_iics_reg.port_status,
    // mcu_iics_reg.power_C1,user_ports[0].actual_power_w);

    // PRINT((LOG_APP | INFO), "TEST temp status:%x---power:%d--%d------"NEWLINE,tft_iic_temp.reg_temp.port_status,
    // tft_iic_temp.reg_temp.power_C1,user_ports[0].actual_power_w);
}

void key_event_set()
{
    if (tft_iic_temp.reg_temp.event == 0)
    {
        if (key[0].flag == KEY_1P)
        {
            tft_iic_temp.reg_temp.event = 0x01;
            tft_iic_temp.reg_temp.result = 0;
        }
        if (key[0].flag == KEY_2P)
        {
            tft_iic_temp.reg_temp.event = 0x02;
            tft_iic_temp.reg_temp.result = 0;
        }
    }
    else
    {
        if (tft_iic_temp.reg_temp.result)
        {
            tft_iic_temp.reg_temp.event = 0;
        }
    }
}

void tft_iics_read_ctrl(void)
{
    uint8_t temp_port_id;
    key_event_set(); // 外部是10ms执行一次
    if (systick_timeout(&tft_iic_temp.tft_data.read_update_tiemr, 100))
    {
        tft_iics_read_port_status();
        tft_iic_temp.reg_temp.r_crc = crc8_calc((uint8_t *)tft_iic_temp.reg_temp.bytes, sizeof(STRUCT_TFT_IICS_REG) - 5, 0x07, 0x00);
        memcpy8((uint8_t *)mcu_iics_reg.bytes, (uint8_t *)tft_iic_temp.reg_temp.bytes, sizeof(STRUCT_TFT_IICS_REG)); // tft_iic_temp.reg_temp.bytes
    }
}

void tft_iics_init(void)
{
    if (settings_in_rom.iics.pin == 0)
    {
        return;
    }
    hal_ate_config_test_iic(SEL_GPIO);
    hal_iic_s_deinit();
    hal_iic_s_init(IIC_S_SRAM, settings_in_rom.iics.addr);
    hal_iic_enable_intr(ENABLE, 0X04); // 从机地址匹配才会唤醒
    hal_pmu_set_wakeup(IIC_S_WAKEUP, ENABLE);
    // __hal_iic_s_clr_intr_flag();
    hal_ate_config_test_iic_io(settings_in_rom.iics.pin - 1);
    hal_iic_s_set_sram_addr((uint32_t *)mcu_iics_reg.bytes, sizeof(STRUCT_TFT_IICS_REG));
    //		hal_iic_s_set_sram_addr((uint32_t *)IIC_DATA, sizeof(IIC_DATA));
}

void tft_iics_module(void)
{
    tft_iics_read_ctrl();
    tft_iics_write_ctrl();
}
#endif
