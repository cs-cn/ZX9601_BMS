#ifndef __PID_H__
#define __PID_H__

#include "public.h"

#define Kpi             settings_in_rom.common.pdi_Kpi
#define Kii             settings_in_rom.common.pid_Kii
#define Kdi             settings_in_rom.common.pid_Kdi
#define Qli             settings_in_rom.common.pid_Qli
#define V_Set_Min    	3300

typedef struct {
    int32_t SetValue;       // 
    int32_t	ActualValue;    //
    int32_t Pid_AdjValue;   //
    int32_t Pid_ExpValue;   //

    int32_t error;
    int32_t error_last;
    int32_t error_pre;
    int32_t Kp;
    int32_t Ki;
    int32_t Kd;
    int8_t  QL;
}PID_HandleTypeDef;
extern PID_HandleTypeDef IPID_PORT[PORT_NUM];
extern uint16_t pid_set_volt[PORT_NUM];

void PID_Var_Init(uint8_t id);
uint16_t pid_loop(uint8_t id,uint16_t IBUS_ma_set,uint16_t IBUS_ma_Actual,uint16_t VBUS_mV_target);

#endif
