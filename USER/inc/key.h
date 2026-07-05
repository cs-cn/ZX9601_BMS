#ifndef __KEY_H
#define __KEY_H

#include <stdint.h>

typedef enum
{
    KEY_EVENT_NONE = 0U,
    KEY_SHORT,
    KEY_LONG_10S,
    KEY_PROG_PORT_LONG_5S,
    KEY_PROG_PORT_4CLICK
} KeyEventId;

typedef struct
{
    KeyEventId id;
} KeyEvent;

void KEY_Init(void);
void KEY_Task1ms(void);
KeyEvent KEY_GetEvent(void);

extern volatile uint8_t gKeyDbgRawPressed;
extern volatile uint8_t gKeyDbgStablePressed;
extern volatile uint8_t gKeyDbgState;
extern volatile uint8_t gKeyDbgDebounceCount;
extern volatile uint8_t gKeyDbgPressSamples;
extern volatile uint8_t gKeyDbgReleaseSamples;
extern volatile uint8_t gKeyDbgTickDivider;
extern volatile uint8_t gKeyDbgLastEvent;

#endif
