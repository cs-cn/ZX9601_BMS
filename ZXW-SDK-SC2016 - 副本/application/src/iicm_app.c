#include "all.h"

STRUCT_IICM iicm[IICM_NUM];

#if defined(SC2016)
void hal_charge_write_bytes(uint8_t addr, uint8_t *data, uint8_t len) {
    hal_adie_set_regmap_data(0X00000200 + addr, data, len);
}
void hal_charge_write_byte(uint8_t addr, uint8_t val) {
    uint8_t charge_conf = val;
    hal_adie_set_regmap_data(0X00000200 + addr, &charge_conf, 1);
}
void hal_charge_read_bytes(uint8_t addr, uint8_t* data, uint8_t len) {
    hal_adie_get_regmap_data(0X00000200 + addr, data, len);
}
#endif

void iicm_write_byte(uint8_t im, uint8_t addr, uint8_t reg, uint8_t* data, uint8_t len) {
    uint8_t temp_data[10];    
    uint8_t pin = settings_in_ram.iicm[im].pin;
    temp_data[0] = reg;
    memcpy8(&temp_data[1], data, len);
    if (pin == 0) {
    } else if (pin <= 2) {
        pin -= 1;
        hal_iic_m_change_addr(pin, addr);
        hal_iic_m_transfer(pin, temp_data, len+1, NULL, 0);
    } else if (pin == 3) {
    } else if (pin == 4) {
#if defined(SC2016)
        hal_charge_write_bytes(reg, data, len);
#endif
    } else { 
        #if ENABLE_USER_I2C_SOFT       
        i2c_soft_addr(settings_in_ram.iicm[im].addr);
        i2c_soft_transfer(temp_data, len+1, NULL, 0);
        #endif
    }
}

void iicm_read_byte(uint8_t im, uint8_t addr, uint8_t reg, uint8_t* data, uint8_t len) {
    uint8_t pin = settings_in_ram.iicm[im].pin;
    if (pin == 0) {
    } else if (pin <= 2) // hardware iic master
    {
        pin -= 1;
        hal_iic_m_change_addr(pin, addr);
        hal_iic_m_transfer(pin, &reg, 1, data, len);
    } else if (pin == 3) // software iic master
    {
    } else if (pin == 4) // inside iicm
    {
#if defined(SC2016)
        hal_charge_read_bytes(reg, data, len);
#endif 
    } else {
        #if ENABLE_USER_I2C_SOFT
        i2c_soft_addr(settings_in_ram.iicm[im].addr);
        i2c_soft_transfer(&reg, 1, data, len);
        #endif
    }
}

#if ENABLE_DCDC_SC8808

// idc是iicm的序号，ip是power的序号
void iicm_write_input_sc8808(uint8_t im, uint8_t ip) {
    #if 1
    uint16_t temp_vbus_val;
    uint16_t temp_ibus_val;
    // uint16_t temp_ibus_val_charge;
    // uint16_t temp_ibus_val_discharge;
    temp_vbus_val = power[ip].drive.voltage_mv + power[ip].cable_curr_add_volt.val;
    temp_ibus_val = power[ip].drive.current_ma;

    // 内部FB
    if(temp_vbus_val <= 21000) {
        temp_vbus_val = ((uint32_t)(temp_vbus_val - 540) * 51 >> 10); // 除20
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X04][1] = temp_vbus_val & 0xFF;
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X05][1] = (temp_vbus_val>>8) & 0X03;
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X05][1] &= ~0x04;
    } else {
        temp_vbus_val = ((uint32_t)(temp_vbus_val - 21050) * 41 >> 11); // 除50
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X04][1] = temp_vbus_val & 0xFF;
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X05][1] = (temp_vbus_val>>8) & 0X03;
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X05][1] |= 0x04;
    }

    if(temp_ibus_val >= 475) {
        temp_ibus_val = (((uint32_t)temp_ibus_val - 475) * 54 >> 12); // 除275
        temp_ibus_val = MIN(temp_ibus_val, 0XFF);
    } else {
        temp_ibus_val = 0;
    }
    settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X06][1] = temp_ibus_val;
    settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X07][1] = temp_ibus_val;
    
    if (power[ip].drive.pstop_en) {
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X10][1] &= ~0x02;
    } else {
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X10][1] |= 0x02;
    }

    if (PORT_SOURCE == power[ip].drive.role) {
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X16][1] |= 0x80;
    } else {
        settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X16][1] &= ~0x80;
    }

    // if((capacity.battery_status == BATTERY_OFF) && (PORT_SINK == power[ip].drive.role)) {
    //     settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X06][1]= 0x0C;
    // } else {
    //     settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X06][1] = 0xFF;
    // }

    // settings_in_ram.iicm[im].reg[SC8808_ADDR_ARRAY_0X07][1] = (power[ip].drive.vinreg_voltage * 10 >> 10) - 1;
    // IICM_SC8808.BYTE.AD_START = 1;//!MainRun.Sleep;
    #endif
}
#endif


#if ENABLE_DCDC_SC8815
// idc是iicm的序号，ip是power的序号
void iicm_write_input_sc8815(uint8_t im, uint8_t ip) {
    uint16_t temp_vbus_val;
    uint16_t temp_ibus_val;
    temp_vbus_val = power[ip].drive.voltage_mv + power[ip].cable_curr_add_volt.val;
    temp_ibus_val = power[ip].drive.current_ma;

    if (!settings_in_ram.iicm[im].vbus_fb_sel) {
        if (settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X0A][1] & 0x10) {
            // 外部FB
            
            temp_vbus_val = ((uint32_t)(temp_vbus_val) * 203 >> 12); // 100K比11K的就用这个公式
            //temp_vbus_val = ((uint32_t)(temp_vbus_val) * 186 >> 12); // 100K比10K的就用这个公式
            //temp_vbus_val = ((uint32_t)(temp_vbus_val) * 144 >> 12); // 100K比7.5K的就用这个公式
            
            settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X03][1] = temp_vbus_val >> 2;
            settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X04][1] = (temp_vbus_val & 0X0003) << 6;
            
        } else {
            // 内部FB
            temp_vbus_val = ((uint32_t)(temp_vbus_val) * 41 >> 10); // 除25
            settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X01][1] = temp_vbus_val >> 2;
            settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X02][1] = (temp_vbus_val & 0X0003) << 6;
        }
    } else {
#if defined(SC2006)
        hal_dac_set_voltage_fb(settings_in_ram.iicm[im].vbus_fb_sel - 1, temp_vbus_val);
#endif
    }


    //temp_ibus_val = ((uint32_t)temp_ibus_val * 87 >> 11); // 10m
	temp_ibus_val = ((uint32_t)temp_ibus_val * 45 >> 11); //  5m
    
    temp_ibus_val = MIN(temp_ibus_val, 0XFF);
    settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X05][1] = temp_ibus_val;
    
    static uint8_t temp_pstop_state[PORT_NUM];
    switch (temp_pstop_state[ip]) {
    case 0:
        if (power[ip].drive.pstop_en) {
            if (settings_in_ram.iicm[im].pstop_pin < 20) {
                hal_gpio_output(1 << settings_in_ram.iicm[im].pstop_pin, DISABLE);
                hal_gpio_mode(1 << settings_in_ram.iicm[im].pstop_pin, GPIO_MODE_OUTPUT);
            } else if (settings_in_ram.iicm[im].pstop_pin == 20) {
                settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X0C][1] |= 0x40;
            }
            temp_pstop_state[ip] = 1;
        }
        break;
    case 1:
        if (!power[ip].drive.pstop_en) {
            if (settings_in_ram.iicm[im].pstop_pin < 20) {
                hal_gpio_output(1 << settings_in_ram.iicm[im].pstop_pin, ENABLE);
                hal_gpio_mode(1 << settings_in_ram.iicm[im].pstop_pin, GPIO_MODE_OUTPUT);
            } else if (settings_in_ram.iicm[im].pstop_pin == 20) {
                settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X0C][1] &= ~0x40;
            }
            temp_pstop_state[ip] = 0;
        }
        break;
    default:
        temp_pstop_state[ip] = 0;
        break;
    }

    if (PORT_SOURCE == power[ip].drive.role) {
        settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X09][1] |= 0x80;
    } else {
        settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X09][1] &= ~0x80;
    }

    if(sys_bat.dead_bat_set)
    {
        settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X05][1] = 0x29;
        settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X06][1] = 0x29;
    }
    else
    {
        #if ENABLE_PORT_BYPASS
        if (bypass_ctrt.flag)
        {
            if(sys_ctrt.bypass_current)
            {
               settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X05][1] = 0x29;
            }
            else
            {
               settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X05][1] = 0x15;
            }
        }
        else
        {
            if (PORT_SINK == power[ip].drive.role)
            {
               settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X06][1] = 0x6a;
            }
            else
            {
                 settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X06][1] = 0xFF;
            }
        }
        #else 
        if (PORT_SINK == power[ip].drive.role)
        {
            settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X06][1] = 0x6a;
        }
        else
        {
            settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X06][1] = 0xFF;
        }
    #endif
    }
    

    //settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X07][1] = (power[ip].drive.vinreg_voltage * 10 >> 10) - 1;
    settings_in_ram.iicm[im].reg[SC8815_ADDR_ARRAY_0X07][1] = (power[ip].drive.vinreg_voltage/100) - 1;
    // IICM_SC8815.BYTE.AD_START = 1;//!MainRun.Sleep;
}
void iicm_read_input_sc8815(uint8_t im, uint8_t ip) {
    # if 1
    switch (iicm[im].read.state) {
        case 0:
            if (systick_timeout(&iicm[im].read.timer, 100)) {
                iicm[im].read.state = 1;
            }
            break;
        case 1:  
            #if 0//main loop限制2ms应用限制，所以默认不开   
            iicm_read_byte(im, 0x0D, iicm[im].read.reg_temp, 10);
            iicm[im].read.vbus_voltage = ((iicm[im].read.reg_temp[0] << 2) + (iicm[im].read.reg_temp[1] >> 6) + 1) * 25;
            iicm[im].read.battery_voltage =
                ((iicm[im].read.reg_temp[2] << 2) + (iicm[im].read.reg_temp[3] >> 6) + 1) * 25;
            iicm[im].read.vbus_current =
                ((iicm[im].read.reg_temp[4] << 2) + (iicm[im].read.reg_temp[5] >> 6) + 1) / 100;
            iicm[im].read.battery_current =
                ((iicm[im].read.reg_temp[6] << 2) + (iicm[im].read.reg_temp[7] >> 6) + 1) / 100;
            #endif
			//iicm_read_byte(im, 0x00, iicm[im].read.reg_temp, 1);
			//sys_ctrt.SC8815_IIC00 =  iicm[im].read.reg_temp[0];
           	//iicm_read_byte(im, 0x13, iicm[im].read.reg_temp, 4);//-ymm 增加读取8815 adc采样值
            //iicm[im].read.battery_current =((uint16_t)(iicm[im].read.reg_temp[0] << 2) + (iicm[im].read.reg_temp[1] >> 6) + 1) * 25;//1000/50	ma	
            iicm[im].read.state++;
            break;
        case 2:
            iicm_read_byte(im, settings_in_ram.iicm[im].addr,0x17, iicm[im].read.reg_temp, 1);
            iicm[im].read.eoc_flag = (iicm[im].read.reg_temp[0] & 0x02) >> 1;
            iicm[im].read.state++;
            break;
        default:
            iicm[im].read.state = 0;
            break;
    }
    #endif
	
	#if 0

    // 移除静态变量reg_addr，使用每个实例独立的reg_addr变量
    if (systick_timeout(&iicm[im].read.timer, 100)) {
        // 读取当前地址的寄存器值
        iicm_read_byte(im, iicm[im].read.reg_addr, &iicm[im].read.reg_temp[iicm[im].read.reg_addr], 1);
        
        // 更新到下一个地址
        iicm[im].read.reg_addr++;
        if (iicm[im].read.reg_addr > 0x17) {
            iicm[im].read.reg_addr = 0x00;
        }
    }
	
	#endif

}
#endif

#if ENABLE_DCDC_SC8911
void iicm_write_input_sc8911(uint8_t im, uint8_t ip) {
    uint16_t temp_vbus_val;
    uint16_t temp_ibus_val;

    temp_vbus_val = power[ip].drive.voltage_mv + power[ip].cable_curr_add_volt.val;
    temp_ibus_val = power[ip].drive.current_ma;

    temp_vbus_val = (((uint32_t)temp_vbus_val - 3300) * 51 >> 9); // 除25
    settings_in_ram.iicm[im].reg[SC8911_ADDR_ARRAY_0X05][1] = temp_vbus_val >> 8;
    settings_in_ram.iicm[im].reg[SC8911_ADDR_ARRAY_0X04][1] = temp_vbus_val & 0X00ff;

    temp_ibus_val = (((uint32_t)temp_ibus_val - 460) * 51 >> 10); // 除20
    temp_ibus_val = MIN(temp_ibus_val, 0XFF);
    settings_in_ram.iicm[im].reg[SC8911_ADDR_ARRAY_0X06][1] = 
    settings_in_ram.iicm[im].reg[SC8911_ADDR_ARRAY_0X03][1] = temp_ibus_val;
        

    if (PORT_SOURCE == power[ip].drive.role) {
        settings_in_ram.iicm[im].reg[SC8911_ADDR_ARRAY_0X0C][1] |= 0x80;
    } else {
        settings_in_ram.iicm[im].reg[SC8911_ADDR_ARRAY_0X0C][1] &= ~0x80;
    }
    settings_in_ram.iicm[im].reg[SC8911_ADDR_ARRAY_0X07][1] = (((uint32_t)power[ip].drive.vinreg_voltage - 4400) * 59 >> 12);
}
void iicm_read_input_sc8911(uint8_t im, uint8_t ip) {
    switch (iicm[im].read.state) {
        case 0:
            if (systick_timeout(&iicm[im].read.timer, 100)) {
                iicm[im].read.state = 1;
            }
            break;
        case 1:
            iicm_read_byte(im, settings_in_ram.iicm[im].addr,0x0E, iicm[im].read.reg_temp, 3);
            iicm[im].read.eoc_flag = (((iicm[im].read.reg_temp[1] & 0xE0) == 0XA0) ? (1) : (0));
            iicm[im].read.state++;
            break;
        default:
            iicm[im].read.state = 0;
            break;
    }
}
#endif


#if ENABLE_DCDC_SC8910
void iicm_write_input_sc8910(uint8_t im, uint8_t ip) {}

void iicm_read_input_sc8910(uint8_t im, uint8_t ip) {}
#endif
int16_t sc201x_ibus_limit_calibrate_val = 0;

#if defined(SC2016) && !SC2016_REG_MODE && ENABLE_DCDC_SC2016
void iicm_write_sc2016_via_charge_drive(uint8_t im, uint8_t ip) {
    static uint8_t temp_state = 0;
    static uint16_t temp_timer = 0;
    static uint8_t temp_2017_otg_ec_state;
    static uint16_t test_print_timer = 0;

    static uint8_t temp_dcdc_en[2];
    static uint8_t temp_pstop_en[2];
    static uint8_t temp_otg_en[2];
    static uint16_t temp_ibat[2];
    static uint16_t temp_ibus[2];
    static uint16_t temp_vbus[2];
    static uint16_t temp_vinreg[2];
 
    switch (temp_state) {
    case 0:
        hal_chrg_set_param(CHRG_PSTOP, 1);
        // CONF0
        if(sys_bat.Number > 1) {
		   hal_chrg_set_param(CHRG_CELL_NUM, CHRG_MULTICELL);
        } else {
           hal_chrg_set_param(CHRG_CELL_NUM, CHRG_ONECELL);
        }
        hal_chrg_set_param(CHRG_IBUS_GAIN, CHRG_20X_GAIN);
        hal_chrg_set_param(CHRG_IBAT_GAIN, CHRG_20X_GAIN);
        hal_chrg_set_param(CHRG_OTG, CHRG_DISCHRG_MODE);
        hal_chrg_set_param(CHRG_DCDC_EN, DISABLE);
        // CONF1
        hal_chrg_set_param(CHRG_BB_MODE, CHRG_BB_PFM);
        hal_chrg_set_param(CHRG_SW_FREQ, CHRG_SWITCHING_240kHz);
        hal_chrg_set_param(CHRG_PSTOP, 1);//1是stop模式。0是解除stop
        hal_chrg_set_param(CHRG_OPT_BB, 0);
        hal_chrg_set_param(CHRG_OPT_ILIMT, CHRG_ILIMIT_20A);
        // CONF2
        hal_chrg_set_param(CHRG_OPT_SW1, 0);
        hal_chrg_set_param(CHRG_OPT_SW2, 0);
        hal_chrg_set_param(CHRG_IBUS_RSENSE, CHRG_RES_5mOhm);
        hal_chrg_set_param(CHRG_IBAT_RSENSE, CHRG_RES_5mOhm);
        // CONF4
        hal_chrg_set_param(CHRG_IEOC_DIR, IEOC_IBAT);
        hal_chrg_set_param(CHRG_VINDPM_LOOP, ENABLE);
        hal_chrg_set_param(CHRG_IBUS_LOOP, ENABLE);
        hal_chrg_set_param(CHRG_IBAT_LOOP, ENABLE);
        hal_chrg_set_param(CHRG_OPT_TCC, ENABLE);//涓流使能
        hal_chrg_set_param(CHRG_VBAT_IEOC_EN, ENABLE);
        hal_chrg_set_param(CHRG_IEOC, EOC_TH_300mA);
        hal_chrg_set_param(CHRG_OPT_VBAT_VTERM, 1);
        // CONF5
        hal_chrg_set_param(CHRG_CSNS_VBUSM, 0x0F);
        // CONF6
        hal_chrg_set_param(CHRG_SHT_DLY, 0);
        hal_chrg_set_param(CHRG_SHT_DET, 0);
        // CONF7
        hal_chrg_set_param(CHRG_OPT_TDH_SW1, CHRG_DEAD_TIME_12ns);//对应的死区时间是HD1
        hal_chrg_set_param(CHRG_OPT_TDL_SW1, CHRG_DEAD_TIME_12ns);//对应的死区时间是LD1
        // CONF8
        hal_chrg_set_param(CHRG_OPT_TDH_SW2, CHRG_DEAD_TIME_12ns);//对应的死区时间是HD2
        hal_chrg_set_param(CHRG_OPT_TDL_SW2, CHRG_DEAD_TIME_12ns);//对应的死区时间是LD2
        // CONF9
        hal_chrg_set_param(CHRG_OPT_TRIK_OCC, 0);
        hal_chrg_set_param(CHRG_VIN_OK, 0);
        hal_chrg_set_param(CHRG_ITCC_IND, CHRG_4p7uH);
        hal_chrg_set_param(CHRG_TCC_OP3A, CHRG_TCC_150mA);
        hal_chrg_flush_param();
        DELAY(100);
        //默认是要otg = 0;
        hal_chrg_set_param(CHRG_OTG, CHRG_CHRG_MODE);
        hal_chrg_flush_param();
        temp_timer = 0;
        temp_state = 1;
        break;
    case 1:
        if(PORT_SOURCE == power[ip].drive.role) 
        {
            temp_vbus[0] = power[ip].drive.voltage_mv + power[ip].cable_curr_add_volt.val;
        } 
        else 
        {
            temp_vbus[0] = (uint16_t)sys_bat.eoc_voltage;        
        }

        if(sys_bat.charge_trickle) 
        {
            temp_ibat[0] = 300;
        } 
        else
        {
            temp_ibat[0] = 12000;
        }


        if (sys_ctrt.dis_chg_close_fast_chg)//放电低温降额
        {
            temp_ibus[0] = 2000;
        }


        temp_ibus[0] = power[ip].drive.current_ma + sc201x_ibus_limit_calibrate_val;

        if(power[ip].drive.pstop_en && !iicm[im].read.eoc_flag) {
            temp_pstop_en[0] = 0;
        } else {
            temp_pstop_en[0] = 1;
        }
        if(sys_bat.Number > 1) {
            if(PORT_SOURCE == power[ip].drive.role) {
                temp_otg_en[0] = 1;
            } else {        
                temp_otg_en[0] = 0;
            }
            if(power[ip].drive.role) {
                temp_timer = 0;
                temp_dcdc_en[0] = 1;
            } else {
                if(systick_timeout(&temp_timer, 100)) {
                    temp_dcdc_en[0] = 0;
                }        
            }
        } else {
            static uint8_t temp_drive_role = 0xff;
            switch (temp_2017_otg_ec_state) {
            case 0:
                if(temp_drive_role != power[ip].drive.role) {
                    temp_2017_otg_ec_state = 1;
                    temp_timer = 0;
                }
                break;
            case 1:
                temp_otg_en[0] = 1;
                if(systick_timeout(&temp_timer, 10)) {
                    temp_2017_otg_ec_state = 2;
                    temp_dcdc_en[0] = 0;
                }
                break;
            case 2:
                if(power[ip].drive.role) {
                    temp_dcdc_en[0] = 1;
                    temp_drive_role = power[ip].drive.role;
                    if(PORT_SOURCE == power[ip].drive.role) {
                        temp_otg_en[0] = 1;
                    } else {
                        temp_otg_en[0] = 0;
                    }
                    temp_2017_otg_ec_state = 0;
                }
                break;
            default:
                break;
            }
        }

        temp_vinreg[0] = power[ip].drive.vinreg_voltage;

        if (systick_timeout(&test_print_timer, 1000))
        {
            PRINT((LOG_IICM | INFO), "sc2016 vbus=%d ibus=%d ibat=%d sc201x_ibus_limit_calibrate_val=%d " 
            NEWLINE, temp_vbus[0], temp_ibus[0], temp_ibat[0], sc201x_ibus_limit_calibrate_val);
        }

        if(temp_dcdc_en[1] != temp_dcdc_en[0]) {
            temp_dcdc_en[1] = temp_dcdc_en[0];
            hal_chrg_set_param(CHRG_DCDC_EN,  temp_dcdc_en[0]);
            hal_chrg_flush_param();
            DELAY(100);
            PRINT((LOG_IICM | INFO), "CHRG_DCDC_EN: %d %d " NEWLINE, im, temp_dcdc_en[0]);
        }
        if(temp_pstop_en[1] != temp_pstop_en[0]) {
            temp_pstop_en[1] = temp_pstop_en[0];
            hal_chrg_set_param(CHRG_PSTOP, temp_pstop_en[0]);
            hal_chrg_flush_param();
            DELAY(100);
            PRINT((LOG_IICM | INFO), "CHRG_PSTOP: %d %d " NEWLINE, im, temp_pstop_en[0]);
        }
        if(temp_otg_en[1] != temp_otg_en[0]) {
            temp_otg_en[1] = temp_otg_en[0];
            hal_chrg_set_param(CHRG_OTG, temp_otg_en[0]);
            hal_chrg_flush_param();
            DELAY(100);
            PRINT((LOG_IICM | INFO), "CHRG_OTG: %d %d " NEWLINE, im, temp_otg_en[0]);
        }
        if(temp_ibus[1] != temp_ibus[0]) {
            temp_ibus[1] = temp_ibus[0];
            hal_chrg_set_ibus(temp_ibus[0]);
            DELAY(100);
            PRINT((LOG_IICM | INFO), "CHRG_temp_ibus: %d %d " NEWLINE, im, temp_ibus[0]);
        }
        if(temp_ibat[1] != temp_ibat[0]) {
            temp_ibat[1] = temp_ibat[0];
            hal_chrg_set_ibat(temp_ibat[0]);
            DELAY(100);
            PRINT((LOG_IICM | INFO), "CHRG_temp_ibat: %d %d " NEWLINE, im, temp_ibat[0]);
        }
        if(temp_vbus[1] != temp_vbus[0]) {
            temp_vbus[1] = temp_vbus[0];
            hal_chrg_set_vout(temp_vbus[0]);
            DELAY(100);
            PRINT((LOG_IICM | INFO), "CHRG_temp_vbus: %d %d " NEWLINE, im, temp_vbus[0]);
        }
        if(temp_vinreg[1] != temp_vinreg[0]) {
            temp_vinreg[1] = temp_vinreg[0];
            hal_chrg_set_vinreg(temp_vinreg[0]);
            DELAY(100);
            PRINT((LOG_IICM | INFO), "CHRG_temp_vinreg: %d %d " NEWLINE, im, temp_vinreg[0]);
        }
        break;
    default:
        break;
    }
}
#endif

#if ENABLE_DCDC_SC2016
void iicm_write_input_sc2016(uint8_t im, uint8_t ip) {
    uint16_t temp_vbus_val;
    uint16_t temp_ibus_val;
    static uint16_t temp_vbus_val2;
    static uint16_t temp_timer;
    static uint8_t temp_2017_otg_ec_state;
    temp_vbus_val = power[ip].drive.voltage_mv + power[ip].cable_curr_add_volt.val;
    temp_ibus_val = power[ip].drive.current_ma;

    if(PORT_SOURCE != power[ip].drive.role) {
        temp_vbus_val = (uint16_t)sys_bat.eoc_voltage;        
    }
    if(temp_vbus_val2 != temp_vbus_val) {
        temp_vbus_val2 = temp_vbus_val;
        temp_vbus_val = (temp_vbus_val - 3000) / 20;
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X12][1] = temp_vbus_val >> 8;
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X11][1] = temp_vbus_val & 0X00ff;
    }

    if(sys_bat.charge_trickle) {
        temp_ibus_val = 300;
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X16][1] = 0x00;
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X15][1] = 0x20;
    } else {
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X16][1] = 0x03;
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X15][1] = 0xff;
    }


    temp_ibus_val = ((uint32_t)temp_ibus_val * 88 >> 10);//除20
    // temp_ibus_val = MIN(temp_ibus_val, 0XFF);
    settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X1A][1] = temp_ibus_val >> 8;
    settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X19][1] = temp_ibus_val & 0X00ff;

    if(power[ip].drive.pstop_en && !iicm[im].read.eoc_flag) {
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X01][1] &= ~0x04;
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X10][1] &= ~0x08;
    } else {
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X01][1] |= 0x04;
        settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X10][1] |= 0x08;
    }
    if(sys_bat.Number > 1) {
        if(PORT_SOURCE == power[ip].drive.role) {
            settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X00][1] |= 0x02;//OTG
        } else {
            settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X00][1] &= ~0x02;//OTG
        }
        if(power[ip].drive.role) {
            temp_timer = 0;
            settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X00][1] |= 0x01;
        } else {
            if(systick_timeout(&temp_timer, 100)) {
                settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X00][1] &= ~0x01;
            }
        }
    } else {
        switch (temp_2017_otg_ec_state) {
        case 0:
            if(!power[ip].drive.role) {
                temp_2017_otg_ec_state = 1;
                temp_timer = 0;
            }
            break;
        case 1:
            settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X00][1] |= 0x02;//OTG
            if(systick_timeout(&temp_timer, 10)) {
                temp_2017_otg_ec_state = 2;
                settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X00][1] &= ~0x01;
            }
            break;
        case 2:
            if(power[ip].drive.role) {
                settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X00][1] |= 0x01;
                if(PORT_SOURCE == power[ip].drive.role) {
                    settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X00][1] |= 0x02;//OTG
                } else {
                    settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X00][1] &= ~0x02;//OTG
                }
            } else {
                temp_2017_otg_ec_state = 0;
            }
            break;
        default:
            break;
        }
    }
    settings_in_ram.iicm[im].reg[SC2016_ADDR_ARRAY_0X1D][1] = (((uint32_t)power[ip].drive.vinreg_voltage - 0) * 41 >> 12);///100
}

void iicm_read_input_sc2016(uint8_t im, uint8_t ip) {
    static uint8_t temp_count = 0;
    uint16_t temp_batt_full_volt;
    if(PORT_SINK != power[ip].drive.role) {
        iicm[im].read.eoc_flag = 0;
        return;
    }
    switch (iicm[im].read.state) {
        case 0:
            if (systick_timeout(&iicm[im].read.timer, 200)) {
                #ifdef SC2016
                iicm[im].read.reg_temp[0] = hal_chrg_get_st(CHRG_ST_ALL);
                iicm[im].read.eoc_flag = (((iicm[im].read.reg_temp[0] & (CHRG_ST_VBAT_VTERM | CHRG_ST_VBAT_ITERM))
                == (CHRG_ST_VBAT_VTERM | CHRG_ST_VBAT_ITERM)) ? (1) : (0));

                if(iicm[im].read.eoc_flag) {
                    temp_count ++;
                    if(temp_count > 5) {
                        temp_count = 0;
                        iicm[im].read.state = 1;
                    }
                } else {
                    temp_count = 0;
                }
                #endif
                
            }
            break;
        case 1:
            temp_batt_full_volt = (uint16_t)sys_bat.eoc_voltage;
            if (systick_state_keep(((1)
            && ((*adcval.battery_voltage + sys_bat.Number * 100) < temp_batt_full_volt)
            ), &iicm[im].read.timer, 500)) {
                iicm[im].read.state = 0;
            }
            break;
        default:
            iicm[im].read.state = 0;
            break;
    }
}

#endif

#if ENABLE_DCDC_SC8933
void iicm_write_input_sc8933(uint8_t im, uint8_t ip) {
    uint16_t temp_vbus_val;
    uint16_t temp_ibus_val;
    uint8_t temp_vbus_reg_h;
    uint8_t temp_vbus_reg_l;
    uint8_t temp_ibus_reg;

    temp_vbus_val = power[ip].drive.voltage_mv + power[ip].cable_curr_add_volt.val;
    temp_ibus_val = power[ip].drive.current_ma;

    temp_vbus_reg_h = settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X07][1];
    temp_vbus_reg_l = settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X08][1];
    if (settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X01][1] & 0x40) {
        // 外部FB
        //  temp_vbus_val = ((uint32_t)(temp_vbus_val)*51>>9); //偏电阻是10K的就用这个公式
        //  settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X03] = temp_vbus_val >> 2;
        //  settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X04] = temp_vbus_val & 0X0003;
    } else {
        // 内部FB
        temp_vbus_val = ((uint32_t)(temp_vbus_val) * 51 >> 9); // 除10
        settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X07][1] = temp_vbus_val >> 2;
        settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X08][1] = temp_vbus_val & 0X0003;
    }
    if ((temp_vbus_reg_h != settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X07][1]) ||
        (temp_vbus_reg_l != settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X08][1])) {
        iicm[im].write.reg_temp[SC8933_ADDR_ARRAY_0X09] &= ~0x01;
    }

    temp_ibus_reg = settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X06][1];
    settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X06][1] = temp_ibus_val * 41 >> 10;
    if (temp_ibus_reg != settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X06][1]) {
        iicm[im].write.reg_temp[SC8933_ADDR_ARRAY_0X09] &= ~0x02;
    }

    if (PORT_SOURCE == power[ip].drive.role) {
        settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X01][1] |= 0x01;
    } else {
        settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X01][1] &= ~0x01;
    }
    settings_in_ram.iicm[im].reg[SC8933_ADDR_ARRAY_0X02][1] |= 0x01;
}

void iicm_read_input_sc8933(uint8_t im, uint8_t ip) {}

#endif



void iicm_write_input_sel(uint8_t im, uint8_t ip) {
    switch (settings_in_ram.hardware.iicm_chip[im]) {
        case IICM_CHIP_SC8815:
#if ENABLE_DCDC_SC8815
            iicm_write_input_sc8815(im, ip);
#endif
            break;
        case IICM_CHIP_SC8911:
#if ENABLE_DCDC_SC8911
            iicm_write_input_sc8911(im, ip);
#endif
            break;
        case IICM_CHIP_SC8910:
#if ENABLE_DCDC_SC8910
            iicm_write_input_sc8910(im, ip);
#endif
            break;
        case IICM_CHIP_SC8933:
#if ENABLE_DCDC_SC8933
            iicm_write_input_sc8933(im, ip);
#endif
            break;
        case IICM_CHIP_SC2016:
#if ENABLE_DCDC_SC2016
            iicm_write_input_sc2016(im, ip);
#endif
            break; 
        case IICM_CHIP_SC8808:
#if ENABLE_DCDC_SC8808
            iicm_write_input_sc8808(im, ip);
#endif
            break; 
        default:
            break;
    }
}

void iicm_read_input_sel(uint8_t im, uint8_t ip) {
    switch (settings_in_ram.hardware.iicm_chip[im]) {
        case IICM_CHIP_SC8815:
#if ENABLE_DCDC_SC8815
            iicm_read_input_sc8815(im, ip);
#endif
            break;
        case IICM_CHIP_SC8911:
#if ENABLE_DCDC_SC8911
            iicm_read_input_sc8911(im, ip);
#endif
            break;
        case IICM_CHIP_SC8910:
#if ENABLE_DCDC_SC8910
            iicm_read_input_sc8910(im, ip);
#endif
            break;
        case IICM_CHIP_SC8933:
#if ENABLE_DCDC_SC8933
            iicm_read_input_sc8933(im, ip);
#endif
            break;
        case IICM_CHIP_SC2016:
#if ENABLE_DCDC_SC2016
            iicm_read_input_sc2016(im, ip);
#endif
            break;  
        default:
            break;
    }
}

/*
*******************************************************************************************************
函数名称：iicm_write_ctrl
函数说明：IIC写操作，如果IICM->DataWrite数组和IICMtemp->DataWrite有不同，就写它。
返回值  ：NONE
参数一  ：NONE
输入变量：
输出变量：
*********************************************************************************************************
*/
// idc是iicm的序号，ip是power的序号
void iicm_write_ctrl(uint8_t im, uint8_t ip) {
    uint8_t temp_addr;
    uint8_t temp_val;
    uint8_t temp_flag;
    uint8_t temp_data[5];
    uint8_t temp_byte_or_word = 0;
    //   if(I2CbusyState())
    //   {
    //       return;
    //   }

#if defined(SC2016) && !SC2016_REG_MODE
    if(settings_in_ram.hardware.iicm_chip[im] == IICM_CHIP_SC2016) {
        iicm_write_sc2016_via_charge_drive(im, ip);
        return;
    }
#endif
    iicm_write_input_sel(im, ip);
#if IIC_WRITE_ARRAY_EN
    if (I2CWriteArray()) {
        return;
    }
#endif // IIC_WRITE_ARRAY_EN
    if (1 == iicm[im].write.all_trig) {
        iicm[im].write.count = 0;
        iicm[im].write.all_trig = 2;
        PRINT((LOG_IICM | INFO), "iicm_write_all: %d " NEWLINE, im);
    }

    for (; iicm[im].write.count < IICM_REG_NUM; iicm[im].write.count++) {
        if ((settings_in_ram.iicm[im].reg[iicm[im].write.count][1] != iicm[im].write.reg_temp[iicm[im].write.count]) ||
            (iicm[im].write.all_trig)) {
            temp_addr = settings_in_ram.iicm[im].reg[iicm[im].write.count][0];
            if (temp_addr != 0xff) // 地址不能为0XFF，0XFF表示结束。
            {
                if (0)
                {
                }
                else if (settings_in_ram.hardware.iicm_chip[im] == IICM_CHIP_SC8911)
                {
                    temp_flag = (0) || (temp_addr == 0x05);
                    if ((temp_flag) || (temp_addr == 0x04))
                    {
                        if (temp_flag)
                        {
                            iicm[im].write.count--;
                        }
                        temp_byte_or_word = 1;
                    }else
                    {
                        temp_byte_or_word = 0;
                    }
                }
                else if (settings_in_ram.hardware.iicm_chip[im] == IICM_CHIP_SC8815)
                {
                    temp_flag = (0) || (temp_addr == 0x04);
                    if ((temp_flag) || (temp_addr == 0x03))
                    {
                        if (temp_flag)
                        {
                            iicm[im].write.count--;
                        }
                        temp_byte_or_word = 1;
                    }else
                    {
                        temp_byte_or_word = 0;
                    }
                }	
                else if (settings_in_ram.hardware.iicm_chip[im] == IICM_CHIP_SC8808)
                {
                    temp_flag = (0) || (temp_addr == 0x05);
                    if ((temp_flag) || (temp_addr == 0x04))
                    {
                        if (temp_flag)
                        {
                            iicm[im].write.count--;
                        }
                        temp_byte_or_word = 1;
                    }else
                    {
                        temp_byte_or_word = 0;
                    }
                }	
#if defined(SC2016)
                else if(settings_in_ram.hardware.iicm_chip[im] == IICM_CHIP_SC2016) {
                    temp_flag = (0)
                    ||(temp_addr == 0x12)
                    ||(temp_addr == 0x16)
                    ||(temp_addr == 0x1A);                    
                    if((0)
                    ||(temp_flag)
                    ||(temp_addr == 0x11)
                    ||(temp_addr == 0x15)
                    ||(temp_addr == 0x19)
                    ) {
                        if(temp_flag) {
                            iicm[im].write.count --;
                        }
                        temp_byte_or_word = 1;                        
                    } else {
                        temp_byte_or_word = 0;
                    }
                }
                #endif
                if (temp_byte_or_word) {
                    temp_addr = settings_in_ram.iicm[im].reg[iicm[im].write.count][0];
                    temp_data[0] = settings_in_ram.iicm[im].reg[iicm[im].write.count][1];
                    iicm[im].write.reg_temp[iicm[im].write.count] = temp_data[0];
                    iicm[im].write.count++;
                    temp_data[1] = settings_in_ram.iicm[im].reg[iicm[im].write.count][1];
                    iicm[im].write.reg_temp[iicm[im].write.count] = temp_data[1];
                    iicm_write_byte(im, settings_in_ram.iicm[im].addr, temp_addr, temp_data, 2);
                    PRINT((LOG_IICM | INFO), "iicm_write_word: %d %2X %2X %2X" NEWLINE, im, temp_addr, temp_data[0], temp_data[1]);
                    iicm[im].write.count++;
                }
                else {
                    temp_data[0] = settings_in_ram.iicm[im].reg[iicm[im].write.count][1];
                    iicm_write_byte(im, settings_in_ram.iicm[im].addr, temp_addr, temp_data, 1);
                    PRINT((LOG_IICM | INFO), "iicm_write_byte: %d %2X %2X" NEWLINE, im, temp_addr, temp_data[0]);
                    iicm[im].write.reg_temp[iicm[im].write.count] = temp_data[0];
                    iicm[im].write.count++;
                }
                break;
            } else {
                iicm[im].write.count = IICM_REG_NUM;
            }
        }
    }
    if ((iicm[im].write.count) >= IICM_REG_NUM) // look back
    {
        iicm[im].write.all_trig = 0;
        iicm[im].write.count = 0;
    }
}

void iicm_read_ctrl(uint8_t im, uint8_t ip) {
    iicm_read_input_sel(im, ip);
}

void iicm_ce_sw(uint8_t im, uint8_t en) {
    if (settings_in_ram.iicm[im].ce_pin == 0) {
    } else if (settings_in_ram.iicm[im].ce_pin < 20) {
        if (en) {
            hal_gpio_output(1 << settings_in_ram.iicm[im].ce_pin, DISABLE);
            // hal_gpio_res(1 << settings_in_ram.iicm[im].ce_pin, GPIO_RES_PD);
        } else {
            hal_gpio_output(1 << settings_in_ram.iicm[im].ce_pin, ENABLE);
            // hal_gpio_res(1 << settings_in_ram.iicm[im].ce_pin, GPIO_RES_PU);
        }
        hal_gpio_mode(1 << settings_in_ram.iicm[im].ce_pin, GPIO_MODE_OUTPUT);
    } else if (settings_in_ram.iicm[im].ce_pin == 20) {
        if (settings_in_ram.hardware.iicm_chip[im] == IICM_CHIP_SC2016) {
            // #if defined(SC2016)
            // #if SC2016_REG_MODE
            // uint8_t temp_data;
            // temp_data = (((settings_in_rom.capacity.cell_num > 1))?(0x00):(0x10))|en;
            // iicm_write_byte(im, 0x00, &temp_data, 1);
            // #else
            // hal_chrg_set_param(CHRG_ENABLE,  en);
            // hal_chrg_flush_param();
            // #endif
            // #endif
        }
    }
}

void iicm_ce_disable_all(void) {
    for (uint8_t im = 0; im < IICM_NUM; im++) {
        if ((settings_in_ram.hardware.power_type[im] >= POWER_TYPE_IICM0)
        &&(settings_in_ram.hardware.power_type[im] <= POWER_TYPE_IICM3)) {            
            iicm_ce_sw(im, DISABLE);
        }
    }
}

void iicm_pin_sel(uint8_t im, uint8_t im_pin) {
    if (1 == im_pin) {
        hal_gpio_res(GPIO4 | GPIO5, GPIO_RES_PU);
        hal_iic_m_init(0, IIC_MST, settings_in_ram.iicm[im].addr, 200000);
        hal_iic_m_select_pin(0, false);
    } else if (2 == im_pin) {
        hal_gpio_res(GPIO6 | GPIO7, GPIO_RES_PU);
        hal_iic_m_init(1, IIC_MST, settings_in_ram.iicm[im].addr, 200000);
        hal_iic_m_select_pin(1, false);
    } else if (3 == im_pin) {
    } else {
    }
}

void iicm_init(void) {
    for (uint8_t im = 0; im < IICM_NUM; im++) {
        if (settings_in_ram.hardware.iicm_chip[im]) {            
            iicm_pin_sel(im, settings_in_ram.iicm[im].pin);
            iicm_ce_sw(im, ENABLE);
            iicm[im].write.all_trig = 1;
        }
    }
}


