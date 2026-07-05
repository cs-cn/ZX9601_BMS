#include "all.h"

#if ENABLE_USER_DISPLAY

STRUCT_DISPLAY display;

void set_pin_level(uint32_t pin, STATE status)
{
    hal_gpio_output(pin,status);
}
void set_pin_mode(uint32_t pin, GPIO_MODE mode)
{
    hal_gpio_mode(pin,mode);
}


bool display_led_style_check_capacity_ctrl(uint32_t bits, uint16_t time);
bool display_led_style_flicker_ctrl(uint32_t scan_bit0, uint32_t scan_bit1, uint16_t time, uint8_t count);
#if(FAST_MODE_EN)
void display_common_fc_flag(void);
#endif
#if(UI_MODE_LED_188)
const uint8_t display_188_0_9_code[10] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};

const uint8_t low_current_buff[8] = {BIT_OFFSET_B1, BIT_OFFSET_A2, BIT_OFFSET_A3, BIT_OFFSET_B3, BIT_OFFSET_C3,
                                     BIT_OFFSET_D3, BIT_OFFSET_D2, BIT_OFFSET_C1};

bool display_led_style_flicker_ctrl(uint32_t scan_bit0, uint32_t scan_bit1, uint16_t time, uint8_t count);
//bool display_led_style_check_capacity_ctrl(uint32_t bits, uint16_t time);
bool display_led_style_check_capacity_ctrl2(uint32_t bits, uint16_t time);

uint32_t display_188_code_num(uint8_t num);
bool filcker_part(uint8_t num, Uint_E part, uint16_t time, uint8_t count);

bool display_188_code_test(void)
{
    static uint8_t temp_num = 0;
    static uint16_t temp_timer = 0;
    if (systick_timeout(&temp_timer, 1000))
    {
        temp_num++;
        //PRINT((LOG_APP | INFO), "temp_num:%d" NEWLINE,temp_num);
        if (temp_num > 100)
        {
            temp_num = 0;
        }
    }
    display.common.scan_bit = display_188_code_num(temp_num);
    return false;
}
#elif(UI_MODE_LED_MULTIPLE)
const uint8_t led_persent[5] = {0,25,50,60,75};
bool led_filcker_part(uint8_t scan_bit, uint16_t time, uint8_t count);
#elif(UI_MODE_LED_SINGLE)
    test
#endif

void display_charge(void)
{
	#if(UI_MODE_LED_188)
    filcker_part(get_battery_capacity_percent(), ONE, 1000, 0);
	#elif(UI_MODE_LED_MULTIPLE)
    // display_led_style_flicker_ctrl(display.led.capacity_bit,display.led.capacity_bit,500,0);
    led_filcker_part(display.led.capacity_bit,500,0);
    #endif
}

void display_discharge(void)
{
    #if(UI_MODE_LED_188)
    display_led_style_check_capacity_ctrl(display_188_code_num(get_battery_capacity_percent(), 0)); // sys_ctrt.bat_ntc_temp  
    #elif(UI_MODE_LED_MULTIPLE)
    display_led_style_check_capacity_ctrl(display.led.capacity_bit, 0);
    #endif                                                                       
}

void display_low_current(void)
{
    static uint32_t bits = 0x01;
    static uint8_t count = 0;
    static uint8_t state = 0;
    static uint8_t i = 0;
    static uint8_t current_index = 0;
    static uint8_t display_state = 0;
    static uint8_t low_current_state = 0;

	#if(UI_MODE_LED_188)
    switch (low_current_state)
    {
    case 0: // 开始显示当前LED
        bits = 0x01 << low_current_buff[current_index];
        display.style.timer = 0;
        low_current_state = 1;
        break;

    case 1: // 检查是否已完成0.5秒显示
        if (display_led_style_check_capacity_ctrl2(bits, 500))
        {
            // 当前LED显示完成，准备下一个
            current_index++;
            if (current_index >= 8)
            {
                current_index = 0; // 循环显示
                low_current_state = 2;
            }
            else
            {
                low_current_state = 0; // 回到状态0显示下一个LED
            }
        }
        break;

    case 2:
        if (display_led_style_check_capacity_ctrl(display_188_code_num(get_battery_capacity_percent()), 2000))
        {
            low_current_state = 0;
        }
        break; 
    }
	#elif(UI_MODE_LED_MULTIPLE)
    if(count<display.led.capacity_num)
    {
        display.common.scan_bit = 1 << count;
    }
    else
    {
        count = 0;
    }
  #endif
}

void display_eoc(void)
{
    #if(UI_MODE_LED_188)
    display_led_style_check_capacity_ctrl(display_188_code_num(get_battery_capacity_percent()), 0);
    #endif
}

void display_lowbat(void)
{
    #if(UI_MODE_LED_188)
    filcker_part(get_battery_capacity_percent(), ONE, 1000, 30);
    #endif
}

void diplay_alarm(void)
{
    #if(UI_MODE_LED_MULTIPLE)
    display_led_style_flicker_ctrl(0,display.led.capacity_bit,500,0);
    #endif
}

void display_check(void)
{
    #if(UI_MODE_LED_188)
    display_led_style_check_capacity_ctrl(display_188_code_num(get_battery_capacity_percent()), 0);
    #elif(UI_MODE_LED_MULTIPLE)
    display_led_style_check_capacity_ctrl(display.led.capacity_bit,0);
    #endif
}

void display_common_fc_flag(void) {
    static uint16_t temp_timer = 0;
    uint8_t temp_fc_flag = 0;
    for (uint8_t id = 0; id < PORT_NUM; id++) {
        if (power[id].protocol.voltage_mv > 5000) {
            temp_fc_flag = 1;
        }
    }

    if (display.common.fc_flag) {
        if (systick_state_keep(((1)
        && (!temp_fc_flag)
        ), &temp_timer, 1000)) {
            display.common.fc_flag = 0;
        }
    } else {
        if (systick_state_keep(((1)
        && (temp_fc_flag)
        ), &temp_timer, 1000)) {
            display.common.fc_flag = 1;
        }
    }
}

void display_led_set_capacity_bit(void) {
   uint8_t temp_capacity_bit = 0;

   for (uint8_t i = 0; i < HARD_LED_NUM; i++) {
       display.led.all_bit |= (1 << i);
       if (get_battery_capacity_percent() >= led_persent[i]) {
           temp_capacity_bit |= (1 << i);
           display.led.capacity_num = i;
       }
   }
   display.led.capacity_bit = temp_capacity_bit;
   PRINT((LOG_DISPLAY | INFO), "display_led_set_capacity_bit: %x %x %d %d" NEWLINE, display.led.all_bit,
         display.led.capacity_bit, display.led.capacity_num, get_battery_capacity_percent());
}

void display_module(void)
{
    uint32_t temp_scan_bits = 0;

    static uint8_t temp_percent = 0xff;
		static uint8_t soc_percent = 0xff;
		soc_percent = get_battery_capacity_percent()/10;//获取电量百分
    if (temp_percent != soc_percent) {
        temp_percent = soc_percent;
        display_led_set_capacity_bit();
    }
		
    
    
    if (protect[0].software_flags ||
        protect[1].software_flags ||
        protect[2].software_flags ||
        sys_ctrt.charge_OTP ||
        sys_ctrt.charge_UTP ||
        sys_ctrt.discharge_OTP ||
        sys_ctrt.discharge_UTP) 
        {
            display.mode = DISPLAY_ALARM;
        }
        else if (0)//eoc
        {
            display.mode = DISPLAY_EOC;
        }
        else if (sys_ctrt.charge_port<PORT_NUM)//充电
        {
            display.mode = DISPLAY_CHARGE;
        }
        else if ((get_battery_capacity_percent() <= 5) && ((display.common.check_capacity_flag)))//放电
        {
            display.mode = DISPLAY_LOWBAT;
        }
        else if (sys_ctrt.low_current_mode)
        {
            display.mode = DISPLAY_LOW_CURRENT;
        }
        else if (display.common.check_capacity_flag)
        {
            display.mode = DISPLAY_CAPACITY;
        }
        else if (power[0].status.port_source_num)//放电
        {
            display.mode = DISPLAY_DISCHARGE;
        }
        else
        {
            display.mode = DISPLAY_NONE;
        }
        
        if (display.mode_old != display.mode)
        {
            display.timer = 0;
            display.mode_old = display.mode;
            display.style.state = 0;
            display.protect_state = 0;
            display.style.timer = 0;
            display.style.count = 0;
            display.style.array_count = 0;
            PRINT((LOG_APP | INFO), "display.mode: %d " NEWLINE, display.mode);
        }
        #if 1
        switch (display.mode)
        {
            case DISPLAY_NONE:
            display.common.scan_bit = 0x00; // display_188_code_test();//
            break;
            case DISPLAY_CHARGE:
            display_charge();
            break;
            case DISPLAY_DISCHARGE:
            display_discharge();
            break;
            case DISPLAY_LOW_CURRENT:
            display_low_current();
            break;
            case DISPLAY_EOC:
            display_eoc();
            break;
            case DISPLAY_LOWBAT:
            display_lowbat();
            break;
            case DISPLAY_ALARM:
            diplay_alarm();
            break;
            case DISPLAY_CAPACITY:
            display_check();
            break;
            default:
            display.mode = 0;
            break;
        }
        #endif

    #if(FAST_MODE_EN)
    display_common_fc_flag();
    #endif
        
    temp_scan_bits = display.common.scan_bit;
    display.common.scan_bit_drive = temp_scan_bits;//最终显示数据
    #if(UI_MODE_LED_MULTIPLE)
    if(display.common.fc_flag)
    {
        display.common.scan_bit_drive |= 0x20;
    }
    #endif
        
    if (key[0].flag == KEY_1P)
    {
        display.style.count = 0;
        if (display.mode == DISPLAY_NONE)
        {
            display.common.check_capacity_flag = 1;
        }
    }
    if (key[0].flag == KEY_2P)
    {
        if (display.mode == DISPLAY_CAPACITY)
        {
            display.common.check_capacity_flag = 0;
            display.mode = DISPLAY_NONE;
        }
    }
    
    static uint16_t temp_check_capacity_timer = 0;
    
    if (systick_state_keep(((1)
		&& (display.common.check_capacity_flag)),
	  &temp_check_capacity_timer, DISPLAY_CHECK_TIME))
    {
        display.common.check_capacity_flag = 0;
    }
}

////////////////////////////////////////////////////////////////////////////
// 下面不需要改动
////////////////////////////////////////////////////////////////////////////
#if(UI_MODE_LED_188)
/// @brief
/// @param num
/// @param part 部分：PERCENT：%、ONE：各位、TEN：十位、hunderd：百位;All:全部闪烁;想要显示的部分“|”起来
/// @param time 间隔时间
bool filcker_part(uint8_t num, Uint_E part, uint16_t time, uint8_t count)
{
    uint32_t offset_size = 0;
    if (part & PERCENT)
    {
        offset_size |= 0x01 << 17;
    }
    if (part & ONE)
    {
        offset_size |= 0x7f << 9;
    }
    if (part & TEN)
    {
        offset_size |= 0x7f << 2;
    }
    if (part & HUNDERD)
    {
        offset_size |= 0x03;
    }
    if (display_led_style_flicker_ctrl(display_188_code_num(num) & (~offset_size), display_188_code_num(num), time, count))
    {
        display.common.scan_bit = 0;
        return true;
    }
    return false;
}
#endif
/// @brief 常亮设置
/// @param bits 数字转换出的数据
/// @param time ms常亮时间。0：一直亮
/// @return
bool display_led_style_check_capacity_ctrl(uint32_t bits, uint16_t time)
{
    display.common.scan_bit = bits;
    if (time)
    {
        if (systick_timeout(&display.style.timer, time))
        {
            display.common.scan_bit = 0;
            return true;
        }
    }
    #if ENABLE_USER_WIRELESS
    user_wireless_led(&display.common.scan_bit,LED_DIS_CHG);
    #endif
    return false;
}

bool led_filcker_part(uint8_t scan_bit, uint16_t time, uint8_t count)
{
    uint32_t offset_size = 0;
    offset_size = 1 << display.led.capacity_num;
    if(display_led_style_flicker_ctrl(scan_bit & (~offset_size), scan_bit, time, count))
    {
        display.common.scan_bit = 0;
        return true;       
    }
    return false;
}

#if(UI_MODE_LED_188)
bool display_led_style_check_capacity_ctrl2(uint32_t bits, uint16_t time)
{
    display.common.scan_bit = bits | (1 << BIT_OFFSET_K2);
    if (time)
    {
        if (systick_timeout(&display.style.timer, time))
        {
            display.common.scan_bit = 0 | (1 << BIT_OFFSET_K2);
            return true;
        }
    }
    return false;
}
#endif

/// @brief 闪烁函数（两个数据来回显示）
/// @param scan_bit0 显示的第一个数据
/// @param scan_bit1 显示的第二个数据
/// @param time 间隔时间
/// @param count 闪烁次数
/// @return
bool display_led_style_flicker_ctrl(uint32_t scan_bit0, uint32_t scan_bit1, uint16_t time, uint8_t count)
{
    if ((display.style.count >= count) && (count))
    {
        display.common.scan_bit = 0;
        return true;
    }
    
    switch (display.style.state)
    {
    case 0:
        display.style.state = 1;
        display.style.count = 0;
        break;
    case 1:
        display.common.scan_bit = scan_bit0;
        if (systick_timeout(&display.style.timer, time))
        {
            display.style.state = 2;
        }
        break;
    case 2:
        display.common.scan_bit = scan_bit1;
        if (systick_timeout(&display.style.timer, time))
        {
            display.style.state = 1;
            if (count)
            {
                display.style.count++;
            }
        }
        break;
    default:
        display.style.state = 0;
        break;
    }
    return false;
}

#if(UI_MODE_LED_188)
/// @brief 数值转成掩码
/// @param num 数值
/// @return 掩码
uint32_t display_188_code_num(uint8_t num)
{
    static uint8_t temp_num = 0xff;
    static uint32_t last_result = 0;
    uint8_t temp_code;
    uint8_t temp_bai_is_not_0 = 0;
    uint32_t temp_scan_bit = 0;
    if (temp_num == num)
    {
        return last_result;
    }
    temp_num = num;
    // if(num > 100)
    // {
    //     num = 100;
    // }
    // bai
    temp_code = (num / 100) % 10;
    if (temp_code)
    {
        temp_scan_bit |= 3;
        temp_bai_is_not_0 = 1;
    }
    // shi
    temp_code = (num / 10) % 10;
    if ((temp_code) || (temp_bai_is_not_0))
    {
        temp_scan_bit |= display_188_0_9_code[temp_code] << 2;
    }
    // ge
    temp_code = num % 10;
    temp_scan_bit |= display_188_0_9_code[temp_code] << 9;

    last_result = temp_scan_bit | (1 << BIT_OFFSET_K2); // 强加%

    return temp_scan_bit;
}

void display_scan_drive_188(uint32_t led_bits)
{
    static uint8_t temp_state = 0;
    uint32_t temp_led_set0 = 0;
    uint32_t temp_led_set1 = 0;
    set_pin_mode((IO_LED0_NUM) | (IO_LED1_NUM) | (IO_LED2_NUM) | (IO_LED3_NUM) | (IO_LED4_NUM), GPIO_MODE_INPUT);
    switch (temp_state)
    {
    case 0:
        temp_led_set0 |= IO_LED0_NUM;
        if (display_arrange[0][1] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[0][1]))
            temp_led_set1 |= IO_LED1_NUM;
        if (display_arrange[0][2] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[0][2]))
            temp_led_set1 |= IO_LED2_NUM;
        if (display_arrange[0][3] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[0][3]))
            temp_led_set1 |= IO_LED3_NUM;
        if (display_arrange[0][4] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[0][4]))
            temp_led_set1 |= IO_LED4_NUM;
        temp_state++;
        break;
    case 1:
        temp_led_set0 |= IO_LED1_NUM;
        if (display_arrange[1][0] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[1][0]))
            temp_led_set1 |= IO_LED0_NUM;
        if (display_arrange[1][2] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[1][2]))
            temp_led_set1 |= IO_LED2_NUM;
        if (display_arrange[1][3] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[1][3]))
            temp_led_set1 |= IO_LED3_NUM;
        if (display_arrange[1][4] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[1][4]))
            temp_led_set1 |= IO_LED4_NUM;
        temp_state++;
        break;
    case 2:
        temp_led_set0 |= IO_LED2_NUM;
        if (display_arrange[2][0] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[2][0]))
            temp_led_set1 |= IO_LED0_NUM;
        if (display_arrange[2][1] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[2][1]))
            temp_led_set1 |= IO_LED1_NUM;
        if (display_arrange[2][3] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[2][3]))
            temp_led_set1 |= IO_LED3_NUM;
        if (display_arrange[2][4] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[2][4]))
            temp_led_set1 |= IO_LED4_NUM;
        temp_state++;
        break;
    case 3:
        temp_led_set0 |= IO_LED3_NUM;
        if (display_arrange[3][0] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[3][0]))
            temp_led_set1 |= IO_LED0_NUM;
        if (display_arrange[3][1] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[3][1]))
            temp_led_set1 |= IO_LED1_NUM;
        if (display_arrange[3][2] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[3][2]))
            temp_led_set1 |= IO_LED2_NUM;
        if (display_arrange[3][4] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[3][4]))
            temp_led_set1 |= IO_LED4_NUM;
        temp_state++;
        break;
    case 4:
        temp_led_set0 |= IO_LED4_NUM;
        if (display_arrange[4][0] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[4][0]))
            temp_led_set1 |= IO_LED0_NUM;
        if (display_arrange[4][1] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[4][1]))
            temp_led_set1 |= IO_LED1_NUM;
        if (display_arrange[4][2] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[4][2]))
            temp_led_set1 |= IO_LED2_NUM;
        if (display_arrange[4][3] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[4][3]))
            temp_led_set1 |= IO_LED3_NUM;
        temp_state = 0;
        break;
    default:
        temp_state = 0;
        break;
    }
    set_pin_level(temp_led_set0, DISABLE);
    set_pin_level(temp_led_set1, ENABLE);
    set_pin_mode(temp_led_set0 | temp_led_set1, GPIO_MODE_OUTPUT);
}
#elif(UI_MODE_LED_MULTIPLE)
void display_scan_drive_led_3_io(uint8_t led_bits) {
		#if(!UI_MODE_LED_SINGLE)
    static uint8_t temp_state = 0;
    uint32_t temp_led_set0 = 0;
    uint32_t temp_led_set1 = 0;
    uint32_t temp_io;
    temp_io = (IO_LED1_NUM) | (IO_LED2_NUM) | (IO_LED3_NUM);
    set_pin_mode(temp_io, GPIO_MODE_INPUT);
    switch (temp_state) {
        case 0:
            temp_led_set0 |= IO_LED1_NUM;
            if (display_arrange[0][0] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[0][0]))
                temp_led_set1 |= IO_LED1_NUM;
            if (display_arrange[0][1] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[0][1]))
                temp_led_set1 |= IO_LED2_NUM;
            if (display_arrange[0][2] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[0][2]))
                temp_led_set1 |= IO_LED3_NUM;
            temp_state++;
            break;
        case 1:
            temp_led_set0 |= IO_LED2_NUM;
            if (display_arrange[1][0] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[1][0]))
                temp_led_set1 |= IO_LED1_NUM;
            if (display_arrange[1][1] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[1][1]))
                temp_led_set1 |= IO_LED2_NUM;
            if (display_arrange[1][2] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[1][2]))
                temp_led_set1 |= IO_LED3_NUM;
            temp_state++;
            break;
        case 2:
            temp_led_set0 |= IO_LED3_NUM;
            if (display_arrange[2][0] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[2][0]))
                temp_led_set1 |= IO_LED1_NUM;
            if (display_arrange[2][1] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[2][1]))
                temp_led_set1 |= IO_LED2_NUM;
            if (display_arrange[2][2] != BIT_OFFSET_NONE && led_bits & (1 << display_arrange[2][2]))
                temp_led_set1 |= IO_LED3_NUM;
            temp_state = 0;
            break;
        default:
            temp_state = 0;
            break;
    }
    set_pin_level(temp_led_set0, DISABLE);
    set_pin_level(temp_led_set1, ENABLE);
    set_pin_mode(temp_led_set0 | temp_led_set1, GPIO_MODE_OUTPUT);
		#else
		uint32_t temp_led_set1 = 0;
		if(led_bits & 1 << BIT_OFFSET_LED1)
		{
			temp_led_set1 |= IO_LED1_NUM;
		}
		if(led_bits & 1 << BIT_OFFSET_LED2)
		{
			temp_led_set1 |= IO_LED2_NUM;
		}
		if(led_bits & 1 << BIT_OFFSET_LED3)
		{
			temp_led_set1 |= IO_LED3_NUM;
		}
		if(led_bits & 1 << BIT_OFFSET_LED4)
		{
			temp_led_set1 |= IO_LED4_NUM;
		}
		set_pin_level(temp_led_set1, ENABLE);
		#endif
}

#endif

extern volatile bool is_in_isr;
void display_scan_drive_irq(void)
{
    is_in_isr = true;
    #if(UI_MODE_LED_188)
    display_scan_drive_188(display.common.scan_bit_drive);
    #elif(UI_MODE_LED_MULTIPLE)
    display_scan_drive_led_3_io(display.common.scan_bit_drive);
    #endif
    is_in_isr = false;
}

void display_scan_timer_init(void)
{
    hal_timer_register_callback(TIM_ID2, display_scan_drive_irq);
    hal_timer_start(TIM_ID2, CLK_MODE_US, 3000); // 3ms
    //hal_timer_start(TIM_ID2, CLK_MODE_US, settings_in_rom.display.scan_irq_time * 100); // 4ms
}
#endif
