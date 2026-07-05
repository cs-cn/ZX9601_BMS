#ifndef __SYSTEM_SERVICE_MODE_H
#define __SYSTEM_SERVICE_MODE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "key.h"

void SystemServiceMode_Init(void);
void SystemServiceMode_Task1ms(void);
void SystemServiceMode_TaskComm1ms(void);
uint8_t SystemServiceMode_HandleKeyEvent(KeyEventId event_id);
uint8_t SystemServiceMode_IsProgPortActive(void);
uint8_t SystemServiceMode_IsHostCommWindowActive(void);

#ifdef __cplusplus
}
#endif

#endif /* __SYSTEM_SERVICE_MODE_H */
