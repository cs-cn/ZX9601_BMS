/**
 * @file main.c
 */
#include "..\inc\main.h"
#include "..\inc\SC2016.h"
#include "..\inc\sleep.h"
#include "..\inc\system_alarm.h"
#include "..\inc\system_power.h"
#include "..\inc\system_service_mode.h"
#include "cw32l010_btim.h"

volatile uint8_t systick_1ms;
volatile uint8_t gWakeUp_by_Key;
volatile uint8_t gWakeUp_by_RTC;

#define BMS_BOOT_READY_DELAY_MS 300U
#define BMS_BOOT_RSOC_RETRY_COUNT 10U
#define BMS_BOOT_RSOC_RETRY_DELAY_MS 20U
static void app_init(void);
static void app_task_1ms(void);
static void app_handle_key_event(KeyEventId event_id);
static void app_handle_rsoc_change(uint8_t *last_rsoc);
static void app_handle_sleep_entry(void);

static void app_init(void)
{
    uint8_t retry;

    sub_mcu_config();
    BMS_Init();
    SC2016_Init();
    SystemAlarm_Init();
    SystemServiceMode_Init();

    SysTickDelay(BMS_BOOT_READY_DELAY_MS);
    for (retry = 0U; retry < BMS_BOOT_RSOC_RETRY_COUNT; retry++)
    {
        if (BMS_ReadRsoc() != 0U)
        {
            break;
        }
        SysTickDelay(BMS_BOOT_RSOC_RETRY_DELAY_MS);
    }

#if ENABLE_USB6270
    USB6270_Init();
#endif
    KEY_Init();
    SLEEP_Init();
    SystemPower_Init();
}

static void app_task_1ms(void)
{
    if (systick_1ms == 0U)
    {
        return;
    }

    systick_1ms = 0U;
    KEY_Task1ms();
    DISP_Task1ms();
    SystemServiceMode_Task1ms();

    if (SystemServiceMode_IsProgPortActive() == 0U)
    {
        BMS_8570_TASK();
        SC2016_Task1ms();
        SystemPower_HandleScene(SystemAlarm_GetPowerScene());
        SLEEP_Task1ms();
        SystemServiceMode_TaskComm1ms();
    }

    app_handle_key_event(KEY_GetEvent().id);
}

static void app_handle_key_event(KeyEventId event_id)
{
    if (event_id == KEY_EVENT_NONE)
    {
        return;
    }
    SLEEP_NotifyActivity();

    if (event_id == KEY_LONG_10S)
    {
        SystemPower_HandleKeyEvent(event_id);
        return;
    }

    if (SystemServiceMode_HandleKeyEvent(event_id) != 0U)
    {
        return;
    }

    SystemPower_HandleKeyEvent(event_id);
}

static void app_handle_rsoc_change(uint8_t *last_rsoc)
{
    if (*last_rsoc == bms.rsoc)
    {
        return;
    }

    *last_rsoc = bms.rsoc;
    if (SystemServiceMode_IsProgPortActive() == 0U)
    {
        SystemPower_RefreshPercent(*last_rsoc);
    }
}

static void app_handle_sleep_entry(void)
{
    uint8_t sc2016_refresh_ok;

    if ((SLEEP_CanEnter() == 0U) ||
        (SystemServiceMode_IsProgPortActive() != 0U) ||
        (SystemServiceMode_IsHostCommWindowActive() != 0U))
    {
        return;
    }

    SystemPower_PrepareSleep();
    gWakeUp_by_Key = 0U;
    gWakeUp_by_RTC = 0U;

    sub_mcu_restart_rtc_wakeup();
    BTIM_ITConfig(CW_BTIM1, BTIM_IT_UPDATE, DISABLE);
    SuspendTick();
    sub_mcu_before_sleep();
    sub_mcu_sleep();
    sub_mcu_after_wakeup();
    ResumeTick();
    BTIM_ClearITPendingBit(CW_BTIM1, BTIM_IT_UPDATE);
    NVIC_ClearPendingIRQ(BTIM1_IRQn);
    BTIM_ITConfig(CW_BTIM1, BTIM_IT_UPDATE, ENABLE);
    SLEEP_OnWakeup();

    if (gWakeUp_by_Key != 0U)
    {
        gWakeUp_by_Key = 0U;
        SystemPower_OnWakeByKey();
    }
    else if (gWakeUp_by_RTC != 0U)
    {
        gWakeUp_by_RTC = 0U;
        sc2016_refresh_ok = SC2016_RefreshNow();
        SystemPower_OnWakeByRtc(sc2016_refresh_ok);
    }
}

int32_t main(void)
{
    uint8_t lastRsoc = 0xFFU;

    app_init();
    lastRsoc = bms.rsoc;

    while (1)
    {
        //app_task_1ms();
        app_handle_rsoc_change(&lastRsoc);
        app_handle_sleep_entry();
        IWDT_Refresh();
    }
}
