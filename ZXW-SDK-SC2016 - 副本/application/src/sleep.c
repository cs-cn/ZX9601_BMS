#include "all.h"



volatile uint32_t sleep_mode = 0;
volatile uint32_t sleep_vote = 0;
volatile uint32_t sleep_wake_source = 0;
volatile uint8_t sleep_timer_count = 0;

void sleep_add_vote(SLEEP_MODULE module) {
    sleep_vote |= BIT(module);
}

void sleep_remove_vote(SLEEP_MODULE module) {
    sleep_vote &= ~BIT(module);
}

uint32_t sleep_get_vote(void) {
    return sleep_vote;
}

void sleep_close_clamp(void)
{
    for (uint8_t i = 0; i < PORT_NUM; i++)
    {
        if (settings_in_ram.hardware.port_type[i] == PORT_TYPE_TYPEC)
        {
            hal_analog_ndrv_clamp_en(i, false);
        }
    }
}

#if SLEEP_ENABLE
void sleep_pre_config(void) {
    
    /* disable all interrupt */
#if WDT_ENABLE
    hal_wdt_disable();
#endif
    hal_adc_stop();
    NVIC_DisableIRQ(SysTick_IRQn);//SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 防止systick意外中断唤醒。
    hal_analog_cc_lowpower_en(ENABLE);
    /* Close Analog Module */
    hal_analog_sleep();

    if(!settings_in_rom.other.sleep_toggle_en) {
        /* Suspend CC toggle */
        typec_state_suspend_all();
    }
    #if defined(SC2016)//解决待部分样机功耗偏高的问题。
    hal_asys_force_voltage_sel(ENABLE, VCC_FORCE);
    #endif
    
}


void sleep_restore_config(void) {
    /* re-enable all interrupt */
#if WDT_ENABLE
    hal_wdt_enable(WDT_TIME, WDT_RST);
#endif

    hal_adc_start();
    NVIC_EnableIRQ(SysTick_IRQn);
    hal_analog_cc_lowpower_en(DISABLE);

    if(!settings_in_rom.other.sleep_toggle_en) {
        typec_state_resume_all();
    }

    iicm_init();

    #if defined(SC2016)//解决待部分样机功耗偏高的问题。
    hal_asys_force_voltage_sel(DISABLE, VBUS_FORCE);
    hal_asys_force_voltage_sel(DISABLE, VCC_FORCE);
    #endif

}

void sleep_entry(SLEEP_LEVEL level) {
    const uint8_t asys_sleep[] = {SHIPPING_MODE, SUSPEND_MODE, GREEN_MODE};
    switch (level) {
        case SLEEP_SHIPPNG:
        case SLEEP_SUSPEND:
            hal_asys_lowpower_mode_entry(asys_sleep[level]);
            udelay(1200);
            break;
        case SLEEP_GREEN:
            hal_asys_lowpower_mode_entry(asys_sleep[level]);
            udelay(1000);
        case SLEEP_SLEEP:
             if (hal_iic_ml_is_intr_occured()) {
                return;
            }
            mcu_sleep(_SLEEP);
            break;
        case SLEEP_STANDBY:
        case SLEEP_IDLE:
        default:
            mcu_sleep(_STANDBY);
            break;
    }
}

volatile uint8_t sleep_timer0_enter_flag = 0;
void sleep_timer0_enter_ctrl(void) {
    sleep_timer0_enter_flag = 1;
}
void sleep_ctrl(void) {
    sleep_timer0_enter_flag = 0;
    if (settings_in_rom.other.sleep_mode <= SLEEP_SUSPEND) {
#ifdef SC2016
        hal_asys_pwr_buffer(false);
#endif
Resleep:
        PRINT((LOG_SLEEP | DEBUG), "Sleep..." NEWLINE);
        if (hal_iic_ml_is_intr_occured()) {
            goto Exit;
        }
        // hal_timer_start(TIM_ID0, CLK_MODE_MS, 1000);
        // hal_pmu_set_wakeup(TIM0_WAKEUP, ENABLE);
        __NOP();__NOP();__NOP();__NOP();__NOP();
        sleep_entry(settings_in_rom.other.sleep_mode);
        __NOP();__NOP();__NOP();__NOP();__NOP();
        goto Resleep;
    } else {
#ifdef SC2016
        hal_asys_pwr_buffer(true);
#endif
        
        if (hal_iic_ml_is_intr_occured()) {
            goto Exit;
        }
        hal_timer_register_callback(TIM_ID0, sleep_timer0_enter_ctrl);
        hal_timer_start(TIM_ID0, CLK_MODE_MS, 2000);
        hal_pmu_set_wakeup(TIM0_WAKEUP, ENABLE);
        __NOP();__NOP();__NOP();__NOP();__NOP();
        sleep_entry(settings_in_rom.other.sleep_mode);
        __NOP();__NOP();__NOP();__NOP();__NOP();
Resleep_toggle:
        PRINT((LOG_SLEEP | DEBUG), "Sleep...toggle" NEWLINE);
        if (hal_iic_ml_is_intr_occured()) {
            goto Exit;
        }
        if(sleep_timer0_enter_flag) {
            sleep_timer0_enter_flag = 0;
            hal_timer_start(TIM_ID0, CLK_MODE_MS, 2000);
            hal_pmu_set_wakeup(TIM0_WAKEUP, ENABLE);
            __NOP();__NOP();__NOP();__NOP();__NOP();
            sleep_entry(SLEEP_SLEEP);
            __NOP();__NOP();__NOP();__NOP();__NOP();
            hal_analog_reg_safe_moniter();
            goto Resleep_toggle;
        }
    }

    Exit:
    hal_timer_stop(TIM_ID0);
    hal_asys_lowpower_mode_entry(ACTIVE_MODE);
}



void sleep_IO_process(void)
{
    //如果功耗高，注意浮空IO，设为输入下拉有些IO有效
    
#if ENABLE_USER_DISPLAY
    // hal_gpio_mode((IO_LED1_NUM) | (IO_LED2_NUM) | (IO_LED3_NUM) | (IO_LED4_NUM) | (IO_LED0_NUM),GPIO_MODE_INPUT);//LED num
    // hal_gpio_res((IO_LED1_NUM) | (IO_LED2_NUM) | (IO_LED3_NUM) | (IO_LED4_NUM) | (IO_LED0_NUM), GPIO_RES_PD);
#endif

    hal_gpio_mode(AGPIO2|AGPIO3,GPIO_MODE_INPUT);
    hal_gpio_res(AGPIO2|AGPIO3, GPIO_RES_PD);
    
    hal_gpio_mode(GPIO3|GPIO4|GPIO5,GPIO_MODE_INPUT);
    hal_gpio_res(GPIO3|GPIO4|GPIO5, GPIO_RES_PD);
    

    iicm_ce_disable_all();

    hal_pmu_set_wakeup(ANA_WAKEUP, ENABLE);

    #if ENABLE_USER_NTC
    ntc_close_curr_source();
    #endif
    
    sys_ctrt.timestamp = 0;//时间清零
    
}

void wake_up_io_process(void)
{
#if ENABLE_USER_DISPLAY
    // hal_gpio_mode((IO_LED1_NUM) | (IO_LED2_NUM) | (IO_LED3_NUM) | (IO_LED4_NUM) | (IO_LED0_NUM),GPIO_MODE_INPUT);
    // hal_gpio_res((IO_LED1_NUM) | (IO_LED2_NUM) | (IO_LED3_NUM) | (IO_LED4_NUM) | (IO_LED0_NUM), GPIO_RES_NONE);
#endif

    hal_gpio_res(settings_in_rom.other.sleep_gpio_pd[0]
        | (settings_in_rom.other.sleep_gpio_pd[1]<<8)
        | (settings_in_rom.other.sleep_gpio_pd[2]<<16), GPIO_RES_NONE);
}

void sleep_module(void) {
    PRINT((LOG_SLEEP | DEBUG), "sleep_process_IN" NEWLINE);
    sleep_IO_process();
    sleep_pre_config();
    sleep_ctrl();
    sleep_restore_config();
    wake_up_io_process();

    // if (sleep_wake_source != BIT(SLEEP_TIMER)) {
    //     PRINT((LOG_SLEEP | DEBUG), "Wake Source: 0x%08X, 0x%08X" NEWLINE, sleep_wake_source, int_wakeup_flag);
    // }
    PRINT((LOG_SLEEP | DEBUG), "sleep_process_OUT" NEWLINE);
}
#endif
