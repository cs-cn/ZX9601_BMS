#include "all.h"

MAIN_CTRL mc = {.state = STATE_INIT, .timer = 0, .sleep = false , .state2 = 0, .ready_to_sleep = 0 , .temp_sleep_flag = 0};

void hw_ddie_init(void) {
    // hal_flash_enable_intr(true, FLASH_1BIT_ERR | FLASH_2BIT_ERR);
    SysTick_Config(CPU_FREQ / 1000);

    hal_ate_config_swd(false);
    hal_iic_s_init(IIC_S_SRAM, 0x60);
#if LOG_EN
    hal_uart_open(LOG_UART, UART_2M);
    hal_uart_config_tx(LOG_UART, UART_TX_GPIO0);
#else
    #if ENABLE_USER_TFT_UART
    user_tft_uart_init();
    #endif
#endif
    PRINT((LOG_APP | INFO), NEWLINE);
    PRINT((LOG_APP | INFO), "SC2006 Reset" NEWLINE);

    settings_init_all();
#if WDT_ENABLE
    hal_wdt_enable(WDT_TIME, WDT_RST);
#endif

    hal_iic_ml_init(0x20, 2500000);
    hal_adie_reset_regmap();
    hal_iic_ml_crc_enable(false);

    hal_analog_reg_safe_init();
}

void hw_adie_init(void) {
    hal_adc_init(FREQ_10K, ADC_CHANNEL_EN_APP, ADC_CONTINUE, ADC_REF_2p253v);
    // hal_adc_init(FREQ_10K, settings_in_rom.other.adc_channel_en[0]
    //                        | settings_in_rom.other.adc_channel_en[1]<<8,
    //                        | settings_in_rom.other.adc_channel_en[2]<<16,
    //                        | settings_in_rom.other.adc_channel_en[3]<<24,
    //                         ADC_CONTINUE, ADC_REF_2p253v);
    hal_adc_set_code_calc_callback(adc_sample_result_calc_app);
}



void hw_gpio_init(void)
{
    hal_gpio_mode(GPIO0, GPIO_MODE_OUTPUT);
    hal_gpio_output(GPIO0,DISABLE);
    hal_gpio_res(GPIO0, GPIO_RES_NONE);

    hal_gpio_mode(GPIO1, GPIO_MODE_INPUT);
    hal_gpio_res(GPIO1, GPIO_RES_PD);
    
    //hal_gpio_mode(GPIO2, GPIO_MODE_OUTPUT);
    //hal_gpio_output(GPIO2,ENABLE);
    //hal_gpio_res(GPIO2, GPIO_RES_NONE);

    //hal_gpio_mode(GPIO3, GPIO_MODE_OUTPUT);
    //hal_gpio_output(GPIO3,ENABLE);
    //hal_gpio_res(GPIO3, GPIO_RES_NONE);


    //hal_gpio_mode(GPIO4, GPIO_MODE_OUTPUT);
    //hal_gpio_output(GPIO4,ENABLE);
    //hal_gpio_res(GPIO4, GPIO_RES_NONE);

    //hal_gpio_mode(GPIO5, GPIO_MODE_OUTPUT);
    //hal_gpio_output(GPIO5,ENABLE);
    //hal_gpio_res(GPIO5, GPIO_RES_NONE);

    //hal_gpio_mode(GPIO6, GPIO_MODE_OUTPUT);
    //hal_gpio_output(GPIO6,ENABLE);
    //hal_gpio_res(GPIO6, GPIO_RES_NONE);

    //hal_gpio_mode(GPIO7, GPIO_MODE_OUTPUT);
    //hal_gpio_output(GPIO7,ENABLE);
    //hal_gpio_res(GPIO7, GPIO_RES_NONE);


    hal_gpio_mode(AGPIO0, GPIO_MODE_INPUT);
    hal_gpio_res(AGPIO0, GPIO_RES_PU);
    hal_gpio_enable_intr(AGPIO0, GPIO_INT_FALLING);

    //hal_gpio_mode(AGPIO1, GPIO_MODE_OUTPUT);
    //hal_gpio_output(AGPIO1,DISABLE);
    //hal_gpio_res(AGPIO1, GPIO_RES_NONE);

    //hal_gpio_mode(AGPIO2, GPIO_MODE_INPUT);
    //hal_gpio_res(AGPIO2, GPIO_RES_NONE);

    hal_gpio_mode(AGPIO3, GPIO_MODE_OUTPUT);
    hal_gpio_output(AGPIO3,DISABLE);
    hal_gpio_res(AGPIO3, GPIO_RES_NONE);

    hal_gpio_mode(AGPIO4, GPIO_MODE_OUTPUT);
    hal_gpio_output(AGPIO4,ENABLE);
    hal_gpio_res(AGPIO4, GPIO_RES_NONE);

    //hal_gpio_mode(AGPIO5, GPIO_MODE_OUTPUT);
    //hal_gpio_output(AGPIO5,ENABLE);
    //hal_gpio_res(AGPIO5, GPIO_RES_NONE);
    
    //hal_gpio_mode(AGPIO6, GPIO_MODE_INPUT);
    //hal_gpio_res(AGPIO6, GPIO_RES_NONE);

    //hal_gpio_mode(AGPIO7, GPIO_MODE_INPUT);
    //hal_gpio_res(AGPIO7, GPIO_RES_NONE);

    //hal_gpio_mode(AGPIO8, GPIO_MODE_INPUT);
    //hal_gpio_res(AGPIO8, GPIO_RES_NONE);
}

void hw_init(void)
{
    hw_gpio_init();
    hw_ddie_init();
    hw_adie_init(); // ddie配置iicml后才能初始化adie
    chip_hardware_init();
}

void sw_init(void)
{
    #if ENABLE_USER_KEY
    key_init();
    #endif
    
    #if ENABLE_USER_PWM_LED
    user_pwm_init();
    #endif
    port_init();
    power_init();
    iicm_init();
    function_loop(protocol_init, PORT_NUM, (uint8_t *)settings_in_ram.hardware.port_type);
    
    #if ENABLE_2016_INIT
    User_init_config();
    #endif
    
    #if ENABLE_USER_DISPLAY && !LOG_EN
    display_scan_timer_init();
    #endif
    
    port_power_binding_init(); // 初始化端口电源绑定管理系统
    
    #if ENABLE_USER_NTC
    ntc_init();
    #endif
    
#if ENABLE_USER_UART
   user_uart_init();
#endif
   
#if ENABLE_DPDM_UART
    serail_port_init(user_dpdm_uart.dpdm_id, user_dpdm_uart.uart_id);
#endif

    battery_system_init();
}

void bsp_loop(void)
{
    hal_adie_intr_process();
    adc_loop_ctrl();
}

void soc_initialize(void)
{
    hw_init();
    sw_init();
}

#define READY_TO_SLEEP_TS 5000

void enter_sleep_mode(void)
{
    mc.temp_sleep_flag = ((settings_in_rom.other.sleep_en) &&
    #if ENABLE_USER_DISPLAY
    (display.mode == DISPLAY_NONE) &&
    #endif
    #if ENABLE_USER_KEY
    (key[0].flag == KEY_NONE) &&
    #endif
    (sys_ctrt.port_role==0)&&
    (!typec_cc_int));

    switch (mc.state2) {
    case 0:
        mc.ready_to_sleep = 0;
        if (systick_state_keep(((1)
        && (mc.temp_sleep_flag)
        ), &mc.timer, 5000)) {
            mc.timer = 0;
            mc.state2 = 1;
            #if SC2016
            sleep_close_clamp();
            #endif
        }
        break;
    case 1:
        mc.ready_to_sleep = 1;
        if (systick_state_keep(((1)
        && (mc.temp_sleep_flag)
        ), &mc.timer, READY_TO_SLEEP_TS)) {
            mc.state2 = 0;
            mc.state = STATE_SLEEP;
        }
        if(!mc.temp_sleep_flag) {
            mc.ready_to_sleep = 0;
            mc.state2 = 0;
        }
        break;
    default:
        break;
    }
    typec_cc_int = false;
}

void enter_work_mode(void)
{
    if ((1)
        #if USER_2016
        // &&(mos_get_offset())
        #endif
        &&systick_timeout(&mc.timer, 150))
    {
        hal_ate_config_test_iic(settings_in_rom.other.config_test_iic); // SEL_ALL_DIS, SEL_GPIO
        
        #if ENABLE_IICS_APP
        iics_init();
        #endif

        #if ENABLE_USER_WIRELESS
        wireless_iics_init();
        #endif

        #if ENABLE_DPDM_IICS
        user_dpdm_iics_init();
        #endif

		#if(ENABLE_USER_TFT_IIC)
		tft_iics_init();
		#endif
        mc.timer = 0;
        mc.sleep = false;
        STATE_TRANSITION(mc.state,STATE_WORK);
    }
}

void enter_iap_mode(void)
{
    if (!settings_in_rom.common.program_timeout)
    {
        return;
    }
    if (key[0].flag == settings_in_rom.common.program_key_type[program.count])
    {
        program.count++;
        if ((program.count >= 3) || (settings_in_rom.common.program_key_type[program.count] >= KEY_NO))
        {
            mc.state = STATE_IAP;
        }
    }
    if (systick_state_keep(((1) && (program.count)), &program.timer, settings_in_rom.common.program_timeout << 7))
    {
        program.count = 0;
    }
}


void loop_iap_mode(void)
{
    hal_dpdm_analog_en(0, ENABLE);
    hal_dpdm_comp_in_en(0, ENABLE);
    hal_iic_s_init(IIC_S_AMBA, 0);
    hal_ate_config_test_iic(SEL_DPDM);
    PRINT((LOG_APP | INFO), "program_chip_flash_ctrl: " NEWLINE);

    program.timer = 0;
    while (1)
    {
        hal_wdt_kick();
        if (systick_state_keep(((1)), &program.timer, 15000))
        {
            PRINT((LOG_APP | INFO), "SystemReset" NEWLINE);
            while (1)
            {
                NVIC_SystemReset();
            }
        }
    }
}

void main_loop(void)
{
    static uint16_t timer_1ms = 0;
    static uint16_t timer_10ms = 0;
    static uint16_t timer_100ms = 0;
    static uint16_t timer_1s = 0;

    #if ENABLE_DEBUG_MODE
    debug_print();
    #endif
	
    #if ENABLE_DCDC_SELF_TEST
    init_8815A_check();
	#endif
    
    #if ENABLE_PORT_BYPASS
    bypass_manage();
    #endif
	
    bsp_loop();           // ADC循环检测
    dead_batter_fun();
    protocol_module();        
    port_module();
    power_module();
    mos_matching_control();   
    mos_drive_ctrl();
    
    reg_safe_ctrl();          //解决锂保漏电可能造成死机问题
    charge_bat_eoc_det();     //充满检测功能
    port_power_manager();     //对端口和电源进行绑定
    fast_charge_management(); //快充协议开关管理
#if ENABLE_DPDM_IICS
    user_dpdm_iics_module();
#endif
    
    #if ENABLE_USER_DISPLAY
    display_module();
    #endif
    
    #if ENABLE_USER_NTC
    ntc_module();
    #endif
    

    #if ENABLE_PORT_SELF_INSERTION
    check_port_connections();
	#endif
    
    #if ENABLE_USER_WIRELESS
    Wireless_iics_module();
    #endif
    
    #if ENABLE_USER_TFT_UART
    user_tft_uart_send();
    #endif
	
    #if ENABLE_USER_KEY 
    key_module();
	#endif
	
    #if ENABLE_USER_UART
    user_uart_send();
    user_uart_receive();
    #endif
	
    #if ENABLE_DPDM_UART
    user_dpdm_uart_send_cut();
    #endif

    #if ENABLE_8580_BMS
    BMS_8580_TASK();
    #endif

    #if ENABLE_8570_BMS
    BMS_8570_TASK();
    #endif
    
    sc201x_ibus_limit_calibrate();

    if (systick_timeout(&timer_1ms, 1))
    {
        sys_ctrt.timestamp++;
        
        #if ENABLE_SOFT_PROJECT
        protect_module();
        #endif
#if defined(SC2006)
        handle_port_role_changes(); //AD7 AD8 电流采样分时复用
#endif

    }

    if (systick_timeout(&timer_10ms, 10))
    {

		#if ENABLE_USER_PWM_LED
		user_pwm_led_control();
		#endif
        update_system_port_role();      //用于汇总端口角色
        port_actual_power_Calculated(); //端口功率计算
        sys_charge_port_select();       //多口充电的充电端口判定
        
        #if ENABLE_IICS_APP
        iics_module();
        #endif
			
        #if(ENABLE_USER_TFT_IIC)
        tft_iics_module();
        #endif
			
        #if ENABLE_POWER_ALLOCATION //功率分配
        port_power_power_budget_management();
        soc_update_power_budget();
        #endif
        
        enter_iap_mode();               //进入IAP模式

    }

    if (systick_timeout(&timer_100ms, 100))
    {
        ;
    }

    if (systick_timeout(&timer_1s, 1000))
    {
        #if ENABLE_USER_CAPACITY
        soc_coulomb_task();  //电量计
        #endif
        
        #if SLEEP_ENABLE
        // enter_sleep_mode(); //进入休眠模式
        #endif
        
        #if ENABLE_PORT_LIGHT_LOAD
        Port_light_load_detection(); //轻载和小电流
        #endif

        #if ENABLE_USER_NFC
        gt6699_data_send();
        #endif
    }
}


int main(void)
{
    soc_initialize();

    while (1)
    {
        hal_wdt_kick();

        switch (mc.state)
        {
        case STATE_INIT:
            enter_work_mode();
            break;

        case STATE_WORK:
            main_loop();
            break;

        case STATE_SLEEP:
            #if SLEEP_ENABLE
            sleep_module();
            #endif
            STATE_TRANSITION(mc.state,STATE_IDLE);
            break;

        case STATE_IDLE:
            
            #if ENABLE_USER_KEY
            reset_key_variables();
            #endif
            
            #if ENABLE_USER_NTC
            ntc_init();
            #endif
        
            battery_system_init();
            STATE_TRANSITION(mc.state,STATE_WORK);
            break;

        case STATE_IAP:
            loop_iap_mode();
            break;
        default:
            STATE_TRANSITION(mc.state,STATE_INIT);
            break;
        }
    }
}


