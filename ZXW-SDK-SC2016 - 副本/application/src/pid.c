#include "all.h"

PID_HandleTypeDef IPID_PORT[PORT_NUM];

void PID_Var_Init(uint8_t id)
{
    IPID_PORT[id].SetValue = 3200;
    IPID_PORT[id].Pid_ExpValue = 5000;
    IPID_PORT[id].Pid_AdjValue = 0;		  	
    IPID_PORT[id].error = 0;
    IPID_PORT[id].error_last = 0;
    IPID_PORT[id].error_pre = 0;
    IPID_PORT[id].Kp = Kpi;
    IPID_PORT[id].Ki = Kii;
    IPID_PORT[id].Kd = Kdi;
    IPID_PORT[id].QL = Qli;
}

int32_t PID_ADJ(PID_HandleTypeDef *pPID_Calc)
{                    
    pPID_Calc->error = pPID_Calc->ActualValue - pPID_Calc->SetValue;
    //out=kp*(er-er_1)+ki*er+kd*(er-2er_1+er_2)
    pPID_Calc->Pid_AdjValue = pPID_Calc->Kp * (pPID_Calc->error - pPID_Calc->error_last)
                        + pPID_Calc->Ki * pPID_Calc->error
                        + pPID_Calc->Kd * (pPID_Calc->error - 2*pPID_Calc->error_last + pPID_Calc->error_pre);   //

    pPID_Calc->error_pre = pPID_Calc->error_last;
    pPID_Calc->error_last = pPID_Calc->error;
    return (pPID_Calc->Pid_AdjValue);
}

uint16_t pid_loop(uint8_t id,uint16_t IBUS_ma_set,uint16_t IBUS_ma_Actual,uint16_t VBUS_mV_target)
{
    int32_t PID_ADJ_Val = 0;
    IPID_PORT[id].ActualValue = IBUS_ma_Actual;
    IPID_PORT[id].SetValue = IBUS_ma_set;

    PID_ADJ_Val = PID_ADJ(&IPID_PORT[id])>>IPID_PORT[id].QL;

    IPID_PORT[id].Pid_ExpValue -= PID_ADJ_Val;

    //不在CC环，让它输出能快速的恢复到VBUS_mV_target
    if((IBUS_ma_Actual + 150) < IBUS_ma_set) {
        PID_ADJ_Val = IBUS_ma_set - IBUS_ma_Actual - 150;
        PID_ADJ_Val = PID_ADJ_Val<<2;
        PID_ADJ_Val = MIN(PID_ADJ_Val, 1000);
        IPID_PORT[id].Pid_ExpValue += PID_ADJ_Val;
    }

    IPID_PORT[id].Pid_ExpValue = MAX(IPID_PORT[id].Pid_ExpValue, V_Set_Min);

    IPID_PORT[id].Pid_ExpValue = MIN(IPID_PORT[id].Pid_ExpValue, VBUS_mV_target);

    return IPID_PORT[id].Pid_ExpValue;
}
