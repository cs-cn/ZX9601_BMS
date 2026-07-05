/**
 * @file sleep.c
 * @brief System sleep timer and entry-condition management.
 */
#include "..\inc\main.h"
#include "..\inc\sleep.h"
#include "..\inc\disp.h"
#include "..\inc\soft_i2c_pb.h"
#include "..\inc\SC2016.h"
static uint16_t s_sleepIdleMs;
static uint8_t s_sleepReady;
void SLEEP_Init(void)
{
    s_sleepIdleMs = 0U;
    s_sleepReady = 0U;
}
void SLEEP_NotifyActivity(void)
{
    s_sleepIdleMs = 0U;
    s_sleepReady = 0U;
}
void SLEEP_Task1ms(void)
{
    if ((DISP_IsActive() != 0U) ||
        (SC2016_PowerSceneIsActive() != 0U))
    {
        SLEEP_NotifyActivity();
        return;
    }

    if ((SoftI2C_PB_IsBusy() != 0U) ||
        (SC2016_IsBusy() != 0U))
    {
        return;
    }
    if (s_sleepIdleMs < C_OT_SLEEP_MS)
    {
        s_sleepIdleMs++;
    }

    if (s_sleepIdleMs >= C_OT_SLEEP_MS)
    {
        s_sleepReady = 1U;
    }
}
uint8_t SLEEP_CanEnter(void)
{
    if (s_sleepReady == 0U)
    {
        return 0U;
    }
    if (DISP_IsActive() != 0U)
    {
        return 0U;
    }
    if (SoftI2C_PB_IsBusy() != 0U)
    {
        return 0U;
    }
    if ((SC2016_PowerSceneIsActive() != 0U) ||
        (SC2016_IsBusy() != 0U))
    {
        return 0U;
    }
    return 1U;
}
void SLEEP_OnWakeup(void)
{
    /* Timer wake keeps sleep-ready; real user activity calls SLEEP_NotifyActivity(). */
}
