/**
 * @file system_service_mode.c
 * @brief Test/service-mode state and timing helpers.
 */

#include "..\inc\main.h"
#include "..\inc\SC2016.h"
#include "..\inc\sleep.h"
#include "..\inc\system_service_mode.h"
#include "..\inc\system_alarm.h"
#include "..\inc\system_power.h"

#if PROG_PORT_TEST_MODE
static uint8_t s_progPortActive;
static uint16_t s_progPortActiveMs;
static uint16_t s_progPortBlinkMs;
static uint8_t s_progPortBlinkOn;

static void service_mode_prog_port_show188(void)
{
    Scan_data[0] = 0x7FU;
    Scan_data[1] = 0x7FU;
    Scan_data[2] = 0x03U;
    Scan_data[3] = 0x00U;
}

static void service_mode_prog_port_clear(void)
{
    Scan_data[0] = 0x00U;
    Scan_data[1] = 0x00U;
    Scan_data[2] = 0x00U;
    Scan_data[3] = 0x00U;
}

static void service_mode_prog_port_exit(void)
{
    s_progPortActive = 0U;
    s_progPortActiveMs = 0U;
    s_progPortBlinkMs = 0U;
    s_progPortBlinkOn = 0U;
    SystemPower_OnProgPortExit();
    sub_mcu_restore_hard_i2c();
}

static void service_mode_prog_port_enter(void)
{
    s_progPortActive = 1U;
    s_progPortActiveMs = PROG_PORT_ACTIVE_MS;
    s_progPortBlinkMs = 0U;
    s_progPortBlinkOn = 1U;
    SystemPower_OnProgPortEnter();
    sub_mcu_release_hard_i2c_to_swd();
    service_mode_prog_port_show188();
    SLEEP_NotifyActivity();
}

static void service_mode_prog_port_task1ms(void)
{
    if (s_progPortActive == 0U)
    {
        return;
    }

    if (s_progPortActiveMs != 0U)
    {
        s_progPortActiveMs--;
    }

    if (s_progPortActiveMs == 0U)
    {
        service_mode_prog_port_exit();
        return;
    }

    if (s_progPortBlinkMs < (uint16_t)(PROG_PORT_BLINK_MS / 2U))
    {
        s_progPortBlinkMs++;
    }
    else
    {
        s_progPortBlinkMs = 0U;
        s_progPortBlinkOn = (s_progPortBlinkOn == 0U) ? 1U : 0U;
    }

    if (s_progPortBlinkOn != 0U)
    {
        service_mode_prog_port_show188();
    }
    else
    {
        service_mode_prog_port_clear();
    }
}
#endif

#if HOST_COMM_WINDOW_TEST_MODE
static uint8_t s_hostCommWindowActive;
static uint16_t s_hostCommIdleMs;
static uint16_t s_hostCommUsbMs;

static void service_mode_host_window_exit(void)
{
    s_hostCommWindowActive = 0U;
    s_hostCommIdleMs = 0U;
    s_hostCommUsbMs = 0U;
    PB04_SETLOW();
    PB02_SETHIGH();
    SystemPower_OnHostWindowExit(SystemAlarm_GetPowerScene());
}

static void service_mode_host_window_enter(void)
{
    s_hostCommWindowActive = 1U;
    s_hostCommIdleMs = 0U;
    s_hostCommUsbMs = HOST_COMM_USB_OFFSET_MS;
    PB04_SETHIGH();
    PB02_SETLOW();
    SLEEP_NotifyActivity();
}

static void service_mode_usb6270_scheduled_task1ms(void)
{
#if ENABLE_USB6270
    if (s_hostCommWindowActive == 0U)
    {
        return;
    }

    if (s_hostCommUsbMs == 0U)
    {
        s_hostCommUsbMs = HOST_COMM_USB_PERIOD_MS;
        USB6270_Task1ms();
    }
    else
    {
        s_hostCommUsbMs--;
    }
#endif
}

static void service_mode_host_window_task1ms(void)
{
    uint8_t active = 0U;

    if (s_hostCommWindowActive == 0U)
    {
        return;
    }

#if ENABLE_USB6270
    if (USB6270_HasHostRequest() != 0U)
    {
        active = 1U;
    }
#endif
    if ((SC2016_GetSourceMask() != 0U) || (SC2016_GetSinkMask() != 0U))
    {
        active = 1U;
    }

    if (active != 0U)
    {
        s_hostCommIdleMs = 0U;
        SLEEP_NotifyActivity();
        return;
    }

    if (s_hostCommIdleMs < HOST_COMM_IDLE_TIMEOUT_MS)
    {
        s_hostCommIdleMs++;
    }
    if (s_hostCommIdleMs >= HOST_COMM_IDLE_TIMEOUT_MS)
    {
        service_mode_host_window_exit();
    }
}
#endif

void SystemServiceMode_Init(void)
{
#if PROG_PORT_TEST_MODE
    s_progPortActive = 0U;
    s_progPortActiveMs = 0U;
    s_progPortBlinkMs = 0U;
    s_progPortBlinkOn = 0U;
#endif
#if HOST_COMM_WINDOW_TEST_MODE
    s_hostCommWindowActive = 0U;
    s_hostCommIdleMs = 0U;
    s_hostCommUsbMs = 0U;
#endif
}

void SystemServiceMode_Task1ms(void)
{
#if PROG_PORT_TEST_MODE
    service_mode_prog_port_task1ms();
#endif
}

void SystemServiceMode_TaskComm1ms(void)
{
#if HOST_COMM_WINDOW_TEST_MODE
    service_mode_usb6270_scheduled_task1ms();
    service_mode_host_window_task1ms();
#elif ENABLE_USB6270
    USB6270_Task1ms();
#endif
}

uint8_t SystemServiceMode_HandleKeyEvent(KeyEventId event_id)
{
#if PROG_PORT_TEST_MODE
    if (s_progPortActive != 0U)
    {
        return 1U;
    }

    if (event_id == KEY_PROG_PORT_LONG_5S)
    {
#if HOST_COMM_WINDOW_TEST_MODE
        service_mode_host_window_exit();
#endif
        service_mode_prog_port_enter();
        return 1U;
    }
#endif

#if HOST_COMM_WINDOW_TEST_MODE
    if (event_id == KEY_PROG_PORT_4CLICK)
    {
        service_mode_host_window_enter();
        return 1U;
    }
#endif

    return 0U;
}

uint8_t SystemServiceMode_IsProgPortActive(void)
{
#if PROG_PORT_TEST_MODE
    return s_progPortActive;
#else
    return 0U;
#endif
}

uint8_t SystemServiceMode_IsHostCommWindowActive(void)
{
#if HOST_COMM_WINDOW_TEST_MODE
    return s_hostCommWindowActive;
#else
    return 0U;
#endif
}
