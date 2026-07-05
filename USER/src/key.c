#include "..\inc\main.h"
#include "..\inc\key.h"

#define KEY_SCAN_PERIOD_MS       11U
#define KEY_PRESS_CONFIRM_MS     50U
#define KEY_RELEASE_STABLE_MS    100U
#define KEY_EVENT_QUEUE_SIZE     4U

#define KEY_PRESS_CONFIRM_SAMPLES  ((uint8_t)((KEY_PRESS_CONFIRM_MS + KEY_SCAN_PERIOD_MS - 1U) / KEY_SCAN_PERIOD_MS))
#define KEY_PROG_PRESS_SAMPLES     ((uint16_t)((KEY_PROG_PORT_LONG_MS + KEY_SCAN_PERIOD_MS - 1U) / KEY_SCAN_PERIOD_MS))
#define KEY_LONG_PRESS_SAMPLES     ((uint16_t)((KEY_RESET_LONG_MS + KEY_SCAN_PERIOD_MS - 1U) / KEY_SCAN_PERIOD_MS))
#define KEY_RELEASE_STABLE_SAMPLES ((uint8_t)((KEY_RELEASE_STABLE_MS + KEY_SCAN_PERIOD_MS - 1U) / KEY_SCAN_PERIOD_MS))

typedef enum
{
    KEY_STATE_IDLE = 0U,
    KEY_STATE_PRESSED,
    KEY_STATE_RELEASE
} KeyState;

static volatile KeyEvent gKeyEventQueue[KEY_EVENT_QUEUE_SIZE];
static volatile uint8_t gKeyEventWriteIndex;
static volatile uint8_t gKeyEventReadIndex;
static uint8_t gKeyTickDivider;
static uint8_t gKeyLastRawPressed;
static uint8_t gKeyStablePressed;
static uint16_t gKeyPressSamples;
static uint16_t gKeyReleaseSamples;
static KeyState gKeyState;

#if HOST_COMM_WINDOW_TEST_MODE
static uint8_t sHostCommClickCount;
static uint16_t sHostCommClickWindowMs;
#endif

volatile uint8_t gKeyDbgRawPressed;
volatile uint8_t gKeyDbgStablePressed;
volatile uint8_t gKeyDbgState;
volatile uint8_t gKeyDbgDebounceCount;
volatile uint8_t gKeyDbgPressSamples;
volatile uint8_t gKeyDbgReleaseSamples;
volatile uint8_t gKeyDbgTickDivider;
volatile uint8_t gKeyDbgLastEvent;

static void KEY_UpdateDebugVars(void)
{
    gKeyDbgRawPressed = gKeyLastRawPressed;
    gKeyDbgStablePressed = gKeyStablePressed;
    gKeyDbgState = (uint8_t)gKeyState;
    gKeyDbgDebounceCount = 0U;
    gKeyDbgPressSamples = (gKeyPressSamples > 0xFFU) ? 0xFFU : (uint8_t)gKeyPressSamples;
    gKeyDbgReleaseSamples = (gKeyReleaseSamples > 0xFFU) ? 0xFFU : (uint8_t)gKeyReleaseSamples;
    gKeyDbgTickDivider = gKeyTickDivider;
}

static uint8_t KEY_ReadPressedRaw(void)
{
    return (PA05_GETVALUE() == 0U) ? 1U : 0U;
}

static void KEY_ResetPressTracking(void)
{
    gKeyPressSamples = 0U;
    gKeyReleaseSamples = 0U;
}

static void KEY_PushEvent(KeyEventId id)
{
    uint8_t next_write;

    next_write = (uint8_t)((gKeyEventWriteIndex + 1U) % KEY_EVENT_QUEUE_SIZE);
    if (next_write == gKeyEventReadIndex)
    {
        return;
    }

    gKeyEventQueue[gKeyEventWriteIndex].id = id;
    gKeyEventWriteIndex = next_write;
    gKeyDbgLastEvent = (uint8_t)id;
}

#if HOST_COMM_WINDOW_TEST_MODE
static void KEY_HostCommClickTask1ms(void)
{
    if (sHostCommClickWindowMs != 0U)
    {
        sHostCommClickWindowMs--;
        if (sHostCommClickWindowMs == 0U)
        {
            sHostCommClickCount = 0U;
        }
    }
}

static void KEY_ResetHostCommClickDetect(void)
{
    sHostCommClickCount = 0U;
    sHostCommClickWindowMs = 0U;
}
#endif

static KeyEventId KEY_GetShortReleaseEvent(void)
{
#if HOST_COMM_WINDOW_TEST_MODE
    if (sHostCommClickWindowMs == 0U)
    {
        sHostCommClickCount = 0U;
        sHostCommClickWindowMs = HOST_COMM_CLICK_WINDOW_MS;
    }

    if (sHostCommClickCount < 0xFFU)
    {
        sHostCommClickCount++;
    }

    if (sHostCommClickCount >= HOST_COMM_CLICK_COUNT)
    {
        KEY_ResetHostCommClickDetect();
        return KEY_PROG_PORT_4CLICK;
    }
#endif
    return KEY_SHORT;
}

static void KEY_EnterPressedState(void)
{
    KEY_ResetPressTracking();
    gKeyState = KEY_STATE_PRESSED;
}

static void KEY_HandleIdleState(uint8_t raw_pressed)
{
    gKeyStablePressed = raw_pressed;
    if (raw_pressed == 0U)
    {
        gKeyPressSamples = 0U;
        return;
    }

    if (gKeyPressSamples < KEY_PRESS_CONFIRM_SAMPLES)
    {
        gKeyPressSamples++;
    }
    if (gKeyPressSamples >= KEY_PRESS_CONFIRM_SAMPLES)
    {
        KEY_EnterPressedState();
    }
}

static void KEY_HandlePressedState(uint8_t raw_pressed)
{
    gKeyStablePressed = raw_pressed;
    if (raw_pressed == 0U)
    {
        gKeyReleaseSamples = 0U;
        gKeyState = KEY_STATE_RELEASE;
        return;
    }

    if (gKeyPressSamples < 0xFFFFU)
    {
        gKeyPressSamples++;
    }
}

static void KEY_FinishRelease(void)
{
    if (gKeyPressSamples >= KEY_LONG_PRESS_SAMPLES)
    {
#if HOST_COMM_WINDOW_TEST_MODE
        KEY_ResetHostCommClickDetect();
#endif
        KEY_PushEvent(KEY_LONG_10S);
    }
    else if (gKeyPressSamples >= KEY_PROG_PRESS_SAMPLES)
    {
#if HOST_COMM_WINDOW_TEST_MODE
        KEY_ResetHostCommClickDetect();
#endif
        KEY_PushEvent(KEY_PROG_PORT_LONG_5S);
    }
    else
    {
        KEY_PushEvent(KEY_GetShortReleaseEvent());
    }

    KEY_ResetPressTracking();
    gKeyState = KEY_STATE_IDLE;
}

static void KEY_HandleReleaseState(uint8_t raw_pressed)
{
    gKeyStablePressed = raw_pressed;
    if (raw_pressed != 0U)
    {
        gKeyReleaseSamples = 0U;
        gKeyState = KEY_STATE_PRESSED;
        return;
    }

    if (gKeyReleaseSamples < KEY_RELEASE_STABLE_SAMPLES)
    {
        gKeyReleaseSamples++;
    }
    if (gKeyReleaseSamples >= KEY_RELEASE_STABLE_SAMPLES)
    {
        KEY_FinishRelease();
    }
}

void KEY_Init(void)
{
    uint8_t raw_pressed = KEY_ReadPressedRaw();

    gKeyEventWriteIndex = 0U;
    gKeyEventReadIndex = 0U;
    gKeyTickDivider = 0U;
    gKeyLastRawPressed = raw_pressed;
    gKeyStablePressed = raw_pressed;
    gKeyPressSamples = 0U;
    gKeyReleaseSamples = 0U;
    gKeyState = raw_pressed ? KEY_STATE_PRESSED : KEY_STATE_IDLE;
#if HOST_COMM_WINDOW_TEST_MODE
    KEY_ResetHostCommClickDetect();
#endif
    gKeyDbgLastEvent = (uint8_t)KEY_EVENT_NONE;
    KEY_UpdateDebugVars();
}

void KEY_Task1ms(void)
{
    uint8_t raw_pressed;

#if HOST_COMM_WINDOW_TEST_MODE
    KEY_HostCommClickTask1ms();
#endif
    gKeyTickDivider++;
    KEY_UpdateDebugVars();
    if (gKeyTickDivider < KEY_SCAN_PERIOD_MS)
    {
        return;
    }
    gKeyTickDivider = 0U;

    raw_pressed = KEY_ReadPressedRaw();
    gKeyLastRawPressed = raw_pressed;
    KEY_UpdateDebugVars();

    switch (gKeyState)
    {
    case KEY_STATE_IDLE:
        KEY_HandleIdleState(raw_pressed);
        break;

    case KEY_STATE_PRESSED:
        KEY_HandlePressedState(raw_pressed);
        break;

    case KEY_STATE_RELEASE:
        KEY_HandleReleaseState(raw_pressed);
        break;

    default:
        break;
    }

    KEY_UpdateDebugVars();
}

KeyEvent KEY_GetEvent(void)
{
    KeyEvent event;

    event.id = KEY_EVENT_NONE;
    if (gKeyEventReadIndex == gKeyEventWriteIndex)
    {
        return event;
    }

    event = gKeyEventQueue[gKeyEventReadIndex];
    gKeyEventReadIndex = (uint8_t)((gKeyEventReadIndex + 1U) % KEY_EVENT_QUEUE_SIZE);
    return event;
}
