/* include ------------------------------------------------------------------*/
#include "all.h"


/* private define -----------------------------------------------------------*/


#if ENABLE_2016_INIT

/* private variables --------------------------------------------------------*/
static uint8_t ntc_state = 0;


/* public function prototype ------------------------------------------------*/
User_init_t User_init = {2, 3350/100, 4200 / 50, 45, UI_MODE_LED,18000000};


/* private function prototype -----------------------------------------------*/
static void ntc_read_once(void);
static uint32_t User_adc_to_resistance(uint16_t adc_val);
static void User_settings_init(void);
static void cell_mah_gpio_read_once(void);
static void display_gpio_read_once(void);

static uint32_t User_adc_to_resistance(uint16_t adc_val)//ADC转阻值
{
    // const uint16_t VREF_MV = 2253;   // ADC参考电压 (mV)
    // const uint16_t ADC_MAX = 2048;   // ADC满量程
    // const uint16_t I_UA    = 20;     // 恒流源电流 (uA)
    uint32_t resistance_k = 55 * adc_val;  //(VREF_MV * adc_val * 1000) / (ADC_MAX * I_UA)

    PRINT((LOG_APP | INFO), "ADC = %d, RES = %d " NEWLINE, adc_val, resistance_k);

    return resistance_k; // 单位：Ω
}

static void ntc_read_once(void) //上电读取NTC
{
    static uint16_t ntc_timer = 0;
    switch (ntc_state) {
    case 0:
        hal_analog_pdo_set(PDO_20UA, PDO_NTC1);
        ntc_state = 1;
        break;
    case 1:
        if (systick_timeout(&ntc_timer, 10)) {
            ntc_state = 2;
        }
        break;
    case 2:
        smooth_unit(adc_ctrl.value[ADC_AD2], &ntc[1].adc_smooth, 4);
        if (systick_timeout(&ntc_timer, 100)) {
            ntc_state = 3;
        }
        break;
    default:
        break;
    }

}

static void cell_mah_gpio_read_once(void) //读取PD6配置电池容量 上拉如果为高就是5000mAh
{
    static uint16_t cell_mah_ts = 0;
    // if(hal_gpio_get_input(CELL_MAH_PIN))
    if (systick_state_keep((hal_gpio_get_input(DISPLAY_PIN)), &cell_mah_ts, 20) == 1)
    {
        User_init.cell_mah = 5000/100;
    }

}

static void display_gpio_read_once(void) //读取PD7配置灯显模式 上拉如果为高就是数码管
{
    static uint16_t display_ts = 0;
    // if(hal_gpio_get_input(DISPLAY_PIN))
    if (systick_state_keep((hal_gpio_get_input(DISPLAY_PIN)), &display_ts, 20) == 1)
    {
        User_init.display_mode = UI_MODE_188;
    }

}

static void User_settings_init(void)//赋值电池 灯显配置信息
{
    settings_in_ram.capacity.cell_num = User_init.cell_num;         //电池个数
    settings_in_ram.capacity.battery_eoc_volt = User_init.cell_max_volt;    //电池最大电压

    for (size_t i = 0; i < TYPEC_NUM; i++)
    {
        settings_in_ram.charge[i].input_watt_pd = User_init.cell_max_watt;
        settings_in_ram.pd.ch[i].pdo_20v_curr = (User_init.cell_max_watt);//cell_max_watt*1000/20/50
    }
    
    settings_in_ram.capacity.single_cell_mah = User_init.cell_mah;      //电池容量

    settings_in_ram.display.hardware_ui_mode = User_init.display_mode;      //灯显模式
    
    if (User_init.display_mode == UI_MODE_188)      //数码管扫描模式
    {
        settings_in_ram.display.scan_irq_time = 3000/100;       //灯显扫描时间

        settings_in_ram.display.mode_alarm_array[0] = DISPLAY_188_STYLE_FLICKER_ALARM;
        settings_in_ram.display.mode_alarm_array[1] = DISPLAY_LED_STYLE_NONE;

        settings_in_ram.display.mode_charge_array[0] = DISPLAY_188_STYLE_CHECK_CAPACITY;
        settings_in_ram.display.mode_charge_array[1] = DISPLAY_LED_STYLE_NONE;

        settings_in_ram.display.mode_eoc_array[0] = DISPLAY_188_STYLE_CHECK_CAPACITY;
        settings_in_ram.display.mode_eoc_array[1] = DISPLAY_LED_STYLE_NONE;

        settings_in_ram.display.mode_discharge_array[0] = DISPLAY_188_STYLE_CHECK_CAPACITY;
        settings_in_ram.display.mode_discharge_array[1] = DISPLAY_LED_STYLE_NONE;

        settings_in_ram.display.mode_check_capacity_array[0] = DISPLAY_188_STYLE_CHECK_CAPACITY;
        settings_in_ram.display.mode_check_capacity_array[1] = DISPLAY_LED_STYLE_NONE;

        settings_in_ram.display.mode_battery_low_array[0] = DISPLAY_188_STYLE_FLICKER_CAPACITY;
        settings_in_ram.display.mode_battery_low_array[1] = DISPLAY_LED_STYLE_NONE;
    }
    User_init.full_capacity = (uint32_t)User_init.cell_mah * 3600 * 100;
    PRINT((LOG_APP | INFO), "full_capacity = %d " NEWLINE, User_init.full_capacity);
}

void User_init_config(void)//配置电池
{
    hal_gpio_mode(CELL_MAH_PIN | DISPLAY_PIN, GPIO_MODE_INPUT);
    hal_gpio_res(CELL_MAH_PIN | DISPLAY_PIN, GPIO_RES_PU);

    while (ntc_state != 3) //NTC和GPIO状态走完才退出
    {
        bsp_loop();
        ntc_read_once();
        cell_mah_gpio_read_once();
        display_gpio_read_once();
        hal_wdt_kick();
    }
    
    uint32_t res = User_adc_to_resistance(ntc[1].adc_smooth);

    if (res > 18000) {   // ----------- 2S 区间 (20kΩ ~ 27kΩ)
        User_init.cell_num = 2;
        User_init.cell_max_watt = 45;

        if (res > 26000)       User_init.cell_max_volt = 4200 / 50;  // 27k → 4.2V
        else if (res > 23000)  User_init.cell_max_volt = 4300 / 50;  // 24k → 4.3V
        else if (res > 21000)  User_init.cell_max_volt = 4350 / 50;  // 22k → 4.35V
        else                   User_init.cell_max_volt = 4400 / 50;  // 20k → 4.4V
    }
    else if (res > 9000) {  // ----------- 3S 区间 (10kΩ ~ 13kΩ)
        User_init.cell_num = 3;
        User_init.cell_max_watt = 65;

        if (res > 12500)       User_init.cell_max_volt = 4200 / 50;  // 13k → 4.2V
        else if (res > 11500)  User_init.cell_max_volt = 4300 / 50;  // 12k → 4.3V
        else if (res > 10500)  User_init.cell_max_volt = 4350 / 50;  // 11k → 4.35V
        else                   User_init.cell_max_volt = 4400 / 50;  // 10k → 4.4V
    }
    else {  // ----------- 4S 区间 (1kΩ ~ 3.9kΩ)
        User_init.cell_num = 4;
        User_init.cell_max_watt = 100;

        if (res > 3500)        User_init.cell_max_volt = 4200 / 50;  // 3.9k → 4.2V
        else if (res > 2500)   User_init.cell_max_volt = 4300 / 50;  // 3.0k → 4.3V
        else if (res > 1500)   User_init.cell_max_volt = 4350 / 50;  // 2.0k → 4.35V
        else                   User_init.cell_max_volt = 4400 / 50;  // 1.0k → 4.4V
    }

    PRINT((LOG_APP | INFO), "cell_num = %d, cell_max_watt = %d, cell_max_volt = %d" NEWLINE,
        User_init.cell_num, User_init.cell_max_watt, User_init.cell_max_volt * 50);
    PRINT((LOG_APP | INFO), "cell_mah = %d " NEWLINE, User_init.cell_mah * 100);
    PRINT((LOG_APP | INFO), "display_mode = %d " NEWLINE, User_init.display_mode);

    User_settings_init();

    hal_gpio_mode(CELL_MAH_PIN, GPIO_MODE_INPUT);
    hal_gpio_res(CELL_MAH_PIN, GPIO_RES_PD);

    hal_gpio_mode(DISPLAY_PIN,GPIO_MODE_INPUT);
    hal_gpio_res(DISPLAY_PIN, GPIO_RES_NONE);

}


#endif










