#include "all.h"

#if ENABLE_USER_PWM_LED
#define PWM_IO_H  GPIO->OUT |= GPIO0;//0x0001
#define PWM_IO_L	GPIO->OUT &= ~GPIO0;

USER_PWM_LED_S user_led = {0};

void user_pwm_led_on(void);
void user_pwm_led_off(void);
void user_pwm_led_hight_light(void);
void user_pwn_led_low_light(void);
void user_pwm_led_SOS(void);
void user_led_pwm_led_flash(void);

uint8_t timer_tick = 0;
uint8_t pwm_count = 2;

extern volatile bool is_in_isr;
void user_pwm_scan_irq(void)
{
    is_in_isr = true;
    timer_tick++;
    if(timer_tick>=pwm_count)
    {
        timer_tick = 0;
    }
    if(timer_tick<1)
    {
        PWM_IO_H;
    }
    else
    {
        PWM_IO_L;
    }
    is_in_isr = false;
}

void user_led_timer_init(void)
{
    hal_timer_register_callback(TIM_ID2, user_pwm_scan_irq);
    hal_timer_start(TIM_ID2, CLK_MODE_US, 3000); // 3msc
}

void user_pwm_init(void)
{
    hal_gpio_mode(GPIO0, GPIO_MODE_OUTPUT);
    hal_gpio_output(AGPIO3, DISABLE);
    hal_gpio_mode(AGPIO3, GPIO_MODE_OUTPUT);

    user_led_timer_init();
    // user_pwm_led_on();
}

void user_pwm_led_control(void)
{
    switch (user_led.led_state)
    {
        case e_led_off:
            if(key[1].flag == KEY_LONG)
            {
							  STATE_TRANSITION(user_led.led_state,e_led_hight_light);
//                user_led.led_state = e_led_hight_light;
                user_pwm_led_on();
                // hal_timer_start(TIM_ID2, CLK_MODE_US, 3000); // 3msc
                user_pwm_led_hight_light();
            }
            break;
            
        case e_led_hight_light:   
            if(key[1].flag == KEY_1P)
            {
							STATE_TRANSITION(user_led.led_state,e_led_low_light);
                user_led.led_state = e_led_low_light;
                user_pwn_led_low_light();
            }
            if(key[1].flag == KEY_LONG)
            {
							STATE_TRANSITION(user_led.led_state,e_led_off);
                user_led.led_state = e_led_off;
                user_pwm_led_off();
            }
            break;
            
        case e_led_low_light:   
            if(key[1].flag == KEY_1P)
            {
							STATE_TRANSITION(user_led.led_state,e_led_SOS);
//                user_led.led_state = e_led_SOS;//e_led_hight_light;//todo:亮度修改
                user_pwm_led_hight_light();
                user_pwm_led_off();
            }
            if(key[1].flag == KEY_LONG)
            {
							STATE_TRANSITION(user_led.led_state,e_led_off);
//                user_led.led_state = e_led_off;
                user_pwm_led_off();
            }
            break;
            
        case e_led_SOS:   
            user_pwm_led_SOS();
            if(key[1].flag == KEY_1P)
            {
							STATE_TRANSITION(user_led.led_state,e_led_flash);
//                user_led.led_state = e_led_flash;
                user_led.led_sos_state = 0;
                user_led.sos_count = 0;
                user_led.sos_timer = 0;
            }
            if(key[1].flag == KEY_LONG)
            {
							STATE_TRANSITION(user_led.led_state,e_led_off);
//                user_led.led_state = e_led_off;
                user_led.led_sos_state = 0;
                user_led.sos_count = 0;
                user_led.sos_timer = 0;
                user_pwm_led_off();
            }
            break;
            
        case e_led_flash:
            user_led_pwm_led_flash();
            if(key[1].flag == KEY_1P)
            {
							STATE_TRANSITION(user_led.led_state,e_led_hight_light);
//                user_led.led_state = e_led_hight_light;
                user_pwm_led_on();
                user_pwm_led_hight_light();
            }
            if(key[1].flag == KEY_LONG)
            {
							STATE_TRANSITION(user_led.led_state,e_led_off);
//                user_led.led_state = e_led_off;
                user_pwm_led_off();
            }
            break;   

        default:
            break;
    }
}

void user_led_pwm_led_flash(void)
{
    if(systick_timeout(&user_led.flash_timer,200))
    {
        hal_gpio_output_toggle(AGPIO3);
    }
}

void user_pwm_led_SOS(void)
{
    switch (user_led.led_sos_state)
    {
        case 0:
            if(systick_timeout(&user_led.sos_timer,400))
            {
                user_led.sos_count++;
                hal_gpio_output_toggle(AGPIO3);
                if(user_led.sos_count >= 6)
                {
                    user_led.sos_count = 0;
                    user_led.led_sos_state =1;
                }
            }
            break;
            
        case 1:
            if(systick_timeout(&user_led.sos_timer,1200))
            {             
                user_led.sos_count++;
                hal_gpio_output_toggle(AGPIO3);
                if(user_led.sos_count >= 6)
                {
                    user_led.sos_count = 0;
                    user_led.led_sos_state =0;
                }
            }
            break;

        default:
            user_led.led_sos_state =0;
            break;
    }
}

void user_pwm_led_on(void)
{
    hal_gpio_output(AGPIO3, ENABLE);
    // hal_timer_start(TIM_ID2, CLK_MODE_US, 3000); // 3msc
}

void user_pwm_led_off(void)
{
    hal_gpio_output(AGPIO3, DISABLE);
    // hal_timer_stop(TIM_ID2);
}

void user_pwm_led_hight_light(void)
{
    pwm_count = 2;
}

void user_pwn_led_low_light(void)
{
    pwm_count = 3;
}
#endif
