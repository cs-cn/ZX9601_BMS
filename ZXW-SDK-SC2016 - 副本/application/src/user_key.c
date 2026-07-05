#include "all.h"

#if ENABLE_USER_KEY

STRUCT_KEY key[KEY_NUM];

#define ONE_PRESS_TIME 50
#define LONG_PRESS_TIME 1500
#define DUAL_PRESS_TIME 500

void key_init(void)
{
    hal_gpio_mode(KEY_PIN, GPIO_MODE_INPUT);
    hal_gpio_res(KEY_PIN, GPIO_RES_PU);
    hal_gpio_enable_intr(KEY_PIN, GPIO_INT_FALLING);
}

void reset_key_variables(void)
{
    uint8_t ik = 0;
    
    for (ik = 0; ik < KEY_NUM; ik++)
    {
        key[ik].state = 0;
        key[ik].timer = 0;
        key[ik].timer1 = 0;
        key[ik].timer_tick = 0;
        key[ik].press_count = 0;
        key[ik].flag = KEY_NONE;
    }
}

ENUM_KEY key_det(uint8_t ik, uint8_t key_status)
{
    switch (key[ik].state)
    {
    case 0: // 等待按键按下
        if (systick_state_keep((!key_status), &key[ik].timer, ONE_PRESS_TIME) == 1)
        {
            STATE_TRANSITION(key[ik].state,1);
            key[ik].press_count = 1;
        }
        break;
    case 1: // 按键按下，等待释放
        if (key_status)
        { // 按键释放
            key[ik].timer = 0;
            key[ik].timer1 = 0;
           STATE_TRANSITION(key[ik].state,2);
        }
        if (systick_timeout(&key[ik].timer, LONG_PRESS_TIME) == 1)
        {
            // 长按检测
            key[ik].timer = 0;
            STATE_TRANSITION(key[ik].state,3);
            PRINT((LOG_KEY | INFO), "key: %d " NEWLINE, KEY_LONG);
            return KEY_LONG;
        }
        break;
    case 2: // 按键释放，等待下一次按键或超时
        if (systick_state_keep((!key_status), &key[ik].timer1, 50) == 1)
        {
            // 检测到新的按键按下
            key[ik].press_count++;
            key[ik].timer = 0;
            key[ik].timer1 = 0;
            STATE_TRANSITION(key[ik].state,1);

            // 达到10次按键，直接返回
            if (key[ik].press_count > 10)
            {
                STATE_TRANSITION(key[ik].state,3);
                PRINT((LOG_KEY | INFO), "key: %d " NEWLINE, KEY_10P);
                return KEY_10P;
            }
        }

        if (systick_timeout(&key[ik].timer, DUAL_PRESS_TIME) == 1)
        {
            // 超时，返回当前按键次数
            key[ik].timer = 0;
            STATE_TRANSITION(key[ik].state,3);

            if (key[ik].press_count >= 1 && key[ik].press_count <= 10)
            {
                PRINT((LOG_KEY | INFO), "key: %d " NEWLINE, key[ik].press_count);
                return (ENUM_KEY)(key[ik].press_count);
            }
        }
        break;
    case 3: // 完成按键检测，等待按键稳定
        if (systick_state_keep(((1) && (key_status)), &key[ik].timer, 100))
        {
            key[ik].timer = 0;
            STATE_TRANSITION(key[ik].state,0);
            key[ik].press_count = 0;
        }
        break;
    default:
        STATE_TRANSITION(key[ik].state,0);
        key[ik].press_count = 0;
        break;
    }

    return KEY_NONE;
}


void key_module(void) {

    static uint16_t manual_shutdown_timer;

    key[0].flag = KEY_NONE;

    static uint16_t temp_timer;


    if (!systick_timeout(&temp_timer, 11))
        return;

    key[0].flag = key_det(0, hal_gpio_get_input(KEY_PIN));

    if (key[0].flag == KEY_2P)
    {
        sys_ctrt.low_current_mode ^= 1;
        sys_ctrt.low_current_mode_time = 0;
    }
    
    #if ENABLE_MANUAL_SHUTDOWN
    
    if (key[0].flag == KEY_LONG)
    {
        if(sys_ctrt.charge_port==0xff)
        {
            sys_ctrt.manual_shutdown = 1;
        }
    }

    if (sys_ctrt.manual_shutdown)
    {
        if (systick_timeout(&manual_shutdown_timer, 500))
        {
            sys_ctrt.manual_shutdown = 0;
        }
    }

    #endif
  
   
}
#endif


