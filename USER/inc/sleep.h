#ifndef __SLEEP_H
#define __SLEEP_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
void SLEEP_Init(void);
void SLEEP_Task1ms(void);
void SLEEP_NotifyActivity(void);
uint8_t SLEEP_CanEnter(void);
void SLEEP_OnWakeup(void);
#ifdef __cplusplus
}
#endif
#endif /* __SLEEP_H */
