#ifndef __PID_H
#define __PID_H

//#include "ALL.h"

///////////////////////////////////////
#define Kpv             32
#define Kiv             1
#define Kdv             0
#if TRANSSION_45W
    #define Kpi             30 //90 // 30
    #define Kii             5 //3  // 5
#elif TRANSSION_33W
    #define Kpi             30 //90 // 30
    #define Kii             5 //3  // 5
#elif TRANSSION_70W
    #define Kpi             30 //90 // 30
    #define Kii             5 //3  // 5
#endif
#define Kdi             0
#define Qli             7
#define Iout_Adc_Set    3200

typedef struct {
    int32_t SetValue;
    int32_t	ActualValue;
    int32_t Pid_Dac;
    int32_t error;
    int32_t error_last;
    int32_t error_pre;
    int32_t Kp;
    int32_t Ki;
    int32_t Kd;
    int8_t QL;
    uint8_t pid_busy;
} PID_HandleTypeDef;

void PID_Var_Init(void);
void pid_loop(void);

extern PID_HandleTypeDef IPID;
extern uint8_t pid_en;
extern uint8_t pid_en2;

#endif
