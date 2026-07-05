/* include ------------------------------------------------------------------*/
#include "all.h"
#if ENABLE_USER_WIRELESS

/* private define -----------------------------------------------------------*/

/* private variables --------------------------------------------------------*/
volatile WIRELESS_IICS_REG wireless_iics_reg = {0}; // 映射的IIC
WIRELESS_IICS_T wireless_iics_temp = {0};           // 临时的IIC，存储映射的数据

/* public function prototype ------------------------------------------------*/

#define WIRELESS_IIC_R_MS 2
#define WIRELESS_IIC_W_MS 100


/* private function prototype -----------------------------------------------*/
static void iics_write_ctrl(void);
static void iics_read_ctrl(void);
static void Wireless_Request_Voltage(void);


void wireless_set_drive_state(uint8_t state) // 设置无线充工作状态
{
    wireless_iics_temp.wireless_work.power_flag = state;
}

uint8_t get_wireless_drive_state(void) // 获取无线充工作状态
{
    return wireless_iics_temp.wireless_work.power_flag;
}

uint8_t port_work_one_chg_wireless(void)
{
    // 1. 无线口必须是 SOURCE
    if (port[Wireless_Port_ID].out.steady_role != PORT_SOURCE)
        return 0;

    uint8_t sink_cnt = 0;

    // 2. 遍历其他端口
    for (uint8_t i = 0; i < PORT_NUM; i++)
    {
        if (i == Wireless_Port_ID)
            continue;

        uint8_t role = port[i].out.steady_role;

        // 出现 SOURCE（不允许）
        if (role == PORT_SOURCE)
            return 0;

        // 统计 SINK（正在充电）
        if (role == PORT_SINK)
        {
            sink_cnt++;
            if (sink_cnt > 1)
                return 0;   // 超过一个也不行
        }
    }

    return (sink_cnt == 1);   // 刚好 1 个在充电才返回 1
}

static void iics_read_ctrl(void)// 无线充读IIC
{
    static uint16_t timeout_clear = 0;
    switch (wireless_iics_temp.wireless_work.iic_r_state)
    {
    case 0: // 2ms进入写状态，收到无线充置位写标志就进入校验
        if (systick_state_keep(((1) && (wireless_iics_reg.Write_Enable)), &wireless_iics_temp.wireless_work.iic_r_timer, WIRELESS_IIC_R_MS))
        {
            wireless_iics_temp.wireless_work.iic_r_state = 1;
        }
        break;
    case 1: // 校验通过将数据写入临时变量
        if (crc8_calc((uint8_t *)(void *)wireless_iics_reg.bytes, 3, 0x1D, 0xFF) == wireless_iics_reg.bytes[3])
        {
            wireless_iics_reg.Write_Enable = 0;
            for (uint8_t i = 0; i < 3; i++)
            {
                wireless_iics_temp.reg_temp.bytes[i] = wireless_iics_reg.bytes[i];
            }
            timeout_clear = 0;
        }
        wireless_iics_reg.Write_Enable = 0;
        wireless_iics_temp.wireless_work.iic_r_state = 0;
        break;
    default:
        wireless_iics_temp.wireless_work.iic_r_state = 0;
        break;
    }

    if (systick_timeout(&timeout_clear, 15000))//和无线充通信断开15秒清零状态
    {
        wireless_iics_reg.Wireless_state = WIRELESS_STATE_IDLE;
    }
}

static void iics_write_ctrl(void)// 无线充写IIC
{
    if (systick_timeout(&wireless_iics_temp.wireless_work.iic_w_timer, WIRELESS_IIC_W_MS)) // 2ms进入写状态
    {
        wireless_iics_reg.allow_watt = wireless_iics_temp.wireless_work.watt * 2;                            // 允许功率
        wireless_iics_reg.Write_update = wireless_iics_temp.wireless_work.updata_state;                      // 更新使能
        wireless_iics_reg.allow_pressure_flag = wireless_iics_temp.wireless_work.allow_pressure;             // 是否允许调压
        wireless_iics_reg.percent = get_battery_capacity_percent();                                                        // 电量百分比
        wireless_iics_reg.voltage = *adcval.battery_voltage / 20;                                            // 电池电压
        wireless_iics_reg.R_CRC8 = crc8_calc((uint8_t *)(void *)wireless_iics_reg.bytes + 4, 3, 0x1D, 0xFF); // CRC校验
    }
}

void port_set_steady_role_wireless(uint8_t id)
{
    // 端口稳定状态，用于多口功率分配，system_port[id].out.role是实时状态，用于电源快速控制。
    if (port[id].out.steady_role)
    {
        if (systick_state_keep((!port[id].out.role), &port[id].in.steady_work_timer,
                               ((port[id].out.steady_role == PORT_SINK) ? (0) : (settings_in_rom.port[id].keep_steady_time * 100))))
        {
            port[id].out.steady_role = PORT_NONE;
        }
    }
    else
    {
        if (port[id].out.role)
        {
            port[id].in.steady_work_timer = 0;
            port[id].out.steady_role = port[id].out.role;
        }
    }
}

void port_wireless_hiccup(uint8_t id)
{
    port[id].out.role = PORT_NONE;
    port[id].out.gate = 0;
    port[id].in.state = PORT_WIRELESS_HICCUP;
    PRINT((LOG_PORT | INFO), "wireless_hiccup: %d " NEWLINE, id);
}

void user_wireless_led(uint32_t *scan_led, uint8_t state) // 移LED灯位，第五个灯是无线充灯
{
    static uint16_t last_tick_500 = 0;
    static uint16_t last_tick_300 = 0;
    static uint8_t led_500ms_flag = 0;
    static uint8_t led_300ms_flag = 0;
    switch (wireless_iics_reg.Wireless_state)
    {
    case WIRELESS_STATE_IDLE: // 无线充空闲状态下。系统充电就关闭无线充灯，系统放电就1秒闪一次
        // if (state == LED_CHG)
        // {
        //     *scan_led &= ~(1 << 4); // 关灯
        // }
        // else if (state == LED_DIS_CHG)
        // {
        //     if (systick_timeout(&last_tick_500, 1000))
        //     {
        //         led_500ms_flag = !led_500ms_flag;
        //     }
        //     if (led_500ms_flag)
        //     {
        //         *scan_led |= (1 << 4); // 开灯
        //     }
        //     else
        //     {
        //         *scan_led &= ~(1 << 4); // 关灯
        //     }
        // }
        break;
    case WIRELESS_STATE_BUSY:  // 无线充工作状态下常亮
        *scan_led |= (1 << 4); // 开灯
        break;
    case WIRELESS_STATE_FOD: // 无线充异物状态下300ms闪烁
        if (systick_timeout(&last_tick_300, 300))
        {
            led_300ms_flag = !led_300ms_flag;
        }
        if (led_300ms_flag)
        {
            *scan_led |= (1 << 4); // 开灯
        }
        else
        {
            *scan_led &= ~(1 << 4); // 关灯
        }
        break;
    default:
        break;
    }
}


static void Wireless_Request_Voltage(void) // 驱动电压设置
{
    uint8_t work_port;

    switch (wireless_iics_temp.wireless_work.power_flag)
    {
    case WIRELESS_POWER_NORMAL: // 直接关闭
        power[Wireless_Port_ID].gate = 0;
        break;

    case WIRELESS_POWER_CHG_FOLLOW:                                    // 充电随另一个口协议电压电流
        work_port = (protocol.typec[0].out.role == PORT_SINK) ? 0 : 1; // 充电端口
        power[Wireless_Port_ID].target.voltage_mv = power[work_port].protocol.voltage_mv;
        power[Wireless_Port_ID].target.current_ma = power[work_port].protocol.current_ma + 800;
        wireless_iics_temp.wireless_work.watt = WATT_5W;
        wireless_iics_temp.wireless_work.allow_pressure = 0;
        break;

    case WIRELESS_POWER_DISCHG_FOLLOW:                                   // 放电随另一个口协议电压电流
        work_port = (protocol.typec[0].out.role == PORT_SOURCE) ? 0 : 1; // 放电端口
        power[Wireless_Port_ID].target.voltage_mv = power[work_port].protocol.voltage_mv;
        power[Wireless_Port_ID].target.current_ma = power[work_port].protocol.current_ma + 800;
        wireless_iics_temp.wireless_work.watt = WATT_5W;
        wireless_iics_temp.wireless_work.allow_pressure = 0;
        break;

    case WIRELESS_POWER_IIC:                                            // iic读取调电压
        power[Wireless_Port_ID].target.current_ma = WIRELESS_HIGH_CURRENT_MA;
        power[Wireless_Port_ID].target.voltage_mv = wireless_iics_temp.reg_temp.Request_V * 20;
        if (power[Wireless_Port_ID].target.voltage_mv < 5000)//无线充没工作防止电压过高烧坏mos
        {
            power[Wireless_Port_ID].target.voltage_mv = 5000;
        }
        wireless_iics_temp.wireless_work.watt = WATT_15W;
        wireless_iics_temp.wireless_work.allow_pressure = 1;
        break;

    default:
        break;
    }
}

void port_wireless_ctrl(uint8_t id) // 无线充状态控制
{
    switch (port[id].in.state)
    {
    case PORT_WIRELESS_INIT:
        port[id].out.gate = 0;
        port[id].out.role = PORT_NONE;
        if (key[0].flag == KEY_1P)
        {
            port[id].in.state = PORT_WIRELESS_CHECK_OUTPUT;
        }
        break;

    case PORT_WIRELESS_CHECK_OUTPUT:

        port[id].out.gate = 1;
        port[id].out.role = PORT_SOURCE;
        port[id].in.state = PORT_WIRELESS_SOURCE_WORKING;

        wireless_iics_temp.wireless_work.idle_ts = 0;
        wireless_iics_temp.wireless_work.sleep_ts = 0;

        if (sys_ctrt.port_role & 0x0F) // 根据目前端口状态选择无线充工作模式
        {
            wireless_iics_temp.wireless_work.power_flag = WIRELESS_POWER_DISCHG_FOLLOW;
        }
        else if (sys_ctrt.port_role & 0xF0)
        {
            wireless_iics_temp.wireless_work.power_flag = WIRELESS_POWER_CHG_FOLLOW;
        }
        else
        {
            wireless_iics_temp.wireless_work.power_flag = WIRELESS_POWER_IIC;
        }
        break;

    case PORT_WIRELESS_SOURCE_WORKING:
        port[id].out.role = PORT_SOURCE;
        port[id].out.gate = 1;
        switch (wireless_iics_temp.reg_temp.Wireless_state) // 收到的无线充返回状态
        {
        case WIRELESS_STATE_BUSY:
            wireless_iics_temp.wireless_work.real_state = WIRELESS_STATE_BUSY;
            wireless_iics_temp.wireless_work.idle_ts = 0;
            wireless_iics_temp.wireless_work.sleep_ts = 0;
            break;

        case WIRELESS_STATE_IDLE:
            if (systick_timeout(&wireless_iics_temp.wireless_work.idle_ts, 3000))
            { // 收到的无线充返回空闲稳定3秒
                wireless_iics_temp.wireless_work.real_state = WIRELESS_STATE_IDLE;
            }
            if (systick_timeout(&wireless_iics_temp.wireless_work.sleep_ts, 10000))
            {
                port[id].out.role = PORT_NONE;
                port[id].out.gate = 0;
                wireless_iics_temp.reg_temp.Request_V = 250;//睡眠置为5V，避免唤醒电压过高烧坏mos
                port[id].in.state = PORT_WIRELESS_INIT;
            }
            break;
        default:
            wireless_iics_temp.wireless_work.real_state = WIRELESS_STATE_BUSY;
            wireless_iics_temp.wireless_work.idle_ts = 0;
            wireless_iics_temp.wireless_work.sleep_ts = 0;
            break;
        }

        if (key[0].flag == KEY_1P)
        {
            wireless_iics_temp.wireless_work.sleep_ts = 0;
        }
        
        if(sys_ctrt.manual_shutdown)
        {
            port[id].in.state = PORT_WIRELESS_INIT;
            port[id].out.role = PORT_NONE;
            port[id].out.gate = 0;
        }

        if ((settings_app.port[id].hiccup_trig == 1))
        {
            settings_app.port[id].hiccup_trig = 0;
            port_wireless_hiccup(id);
        }
        break;

    case PORT_WIRELESS_HICCUP:
        port[id].out.gate = 0;
        if ((get_port_role(0) == get_port_steady_role(0)) && (get_port_role(1) == get_port_steady_role(1))) // 等双口稳定再返回初始
        {
            port[id].in.state = PORT_WIRELESS_CHECK_OUTPUT;
        }
        break;

    default:
        break;
    }
}

void wireless_iics_init(void)
{
    hal_ate_config_test_iic(SEL_GPIO);
    hal_iic_s_deinit();
    hal_iic_s_init(IIC_S_SRAM, settings_in_rom.iics.addr);
    hal_iic_enable_intr(ENABLE, 0X04); // 从机地址匹配才会唤醒
    hal_pmu_set_wakeup(IIC_S_WAKEUP, ENABLE);
    hal_ate_config_test_iic_io(settings_in_rom.iics.pin - 1);
    hal_iic_s_set_sram_addr((uint32_t *)wireless_iics_reg.bytes, sizeof(wireless_iics_reg.bytes));
}

void Wireless_iics_module(void)
{
    static uint16_t first_ts = 0; // 初始化两秒不走无线充
    static uint8_t first_flag = 0;
    if (first_flag == 0)
    {
        if (systick_timeout(&first_ts, 2000))
        {
            first_flag = 1;
        }
        return;
    }

    iics_write_ctrl();
    iics_read_ctrl();
    Wireless_Request_Voltage();
}

#endif
