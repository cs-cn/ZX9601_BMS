#ifndef __SYSTEM_ALARM_H
#define __SYSTEM_ALARM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "disp.h"

void SystemAlarm_Init(void);
DISP_PowerScene_t SystemAlarm_GetPowerScene(void);

#ifdef __cplusplus
}
#endif

#endif /* __SYSTEM_ALARM_H */
