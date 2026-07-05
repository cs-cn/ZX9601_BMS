/**
 * @file system_alarm.c
 * @brief Alarm evaluation and power-scene mapping.
 */

#include "..\inc\main.h"
#include "..\inc\SC2016.h"
#include "..\inc\system_alarm.h"

#define SC2016_ERROR_OCP_MASK       0x01U
#define SC2016_ERROR_FULL_BAT_MASK  0x10U
#define SC2016_ERROR_LOW_BAT_MASK   0x20U

#define BMS_SAFETY_ALERT_E1_MASK    0x00000003UL
#define BMS_PF_ALERT_E1_MASK        0x00000003UL

#define TEMP_ALARM_CONFIRM_COUNT    2U
#define TEMP_CHARGE_HIGH_TRIGGER    580
#define TEMP_CHARGE_LOW_TRIGGER     20
#define TEMP_CHARGE_HIGH_RECOVER    570
#define TEMP_CHARGE_LOW_RECOVER     30
#define TEMP_DISCHARGE_HIGH_TRIGGER 680
#define TEMP_DISCHARGE_LOW_TRIGGER  (-180)
#define TEMP_DISCHARGE_HIGH_RECOVER 670
#define TEMP_DISCHARGE_LOW_RECOVER  (-170)

#if ALARM_E1_TEST_MODE
typedef enum
{
    TEMP_ALARM_MODE_NONE = 0U,
    TEMP_ALARM_MODE_DISCHARGE,
    TEMP_ALARM_MODE_CHARGE
} TempAlarmMode_t;

static uint8_t s_alarmE1Latched;
static uint8_t s_temperatureAlarmActive;
static uint8_t s_temperatureTriggerCount;
static uint8_t s_temperatureRecoveryCount;
static uint32_t s_temperatureLastSampleSeq;
static TempAlarmMode_t s_temperatureAlarmMode = TEMP_ALARM_MODE_NONE;

static void system_alarm_reset_temperature_state(void)
{
    s_temperatureAlarmActive = 0U;
    s_temperatureTriggerCount = 0U;
    s_temperatureRecoveryCount = 0U;
    s_temperatureAlarmMode = TEMP_ALARM_MODE_NONE;
    s_temperatureLastSampleSeq = bms.temperature_sample_seq;
}

static uint8_t system_alarm_update_temperature(void)
{
    TempAlarmMode_t mode;
    int16_t temperature;
    uint8_t trigger;
    uint8_t recover;

    if (SC2016_GetSinkMask() != 0U)
    {
        mode = TEMP_ALARM_MODE_CHARGE;
    }
    else if (SC2016_GetSourceMask() != 0U)
    {
        mode = TEMP_ALARM_MODE_DISCHARGE;
    }
    else
    {
        system_alarm_reset_temperature_state();
        return 0U;
    }

    if (mode != s_temperatureAlarmMode)
    {
        s_temperatureAlarmMode = mode;
        s_temperatureTriggerCount = 0U;
        s_temperatureRecoveryCount = 0U;
    }

    if ((bms.temperature_valid == 0U) ||
        (bms.temperature_sample_seq == s_temperatureLastSampleSeq))
    {
        return s_temperatureAlarmActive;
    }

    s_temperatureLastSampleSeq = bms.temperature_sample_seq;
    temperature = bms.temperature;

    if (mode == TEMP_ALARM_MODE_CHARGE)
    {
        trigger = ((temperature > TEMP_CHARGE_HIGH_TRIGGER) ||
                   (temperature < TEMP_CHARGE_LOW_TRIGGER)) ? 1U : 0U;
        recover = ((temperature >= TEMP_CHARGE_LOW_RECOVER) &&
                   (temperature <= TEMP_CHARGE_HIGH_RECOVER)) ? 1U : 0U;
    }
    else
    {
        trigger = ((temperature > TEMP_DISCHARGE_HIGH_TRIGGER) ||
                   (temperature < TEMP_DISCHARGE_LOW_TRIGGER)) ? 1U : 0U;
        recover = ((temperature >= TEMP_DISCHARGE_LOW_RECOVER) &&
                   (temperature <= TEMP_DISCHARGE_HIGH_RECOVER)) ? 1U : 0U;
    }

    if (s_temperatureAlarmActive == 0U)
    {
        s_temperatureRecoveryCount = 0U;
        if (trigger != 0U)
        {
            if (s_temperatureTriggerCount < TEMP_ALARM_CONFIRM_COUNT)
            {
                s_temperatureTriggerCount++;
            }
            if (s_temperatureTriggerCount >= TEMP_ALARM_CONFIRM_COUNT)
            {
                s_temperatureAlarmActive = 1U;
                s_temperatureTriggerCount = 0U;
            }
        }
        else
        {
            s_temperatureTriggerCount = 0U;
        }
    }
    else
    {
        s_temperatureTriggerCount = 0U;
        if (recover != 0U)
        {
            if (s_temperatureRecoveryCount < TEMP_ALARM_CONFIRM_COUNT)
            {
                s_temperatureRecoveryCount++;
            }
            if (s_temperatureRecoveryCount >= TEMP_ALARM_CONFIRM_COUNT)
            {
                s_temperatureAlarmActive = 0U;
                s_temperatureRecoveryCount = 0U;
            }
        }
        else
        {
            s_temperatureRecoveryCount = 0U;
        }
    }

    return s_temperatureAlarmActive;
}

static uint8_t system_alarm_e1_is_active(void)
{
    uint8_t release_active;
    uint8_t sc_error;
    uint8_t sc_alarm;
    uint8_t bms_alarm;
    uint8_t temperature_alarm;

    release_active = (SC2016_GetReleaseMask() != 0U) ? 1U : 0U;
    sc_error = SC2016_GetErrorFlags();
    sc_alarm = ((sc_error & (SC2016_ERROR_OCP_MASK |
                             SC2016_ERROR_FULL_BAT_MASK |
                             SC2016_ERROR_LOW_BAT_MASK)) != 0U) ? 1U : 0U;
    bms_alarm = (((bms.safety_alert & BMS_SAFETY_ALERT_E1_MASK) != 0UL) ||
                 ((bms.pf_alert & BMS_PF_ALERT_E1_MASK) != 0UL)) ? 1U : 0U;
    temperature_alarm = system_alarm_update_temperature();

    if ((sc_alarm != 0U) || (bms_alarm != 0U))
    {
        s_alarmE1Latched = 1U;
    }
    else if (release_active == 0U)
    {
        s_alarmE1Latched = 0U;
    }

    return ((s_alarmE1Latched != 0U) || (temperature_alarm != 0U)) ? 1U : 0U;
}
#endif

void SystemAlarm_Init(void)
{
#if ALARM_E1_TEST_MODE
    s_alarmE1Latched = 0U;
    system_alarm_reset_temperature_state();
#endif
}

DISP_PowerScene_t SystemAlarm_GetPowerScene(void)
{
#if ALARM_E1_TEST_MODE
    if (system_alarm_e1_is_active() != 0U)
    {
        return DISP_POWER_SCENE_ERROR;
    }
#endif
    if (SC2016_GetSourceMask() != 0U)
    {
        return DISP_POWER_SCENE_DISCHARGE;
    }
    if (SC2016_GetSinkMask() != 0U)
    {
        return DISP_POWER_SCENE_CHARGE;
    }
    return DISP_POWER_SCENE_IDLE;
}
