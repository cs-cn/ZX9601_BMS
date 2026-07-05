#ifndef __KEY_H
#define __KEY_H

#include "public.h"

#define KEY_NUM 1
#define KEY_PIN AGPIO0

typedef enum {
    KEY_NONE = 0,
    KEY_1P,
    KEY_2P,
    KEY_3P,
    KEY_4P,
    KEY_5P,
    KEY_6P,
    KEY_7P,
    KEY_8P,
    KEY_9P,
    KEY_10P,
    KEY_LONG,
    KEY_NO,
} ENUM_KEY;

typedef struct {
    uint8_t state;
    uint16_t timer;
    uint16_t timer1;
    uint16_t timer_tick;
    uint8_t press_count;
    ENUM_KEY flag;
    ENUM_KEY send_flag;
} STRUCT_KEY;
extern STRUCT_KEY key[KEY_NUM];

ENUM_KEY key_det(uint8_t ik, uint8_t key_status);
void key_module(void);
void key_init(void);
void reset_key_variables(void);

#endif
