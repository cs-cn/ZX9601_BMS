#ifndef __USER_PWM_LED_H__
#define __USER_PWM_LED_H__

#include "public.h"

typedef enum
{
    e_led_off = 0,
    e_led_hight_light,
    e_led_low_light,
    e_led_SOS,
    e_led_flash,
}LED_STATE_E;

typedef struct
{
    LED_STATE_E led_state;
    uint8_t led_sos_state;
    uint16_t flash_timer;
    uint16_t sos_timer;
    uint8_t sos_count;
}USER_PWM_LED_S;

extern USER_PWM_LED_S user_led;

void user_pwm_init(void);
void user_pwm_led_control(void);

#endif
