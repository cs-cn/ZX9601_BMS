#include "all.h"

STRUCT_ADCVAL adcval;
STRUCT_PROGRAM program;

void public_limit_max_min_val(uint16_t *val, uint16_t max, uint16_t min)
{
    if (*val > max)
    {
        *val = max;
    }
    if (*val < min)
    {
        *val = min;
    }
}

void protocol_power_swap_ctrl(uint8_t id)
{
    if ((1)
        // &&(key[0].flag == settings_in_ram.pd.ch[id].power_swap_key_type)
        && (settings_in_ram.hardware.port_type[id] == PORT_TYPE_TYPEC) && (port[id].out.role))
    {
        if (port[id].out.role == PORT_SOURCE)
        {
        }
        if (port[id].out.role == PORT_SINK)
        {
        }
    }
}

void hal_gpio_output_toggle_count(uint32_t pin, uint8_t count)
{
    __disable_irq();
    for (uint8_t i = 0; i < count; i++)
    {
        hal_gpio_output_toggle(pin);
    }
    __enable_irq();
}

void function_loop(void (*p_func)(uint8_t), uint8_t count, uint8_t *en)
{
    for (uint8_t i = 0; i < count; i++)
    {
        if (*en++)
        {
            p_func(i);
        }
    }
}

void smooth_unit(uint16_t var_real, uint16_t *var_smooth, uint8_t base)
{
    if (var_real == *var_smooth)
    {
        return; // 已经相等，直接返回
    }

    uint16_t diff;

    if (var_real < *var_smooth)
    {
        // 计算差值
        diff = *var_smooth - var_real;

        // 计算调整量，确保至少为1
        uint16_t adjustment = (diff >> base);
        if (adjustment == 0)
        {
            adjustment = 1;
        }

        // 防止下溢
        if (diff <= adjustment)
        {
            *var_smooth = var_real;
        }
        else
        {
            *var_smooth -= adjustment;
        }
    }
    else
    {
        // var_real > *var_smooth
        diff = var_real - *var_smooth;

        // 计算调整量，确保至少为1
        uint16_t adjustment = (diff >> base);
        if (adjustment == 0)
        {
            adjustment = 1;
        }

        // 防止上溢
        if (UINT16_MAX - *var_smooth < adjustment)
        {
            *var_smooth = var_real; // 防止溢出
        }
        else if (*var_smooth + adjustment > var_real)
        {
            *var_smooth = var_real; // 防止超过目标值
        }
        else
        {
            *var_smooth += adjustment;
        }
    }
}

/**
 * @brief
 *
 * @param p
 * @param ms
 * @return true
 * @return false
 */
bool systick_timeout_32(uint32_t *p, uint32_t ms)
{
    if (*p == 0)
    {
        *p = systick_1ms;
    }

    if ((uint16_t)(systick_1ms - *p) >= ms)
    {
        *p = 0;
        return true;
    }

    return false;
}

/**
 * @brief Debounce state change at a fixed time
 *
 * @param state the current state
 * @param pc    state timer pointer
 * @param ms    debounce time
 * @return true   state keep unchanged for debounce time
 * @return false  state not true, or changed in debounce time
 */
bool systick_state_keep_32(uint8_t state, uint32_t *pc, uint32_t ms)
{
    if (state)
    {
        if (systick_timeout_32(pc, ms))
        {
            *pc = 0;
            return true;
        }
    }
    else
    {
        *pc = 0;
    }

    return false;
}

bool systick_delay(uint16_t ms)
{
    static uint16_t temp_timer;
    temp_timer = 0;
    while (!systick_timeout(&temp_timer, ms))
    {
        return false;
    }
    return true;
}


uint32_t systick_get_count(void)
{
    return systick_1ms;
}

void fb_dcdc_en(uint8_t i, uint8_t en)
{
    if (settings_in_rom.common.fb_dcdc_en[i] & 0x80)
    {
        uint8_t temp_gpio = settings_in_rom.common.fb_dcdc_en[i] & ~0X80;
        hal_gpio_output((1 << temp_gpio), en);
        hal_gpio_mode((1 << temp_gpio), GPIO_MODE_OUTPUT);
    }
}

void chip_hardware_init(void)
{
#if defined(SC2006)
    for (uint8_t i = 0; i < 2; i++)
    {
        if (settings_in_rom.common.fb_default_volt[i])
        {
            hal_fb_init(i, settings_in_rom.common.fb_default_volt[i] * 100, settings_in_rom.common.fb_step_mv[i]);
            PID_Var_Init(i);
            fb_dcdc_en(i, ENABLE);
        }
    }
    hal_protect_oth_sel(VBUS_OVP_DG_40us, settings_in_rom.other.vbus_sns_div); // vbus的分压比例，做28V时配
#endif
#if defined(SC2016)
    for (uint8_t id = 0; id < PORT_NUM; id++) {
        adcval.port[id].imon_ma_offset = *(uint8_t *)(0x20001F7C + 4 + id);//ADC_REF_2p253v
        // adcval.port[id].imon_ma_offset = *(uint8_t *)(0x20001F7C + 8 + id);//ADC_REF_1p024v
    }
    //这个imon_ma_offset需要加入bootloader才能读出来，不然读出来的会是没有意义的。
    for (uint8_t i = 0; i < 12; i++) {
        PRINT((LOG_APP | INFO), "offset%d: %d " NEWLINE,i, *(uint8_t *)(0x20001F7C + 0 + i));
    }
    hal_protect_vbat_scp(ENABLE);//多串应该小于3V才会有涓流，不然小于3A的充电电流很大。
#endif
    
    #if ENABLE_SOFT_PROJECT
    protect_hardware_init();
    #endif
    
    // uint8_t tempx = 0x30;
    // hal_adie_set_regmap_data((uint8_t *)0X00000291, &tempx, 1);//VBUS_SCP DEGLITCH 0: 10us, 1: 1ms
}




#if defined(SC2006)
uint16_t adc_sample_result_calc_app(uint8_t ch, uint16_t code) {
    uint16_t result = 0;
    uint8_t id;
    switch (ch) {
        case ADC_VBAT:
        case ADC_VCSP1:
        case ADC_VCSP2:
        case ADC_VMONA:
        case ADC_VMONB:
        case ADC_VMONC:
        case ADC_AVDD:
            if (settings_in_rom.other.vbus_sns_div) {
                result = code * 16;
            } else {
                result = code * RATIO_ADC_TO_VOLTAGE;
            }
            
            break;
        case ADC_CSNS1:
        case ADC_CSNS2:
            id = ch - ADC_CSNS1;
            result = code * RATIO_ADC_TO_CURRENT;
            if(port[id].out.gate) {
                if(result > adcval.port[id].imon_ma_offset){
                    result -= adcval.port[id].imon_ma_offset;
                } else {
                    result = 0;
                }
            }
            break;

        case ADC_CC1A:
        case ADC_CC2A:
        case ADC_CC1B:
        case ADC_CC2B:
        case ADC_CC1C:
        case ADC_CC2C:
        case ADC_DPA:
        case ADC_DMA:
        case ADC_DPB:
        case ADC_DMB:
        case ADC_DPC:
        case ADC_DMC:
            result = (code * 141) >> 6; // 1/2
            break;

        case ADC_AD1:
        case ADC_AD2:
        case ADC_AD3:
        case ADC_AD4:
        case ADC_AD5:
        case ADC_AD6:        
        case ADC_TJ:
            result = code;
            break;

        case ADC_LCSNS1:
            
            if((sys_ctrt.lsnss_selector_time > 5) && (sys_ctrt.lsnss_selector_time <= 22))
            {
                result = ((uint32_t)code * 21) >> 3;
                
                if(port[3].out.gate) 
                {
                    if(result > adcval.port[3].imon_ma_offset)
                    {
                        result -= adcval.port[3].imon_ma_offset;
                    } 
                    else 
                    {
                        result = 0;
                    }
                }
                
            }
            else
            {
                result = *user_ports[3].actual_current_ma;
            }
            break;
        
        case ADC_LCSNS2:
            
            if((sys_ctrt.lsnss_selector_time > 30) && (sys_ctrt.lsnss_selector_time <= 48))
            {
                result = ((uint32_t)code * 21) >> 3;
                
                if(port[2].out.gate) 
                {
                    if(result > adcval.port[2].imon_ma_offset)
                    {
                        result -= adcval.port[2].imon_ma_offset;
                    } 
                    else 
                    {
                        result = 0;
                    }
                }
            }
            else
            {
                result = *user_ports[2].actual_current_ma;
            }
            break;
        default:
            break;
    }

    return result;
}
#endif

/*
2016 2017 0点电流校正
单口输出电流采用采样电阻的电流值，这个电流就是准的了。
双口输出时使用mos的采到的电流值。
mos电流需要减去一个offset才会是准的，这个offset会包含3种因素的offset。
1、info区offset：配合bootloader可以读到出厂自校正的offset。
2、固定offset，空载输出读到真实的adc减去info区offset还是会有一定的偏差，这个偏差为固定offset。
固定offset是怎么确认的？就是空载输出读到真实的adc减去info区offset
3、带载offset：双口输出时一个是带载2A，一个空载，这时IBUS上有2A的电流，
影响大概是2000ma/250的影响offset，所以把它也加入到offset，这时的轻载电流才准。
*/

#if defined(SC2016)
uint16_t adc_sample_result_calc_app(uint8_t ch, uint16_t code) {
    uint16_t result = 0;
    uint16_t temp_para;
    uint8_t id;
    uint16_t temp_all_offset;

    switch (ch) {
        case ADC_VBAT:
        case ADC_VPWR:
        case ADC_VMONA:
        case ADC_VMONB:
        case ADC_VMONC:
        case ADC_VMOND:
        case ADC_AVDD:
            result = code * RATIO_ADC_TO_VOLTAGE;
            break;
        case ADC_IBAT:
        case ADC_IBUS:
            result = code * RATIO_ADC_TO_CURRENT;
            break;
        case ADC_IMONA:
        case ADC_IMONB:
        case ADC_IMONC:
        case ADC_IMOND:
            id = ch - ADC_IMONA;
            if(settings_in_ram.config_header.chip_id == 0x2017) {
                uint8_t mos_curr_fix_offset[4] = {28, 26, 3, 3};
                temp_all_offset = adcval.port[id].imon_ma_offset + mos_curr_fix_offset[id] + (adc_ctrl.value[ADC_IBUS]>>8);
            } else {
                uint8_t mos_curr_fix_offset[4] = {7, 14, 5, 2};
                temp_all_offset = adcval.port[id].imon_ma_offset + mos_curr_fix_offset[id];
            }
            if(adcval.port[id].imon_ma_offset) {
                if (code > temp_all_offset) {
                    result = (uint32_t)(code - temp_all_offset) * settings_in_ram.hardware.port_ibus_res[id] >> 5;
                } else {
                    result = 0;
                }
            } else {
                result = code;
            }
            break;
        case ADC_CC1A:
        case ADC_CC2A:
        case ADC_CC1B:
        case ADC_CC2B:
        case ADC_DPA:
        case ADC_DMA:
        case ADC_DPB:
        case ADC_DMB:
        case ADC_DPC:
        case ADC_DMC:
        case ADC_DPD:
        case ADC_DMD:
            result = (code * 141) >> 6; // 1/2
            break;
        case ADC_AD1:
        case ADC_AD2:
        case ADC_AD3:
        case ADC_AD4:
        case ADC_TJ:
            result = code;
            break;

        default:
            break;
    }

    return result;
}
#endif

extern int16_t sc201x_ibus_limit_calibrate_val;
//2016 2017有IBUS偏差可以在这里做校正。
void sc201x_ibus_limit_calibrate(void) 
{
    static uint8_t temp_state = 0;
    static uint16_t temp_timer = 0;
    static int16_t temp_ibus_limit_calibrate_val = 0;
    uint8_t temp_sink_calibrate_condition;
    uint8_t temp_source_calibrate_condition;
    switch (temp_state)
    {
    case 0:
        if(0){//检查FLASH里的值，是否校正过。
            temp_state = 10;
            sc201x_ibus_limit_calibrate_val = 0;//取FLASH里已校准过的值。
        } else {
            temp_state = 1;
        }
        break;
    case 1:
        if(temp_ibus_limit_calibrate_val < (power[0].drive.current_ma - adc_ctrl.value[ADC_IBUS])) {
            temp_ibus_limit_calibrate_val ++;
            if(temp_ibus_limit_calibrate_val > 500) {
                temp_ibus_limit_calibrate_val = 500;
            }
        } else {
            temp_ibus_limit_calibrate_val --;
            if(temp_ibus_limit_calibrate_val < -500) {
                temp_ibus_limit_calibrate_val = -500;
            }
        }

        temp_source_calibrate_condition = (power[0].drive.role == PORT_SOURCE)
        && ((*adcval.port[0].vpwr_mv + 500) < power[0].drive.voltage_mv);

        temp_sink_calibrate_condition = (power[0].drive.role == PORT_SINK)
        && (*adcval.battery_voltage > (3300))
        &&(*adcval.battery_voltage < (4000));

        if((power[0].drive.pstop_en) && (temp_source_calibrate_condition || temp_sink_calibrate_condition)) {
            if(systick_timeout(&temp_timer, 3000)) {
                sc201x_ibus_limit_calibrate_val = temp_ibus_limit_calibrate_val;
                //校准完就存在FLASH里。
                temp_state = 10;
            }
        } else {
            temp_timer = 0;
            temp_ibus_limit_calibrate_val = 0;
        }
        if (systick_state_keep(((1)
        && (power[0].drive.pstop_en) 
        && (temp_source_calibrate_condition || temp_sink_calibrate_condition)
        ), &temp_timer, 3000)) {
            temp_state = 10;
        }
        break;
    case 10:
        //已校准，可做特殊灯显来标识。
        //或检查校正值是否OK，电流精度不满足，可以跳回case 1
        temp_state = 11;
        break;
    case 11:
        break;
    default:
        break;
    }
}
#if defined(SC2016)
uint8_t mos_get_offset(void) {
    static uint8_t temp_id = 0;
    static uint8_t temp_state = 0;
    static uint16_t temp_timer = 0;
    // static uint16_t temp_timer2 = 0;
    //static uint16_t *temp_adc[4] = 0;
    hal_adc_update();
    switch (temp_state) {
    case 0:
        hal_charge_write_byte(0x01, 0x04);
        if(sys_bat.Number > 1) {
            hal_charge_write_byte(0x00, 0x03);
        } else {
            hal_charge_write_byte(0x00, 0x13);
        }            
        hal_charge_write_byte(0x02, 0x03);
        hal_charge_write_byte(0x03, 0x00);
        hal_charge_write_byte(0x04, 0x7f);
        hal_charge_write_byte(0x05, 0xF0);
        hal_charge_write_byte(0x11, 0x64);//0X64
        hal_charge_write_byte(0x12, 0x00);
        hal_charge_write_byte(0x19, 0x50);
        hal_charge_write_byte(0x1A, 0x00);
        hal_charge_write_byte(0x01, 0x00);      
        temp_id = 0;
        temp_state = 1;
        break;
    case 1:
        if(temp_id >= 4) {
            temp_state = 3;
        } else {
            if(settings_in_ram.hardware.port_type[temp_id]) {
                hal_analog_ndrv_conf(temp_id, ENABLE, DISABLE);
                hal_analog_ndrv_en(temp_id, true);
                temp_timer = 0;
                temp_state = 2;
            } else {
                temp_id ++;
            }
        }
        break;
    case 2:
        if (systick_state_keep(((1)
        && (adc_ctrl.value[ADC_VPWR] > 3500)
        &&(*adcval.port[temp_id].vmon_mv > 3500)
        ), &temp_timer, 10)) {
            adcval.port[temp_id].imon_ma_offset = adc_ctrl.value[ADC_IMONA + temp_id];
            PRINT((LOG_APP | INFO), "mos_get_offset: %d %d " NEWLINE, temp_id, adcval.port[temp_id].imon_ma_offset);            
            hal_analog_ndrv_conf(temp_id, DISABLE, ENABLE);
            hal_analog_ndrv_en(temp_id, FALSE);
            temp_state = 1;
            temp_id ++;
        }
        break;
    case 3:
        hal_charge_write_byte(0x01, 0x04);
        return true;
    default:
        break;
    }
	return false;
}
#endif



void reg_safe_ctrl(void)
{
    static uint16_t temp_timer = 0;
    if (systick_timeout(&temp_timer, 2000))
    {
        hal_analog_reg_safe_moniter();
    }
}

void adc_loop_ctrl(void) {
    static uint8_t temp_count = 0;
    adcval.update_finished = 0;
    for (uint8_t i = 0; (i < settings_in_rom.common.adc_duty_time) || (0 == settings_in_rom.common.adc_duty_time); i++) {
        hal_adc_update();
        temp_count ++;
        if(temp_count >= 8) {//8次hal_adc_update才是把所有的ADC通道读完。
            temp_count = 0;
            adcval.update_finished = 1;
        }
    }
}

