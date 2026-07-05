/**
 * @file system_power.c
 * @brief Power-state and display-scene coordination.
 */

#include "..\inc\main.h"
#include "..\inc\SC2016.h"
#include "..\inc\sleep.h"
#include "..\inc\system_alarm.h"
#include "..\inc\system_power.h"

#define SYS_POWER_ON_DISPLAY_MS      30000U

typedef enum
{
    SYS_POWER_OFF = 0U,
    SYS_POWER_ON
} SysPowerState_t;

static SysPowerState_t s_sysPowerState = SYS_POWER_OFF;
static DISP_PowerScene_t s_lastPowerScene = DISP_POWER_SCENE_IDLE;
static uint8_t s_ignoreWakeKeyShort;

static void system_power_update_pb03_by_scene(void)
{
    if ((SC2016_GetSourceMask() != 0U) || (SC2016_GetSinkMask() != 0U))
    {
        GPIO_WritePin(PB03_GPIO_PORT, PB03_GPIO_PIN, GPIO_Pin_SET);
    }
    else
    {
        GPIO_WritePin(PB03_GPIO_PORT, PB03_GPIO_PIN, GPIO_Pin_RESET);
    }
}

static void system_power_enter_on(void)
{
    DISP_PowerScene_t scene;

    s_sysPowerState = SYS_POWER_ON;
    SLEEP_NotifyActivity();

    scene = SystemAlarm_GetPowerScene();
    if ((scene == DISP_POWER_SCENE_DISCHARGE) ||
        (scene == DISP_POWER_SCENE_CHARGE) ||
        (scene == DISP_POWER_SCENE_ERROR))
    {
        s_lastPowerScene = scene;
        DISP_SetPowerScene(scene, bms.rsoc);
    }
    else
    {
        s_lastPowerScene = DISP_POWER_SCENE_IDLE;
        DISP_ShowPercentFor(bms.rsoc, SYS_POWER_ON_DISPLAY_MS);
    }
    system_power_update_pb03_by_scene();
}

static void system_power_enter_off(void)
{
    s_sysPowerState = SYS_POWER_OFF;
    DISP_Clear();
    s_lastPowerScene = DISP_POWER_SCENE_IDLE;
    GPIO_WritePin(PB03_GPIO_PORT, PB03_GPIO_PIN, GPIO_Pin_RESET);
}

static void system_power_reset_mcu(void)
{
    __disable_irq();
    __DSB();
    NVIC_SystemReset();
    while (1)
    {
    }
}

void SystemPower_Init(void)
{
    s_ignoreWakeKeyShort = 0U;
    system_power_enter_off();
}

void SystemPower_HandleKeyEvent(KeyEventId event_id)
{
    if (event_id == KEY_LONG_10S)
    {
        system_power_reset_mcu();
        return;
    }

    if (event_id != KEY_SHORT)
    {
        return;
    }

    if (s_ignoreWakeKeyShort != 0U)
    {
        s_ignoreWakeKeyShort = 0U;
        return;
    }

    if (DISP_PowerSceneIsActive() != 0U)
    {
        DISP_KeyShortTogglePercent(bms.rsoc);
    }
    else if (s_sysPowerState == SYS_POWER_OFF)
    {
        system_power_enter_on();
    }
    else
    {
        system_power_enter_off();
    }
}

void SystemPower_HandleScene(DISP_PowerScene_t scene)
{
    system_power_update_pb03_by_scene();
    if (scene == s_lastPowerScene)
    {
        return;
    }

    s_lastPowerScene = scene;
    DISP_SetPowerScene(scene, bms.rsoc);
    if (scene != DISP_POWER_SCENE_IDLE)
    {
        SLEEP_NotifyActivity();
    }
}

void SystemPower_RefreshPercent(uint8_t percent)
{
    DISP_RefreshPercent(percent);
}

void SystemPower_PrepareSleep(void)
{
    DISP_Clear();
    s_lastPowerScene = DISP_POWER_SCENE_IDLE;
    GPIO_WritePin(PB03_GPIO_PORT, PB03_GPIO_PIN, GPIO_Pin_RESET);
}

void SystemPower_OnWakeByKey(void)
{
    system_power_enter_on();
    s_ignoreWakeKeyShort = 1U;
}

void SystemPower_OnWakeByRtc(uint8_t sc2016_refresh_ok)
{
    if ((sc2016_refresh_ok != 0U) && (SC2016_PowerSceneIsActive() != 0U))
    {
        system_power_enter_on();
    }
}

void SystemPower_OnProgPortEnter(void)
{
    s_sysPowerState = SYS_POWER_ON;
    s_lastPowerScene = DISP_POWER_SCENE_IDLE;
}

void SystemPower_OnProgPortExit(void)
{
    DISP_Clear();
    s_lastPowerScene = DISP_POWER_SCENE_IDLE;
}

void SystemPower_OnHostWindowExit(DISP_PowerScene_t scene)
{
    if ((scene == DISP_POWER_SCENE_DISCHARGE) ||
        (scene == DISP_POWER_SCENE_CHARGE) ||
        (scene == DISP_POWER_SCENE_ERROR))
    {
        s_lastPowerScene = scene;
        DISP_SetPowerScene(scene, bms.rsoc);
    }
    else
    {
        DISP_Clear();
        s_lastPowerScene = DISP_POWER_SCENE_IDLE;
    }
}
