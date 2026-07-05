#include "..\inc\main.h"
#include "..\inc\disp.h"
#include "cw32l010_btim.h"

volatile uint8_t Scan_data[4];

#define DISP_SCAN_TIMER_PRESCALER  (12U)
#define DISP_SCAN_TIMER_PERIOD     (800U)
#define DISP_KEY_PERCENT_TIME_MS   (30000U)
#define DISP_IDLE_DISPLAY_MS       (30000UL)
#define DISP_CHARGE_BLINK_MS       (1000UL)
#define DISP_FULL_DISPLAY_MS       (600000UL)
#define DISP_ERROR_BLINK_MS        (1000UL)
#define DISP_SEG_E                 (0x79U)

typedef enum
{
    DISP_STATE_OFF = 0U,
    DISP_STATE_TIMED_ON,
    DISP_STATE_POWER_ON,
    DISP_STATE_POWER_TIMED_ON,
    DISP_STATE_BLINK
} DISP_State_t;

typedef struct
{
    DISP_State_t state;
    uint8_t fullData[4];
    uint8_t blankData[4];
    uint32_t timerMs;
    uint32_t lastTickMs;
    uint32_t durationMs;
    uint32_t intervalMs;
    uint8_t blinkPhase;
    uint8_t blinkCount;
    uint8_t blinkDoneCount;
} DISP_Ctrl_t;

typedef struct
{
    DISP_PowerScene_t scene;
    uint8_t manualOff;
    uint8_t percent;
} DISP_PowerCtrl_t;

static const uint8_t s_digitSegCode[10] =
{
    0x3FU,
    0x06U,
    0x5BU,
    0x4FU,
    0x66U,
    0x6DU,
    0x7DU,
    0x07U,
    0x7FU,
    0x6FU
};

static DISP_Ctrl_t s_dispCtrl;
static DISP_PowerCtrl_t s_powerCtrl;

static void disp_copy_scan_data(const uint8_t *data)
{
    Scan_data[0] = data[0];
    Scan_data[1] = data[1];
    Scan_data[2] = data[2];
    Scan_data[3] = data[3];
}

static void disp_clear_scan_data(void)
{
    Scan_data[0] = 0x00U;
    Scan_data[1] = 0x00U;
    Scan_data[2] = 0x00U;
    Scan_data[3] = 0x00U;
}

static void disp_build_percent_data(uint8_t percent, uint8_t *data)
{
    uint8_t value = percent;

    if (value > 100U)
    {
        value = 100U;
    }

    data[0] = 0x00U;
    data[1] = 0x00U;
    data[2] = 0x00U;
    data[3] = 0x00U;

    if (value == 100U)
    {
        data[2] = 0x03U;
        data[0] = s_digitSegCode[0];
        data[1] = s_digitSegCode[0];
    }
    else if (value >= 10U)
    {
        data[0] = s_digitSegCode[value / 10U];
        data[1] = s_digitSegCode[value % 10U];
    }
    else
    {
        data[1] = s_digitSegCode[value];
    }
}

static void disp_build_blink_blank_data(uint8_t partMask)
{
    s_dispCtrl.blankData[0] = s_dispCtrl.fullData[0];
    s_dispCtrl.blankData[1] = s_dispCtrl.fullData[1];
    s_dispCtrl.blankData[2] = s_dispCtrl.fullData[2];
    s_dispCtrl.blankData[3] = 0x00U;

    if ((partMask & DISP_PART_ONE) != 0U)
    {
        s_dispCtrl.blankData[1] = 0x00U;
    }
    if ((partMask & DISP_PART_TEN) != 0U)
    {
        s_dispCtrl.blankData[0] = 0x00U;
    }
    if ((partMask & DISP_PART_HUNDRED) != 0U)
    {
        s_dispCtrl.blankData[2] = 0x00U;
    }
}

static void disp_build_error_data(void)
{
    s_dispCtrl.fullData[0] = DISP_SEG_E;
    s_dispCtrl.fullData[1] = s_digitSegCode[1];
    s_dispCtrl.fullData[2] = 0x00U;
    s_dispCtrl.fullData[3] = 0x00U;
    s_dispCtrl.blankData[0] = 0x00U;
    s_dispCtrl.blankData[1] = 0x00U;
    s_dispCtrl.blankData[2] = 0x00U;
    s_dispCtrl.blankData[3] = 0x00U;
}

static void disp_reset_timing(void)
{
    s_dispCtrl.timerMs = 0U;
    s_dispCtrl.lastTickMs = GetTick();
    s_dispCtrl.durationMs = 0U;
    s_dispCtrl.intervalMs = 0U;
    s_dispCtrl.blinkPhase = 0U;
    s_dispCtrl.blinkCount = 0U;
    s_dispCtrl.blinkDoneCount = 0U;
}

static void disp_enter_off(void)
{
    s_dispCtrl.state = DISP_STATE_OFF;
    disp_reset_timing();
    disp_clear_scan_data();
}

static void disp_enter_timed_on(uint8_t percent, uint32_t durationMs)
{
    disp_build_percent_data(percent, s_dispCtrl.fullData);
    disp_copy_scan_data(s_dispCtrl.fullData);
    disp_reset_timing();
    s_dispCtrl.durationMs = durationMs;
    s_dispCtrl.state = DISP_STATE_TIMED_ON;
}

static void disp_enter_power_on(uint8_t percent)
{
    disp_build_percent_data(percent, s_dispCtrl.fullData);
    disp_copy_scan_data(s_dispCtrl.fullData);
    disp_reset_timing();
    s_dispCtrl.state = DISP_STATE_POWER_ON;
}

static void disp_enter_power_timed_on(uint8_t percent, uint32_t durationMs)
{
    disp_build_percent_data(percent, s_dispCtrl.fullData);
    disp_copy_scan_data(s_dispCtrl.fullData);
    disp_reset_timing();
    s_dispCtrl.durationMs = durationMs;
    s_dispCtrl.state = DISP_STATE_POWER_TIMED_ON;
}

static void disp_enter_blink(uint8_t percent, uint8_t partMask, uint32_t intervalMs, uint8_t count)
{
    disp_build_percent_data(percent, s_dispCtrl.fullData);
    disp_build_blink_blank_data(partMask);
    disp_copy_scan_data(s_dispCtrl.fullData);
    disp_reset_timing();
    s_dispCtrl.intervalMs = (intervalMs == 0U) ? 1UL : intervalMs;
    s_dispCtrl.blinkPhase = 1U;
    s_dispCtrl.blinkCount = count;
    s_dispCtrl.state = DISP_STATE_BLINK;
}

static void disp_enter_error_blink(void)
{
    disp_build_error_data();
    disp_copy_scan_data(s_dispCtrl.fullData);
    disp_reset_timing();
    s_dispCtrl.intervalMs = DISP_ERROR_BLINK_MS;
    s_dispCtrl.blinkPhase = 1U;
    s_dispCtrl.blinkCount = 0U;
    s_dispCtrl.state = DISP_STATE_BLINK;
}

static uint8_t disp_is_power_display_state(void)
{
    return ((s_dispCtrl.state == DISP_STATE_POWER_ON) ||
            (s_dispCtrl.state == DISP_STATE_POWER_TIMED_ON) ||
            (s_dispCtrl.state == DISP_STATE_BLINK)) ? 1U : 0U;
}

static void disp_update_percent(uint8_t percent)
{
    disp_build_percent_data(percent, s_dispCtrl.fullData);
    disp_build_blink_blank_data(DISP_PART_ONE);
    if (s_dispCtrl.blinkPhase == 0U)
    {
        disp_copy_scan_data(s_dispCtrl.blankData);
    }
    else
    {
        disp_copy_scan_data(s_dispCtrl.fullData);
    }
}

static void disp_update_charge_scene(uint8_t percent, uint8_t forceRestart)
{
    if (percent >= 100U)
    {
        if ((forceRestart != 0U) || (s_dispCtrl.state != DISP_STATE_POWER_TIMED_ON))
        {
            disp_enter_power_timed_on(percent, DISP_FULL_DISPLAY_MS);
        }
        else
        {
            disp_build_percent_data(percent, s_dispCtrl.fullData);
            disp_copy_scan_data(s_dispCtrl.fullData);
        }
    }
    else if ((forceRestart != 0U) || (s_dispCtrl.state != DISP_STATE_BLINK))
    {
        disp_enter_blink(percent, DISP_PART_ONE, DISP_CHARGE_BLINK_MS, 0U);
    }
    else
    {
        disp_update_percent(percent);
    }
}

static void disp_apply_power_scene(uint8_t forceRestart)
{
    uint8_t percent = s_powerCtrl.percent;

    if (s_powerCtrl.manualOff != 0U)
    {
        if (s_powerCtrl.scene != DISP_POWER_SCENE_IDLE)
        {
            return;
        }
        s_powerCtrl.manualOff = 0U;
    }

    switch (s_powerCtrl.scene)
    {
    case DISP_POWER_SCENE_IDLE:
        disp_enter_timed_on(percent, DISP_IDLE_DISPLAY_MS);
        break;

    case DISP_POWER_SCENE_DISCHARGE:
        if ((forceRestart != 0U) || (s_dispCtrl.state != DISP_STATE_POWER_ON))
        {
            disp_enter_power_on(percent);
        }
        else
        {
            disp_build_percent_data(percent, s_dispCtrl.fullData);
            disp_copy_scan_data(s_dispCtrl.fullData);
        }
        break;

    case DISP_POWER_SCENE_CHARGE:
        disp_update_charge_scene(percent, forceRestart);
        break;

    case DISP_POWER_SCENE_ERROR:
        if ((forceRestart != 0U) || (s_dispCtrl.state != DISP_STATE_BLINK))
        {
            disp_enter_error_blink();
        }
        break;

    default:
        disp_enter_off();
        break;
    }
}

void DISP_TimerInit(void)
{
    BTIM_TimeBaseInitTypeDef btim_init = {0};

    __SYSCTRL_BTIM123_CLK_ENABLE();
    BTIM_DeInit(CW_BTIM1);

    btim_init.BTIM_Prescaler = DISP_SCAN_TIMER_PRESCALER;
    btim_init.BTIM_Mode = BTIM_MODE_TIMER;
    btim_init.BTIM_Period = (uint16_t)(DISP_SCAN_TIMER_PERIOD - 1U);
    btim_init.BTIM_CountMode = BTIM_COUNT_MODE_REPETITIVE;

    BTIM_TimeBaseInit(CW_BTIM1, &btim_init);
    BTIM_ClearITPendingBit(CW_BTIM1, BTIM_IT_UPDATE);
    BTIM_ITConfig(CW_BTIM1, BTIM_IT_UPDATE, ENABLE);

    __disable_irq();
    NVIC_ClearPendingIRQ(BTIM1_IRQn);
    NVIC_EnableIRQ(BTIM1_IRQn);
    __enable_irq();

    BTIM_Cmd(CW_BTIM1, ENABLE);
}

void DISP_ShowPercent(uint8_t percent)
{
    s_powerCtrl.scene = DISP_POWER_SCENE_IDLE;
    s_powerCtrl.manualOff = 0U;
    disp_reset_timing();
    s_dispCtrl.state = DISP_STATE_OFF;
    disp_build_percent_data(percent, s_dispCtrl.fullData);
    disp_copy_scan_data(s_dispCtrl.fullData);
}

void DISP_Clear(void)
{
    s_powerCtrl.scene = DISP_POWER_SCENE_IDLE;
    s_powerCtrl.manualOff = 0U;
    disp_enter_off();
}

void DISP_ShowPercentFor(uint8_t percent, uint16_t timeMs)
{
    s_powerCtrl.scene = DISP_POWER_SCENE_IDLE;
    s_powerCtrl.manualOff = 0U;
    if (timeMs == 0U)
    {
        DISP_ShowPercent(percent);
    }
    else
    {
        disp_enter_timed_on(percent, (uint32_t)timeMs);
    }
}

void DISP_SetPowerScene(DISP_PowerScene_t scene, uint8_t percent)
{
    uint8_t forceRestart;

    forceRestart = (scene != s_powerCtrl.scene) ? 1U : 0U;
    if ((forceRestart != 0U) && (scene != DISP_POWER_SCENE_IDLE))
    {
        s_powerCtrl.manualOff = 0U;
    }
    s_powerCtrl.scene = scene;
    s_powerCtrl.percent = percent;
    disp_apply_power_scene(forceRestart);
}

uint8_t DISP_PowerSceneIsActive(void)
{
    return (s_powerCtrl.scene != DISP_POWER_SCENE_IDLE) ? 1U : 0U;
}

void DISP_KeyShortTogglePercent(uint8_t percent)
{
    if (s_powerCtrl.scene != DISP_POWER_SCENE_IDLE)
    {
        s_powerCtrl.percent = percent;
        if (disp_is_power_display_state() != 0U)
        {
            disp_enter_off();
            s_powerCtrl.manualOff = 1U;
        }
        else
        {
            s_powerCtrl.manualOff = 0U;
            disp_apply_power_scene(1U);
        }
        return;
    }

    if (s_dispCtrl.state == DISP_STATE_TIMED_ON)
    {
        disp_enter_off();
    }
    else
    {
        disp_enter_timed_on(percent, DISP_KEY_PERCENT_TIME_MS);
    }
}

void DISP_RefreshPercent(uint8_t percent)
{
    s_powerCtrl.percent = percent;
    if ((s_powerCtrl.scene == DISP_POWER_SCENE_CHARGE) ||
        (s_powerCtrl.scene == DISP_POWER_SCENE_DISCHARGE))
    {
        if (s_powerCtrl.manualOff == 0U)
        {
            disp_apply_power_scene(0U);
        }
    }
    else if (s_dispCtrl.state == DISP_STATE_TIMED_ON)
    {
        disp_build_percent_data(percent, s_dispCtrl.fullData);
        disp_copy_scan_data(s_dispCtrl.fullData);
    }
}

uint8_t DISP_IsActive(void)
{
    return (s_dispCtrl.state == DISP_STATE_OFF) ? 0U : 1U;
}

static void disp_handle_duration_state(uint32_t elapsedMs)
{
    if ((s_dispCtrl.timerMs >= s_dispCtrl.durationMs) ||
        (elapsedMs >= (s_dispCtrl.durationMs - s_dispCtrl.timerMs)))
    {
        disp_enter_off();
    }
    else
    {
        s_dispCtrl.timerMs += elapsedMs;
    }
}

static void disp_handle_blink_toggle(void)
{
    if (s_dispCtrl.blinkPhase != 0U)
    {
        s_dispCtrl.blinkPhase = 0U;
        disp_copy_scan_data(s_dispCtrl.blankData);
        return;
    }

    s_dispCtrl.blinkPhase = 1U;
    disp_copy_scan_data(s_dispCtrl.fullData);
    if (s_dispCtrl.blinkCount != 0U)
    {
        s_dispCtrl.blinkDoneCount++;
        if (s_dispCtrl.blinkDoneCount >= s_dispCtrl.blinkCount)
        {
            disp_enter_off();
        }
    }
}

static void disp_handle_blink_state(uint32_t elapsedMs)
{
    s_dispCtrl.timerMs += elapsedMs;
    while ((s_dispCtrl.state == DISP_STATE_BLINK) &&
           (s_dispCtrl.timerMs >= s_dispCtrl.intervalMs))
    {
        s_dispCtrl.timerMs -= s_dispCtrl.intervalMs;
        disp_handle_blink_toggle();
    }
}

void DISP_Task1ms(void)
{
    uint32_t nowMs = GetTick();
    uint32_t elapsedMs = nowMs - s_dispCtrl.lastTickMs;

    s_dispCtrl.lastTickMs = nowMs;
    if (elapsedMs == 0U)
    {
        return;
    }

    switch (s_dispCtrl.state)
    {
    case DISP_STATE_TIMED_ON:
    case DISP_STATE_POWER_TIMED_ON:
        disp_handle_duration_state(elapsedMs);
        break;

    case DISP_STATE_BLINK:
        disp_handle_blink_state(elapsedMs);
        break;

    case DISP_STATE_POWER_ON:
    case DISP_STATE_OFF:
    default:
        break;
    }
}

void LED_Scan(void)
{
    static unsigned char Scan_cnt;

    LED_1_INPUT();
    LED_2_INPUT();
    LED_3_INPUT();
    LED_4_INPUT();
    LED_5_INPUT();

    switch (Scan_cnt)
    {
    case 0:
        if (Scan_data[0] & 0x01U)
        {
            LED_2_OUT_H();
            LED_1_OUT_L();
        }
        break;
    case 1:
        if (Scan_data[0] & 0x02U)
        {
            LED_3_OUT_H();
            LED_1_OUT_L();
        }
        break;
    case 2:
        if (Scan_data[0] & 0x04U)
        {
            LED_4_OUT_H();
            LED_1_OUT_L();
        }
        break;
    case 3:
        if (Scan_data[0] & 0x08U)
        {
            LED_5_OUT_H();
            LED_1_OUT_L();
        }
        break;
    case 4:
        if (Scan_data[0] & 0x10U)
        {
            LED_1_OUT_H();
            LED_2_OUT_L();
        }
        break;
    case 5:
        if (Scan_data[0] & 0x20U)
        {
            LED_3_OUT_H();
            LED_2_OUT_L();
        }
        break;
    case 6:
        if (Scan_data[0] & 0x40U)
        {
            LED_4_OUT_H();
            LED_2_OUT_L();
        }
        break;
    case 7:
        if (Scan_data[1] & 0x01U)
        {
            LED_5_OUT_H();
            LED_2_OUT_L();
        }
        break;
    case 8:
        if (Scan_data[1] & 0x02U)
        {
            LED_1_OUT_H();
            LED_3_OUT_L();
        }
        break;
    case 9:
        if (Scan_data[1] & 0x04U)
        {
            LED_2_OUT_H();
            LED_3_OUT_L();
        }
        break;
    case 10:
        if (Scan_data[1] & 0x08U)
        {
            LED_4_OUT_H();
            LED_3_OUT_L();
        }
        break;
    case 11:
        if (Scan_data[1] & 0x10U)
        {
            LED_5_OUT_H();
            LED_3_OUT_L();
        }
        break;
    case 12:
        if (Scan_data[1] & 0x20U)
        {
            LED_1_OUT_H();
            LED_4_OUT_L();
        }
        break;
    case 13:
        if (Scan_data[1] & 0x40U)
        {
            LED_2_OUT_H();
            LED_4_OUT_L();
        }
        break;
    case 14:
        if (Scan_data[2] & 0x01U)//A3
        {
            LED_3_OUT_H();
            LED_4_OUT_L();
        }
        break;
    case 15:
        if (Scan_data[2] & 0x02U)
        {
            LED_5_OUT_H();
            LED_4_OUT_L();
        }
        break;
    default:
        Scan_cnt = 0U;
        break;
    }

    if (++Scan_cnt > 15U)
    {
        Scan_cnt = 0U;
    }
}
