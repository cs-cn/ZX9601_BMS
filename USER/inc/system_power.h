#ifndef __SYSTEM_POWER_H
#define __SYSTEM_POWER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#include "disp.h"
#include "key.h"

void SystemPower_Init(void);
void SystemPower_HandleKeyEvent(KeyEventId event_id);
void SystemPower_HandleScene(DISP_PowerScene_t scene);
void SystemPower_RefreshPercent(uint8_t percent);
void SystemPower_PrepareSleep(void);
void SystemPower_OnWakeByKey(void);
void SystemPower_OnWakeByRtc(uint8_t sc2016_refresh_ok);
void SystemPower_OnProgPortEnter(void);
void SystemPower_OnProgPortExit(void);
void SystemPower_OnHostWindowExit(DISP_PowerScene_t scene);

#ifdef __cplusplus
}
#endif

#endif /* __SYSTEM_POWER_H */
