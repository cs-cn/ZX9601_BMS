#ifndef __MAIN_H
#define __MAIN_H

#include "public.h"

typedef enum
{
    STATE_INIT = 0,
    STATE_WORK,
    STATE_SLEEP,
    STATE_IDLE,
    STATE_IAP
} MAIN_STATE;

typedef struct {
    MAIN_STATE state;
    uint16_t timer;
    bool sleep;
    uint8_t state2;
    uint8_t ready_to_sleep;
    uint8_t temp_sleep_flag;
} MAIN_CTRL;

extern MAIN_CTRL mc;


void loop_iap_mode(void);
void main_loop(void);
void bsp_loop(void);

#endif
