/**
 * @file mcu_config.c
 */

#include "..\inc\main.h"
#include "..\inc\mcu_config.h"
#include "..\inc\disp.h"
#include "cw32l010_btim.h"
#include "cw32l010_vc.h"

static void SYSCTRL_Configuration(void);
static void GPIO_Configuration(void);
#if !SOFT_I2C_PB_TEST_MODE
static void I2C1_GPIO_Configuration(void);
static void I2C_Configuration(void);
#endif
static void PB04_OutputLowConfig(void);
#if USE_PA06_BAT_ADC
static void ADC_Configuration(void);
#endif
static void RTC_Configuration(void);
static void RTC_AWT_RawConfig(uint8_t source, uint16_t arr);
static void UnusedOscPins_LowPowerConfig(void);
static void UnusedBatAdcPin_LowPowerConfig(void);
static void DisplayPins_LowPowerConfig(void);
static void I2CPins_LowPowerConfig(void);
static void ExternalEnable_LowPowerConfig(void);
static void AnalogPeripherals_LowPowerConfig(void);
static void GPIOClock_LowPowerConfig(void);

#define SWD_RELEASE_DELAY_MS     1000U
#define I2C_BOOT_REMAP_DELAY_MS  300U
#define RTC_LSI_FREQ_HZ          32800U
#define RTC_AWT_CLK_DIV          16U
#define RTC_AWT_PERIOD_TICKS     ((uint16_t)((RTC_LSI_FREQ_HZ / RTC_AWT_CLK_DIV) * RTC_WAKE_POLL_PERIOD_S))

#define GPIO_SET_ANALOG_INPUT(pin) \
    do                             \
    {                              \
        pin##_PUR_DISABLE();       \
        pin##_DIR_INPUT();         \
        pin##_ANALOG_ENABLE();     \
    } while (0)

#define GPIO_SET_HIGH_AND_ANALOG_INPUT(pin) \
    do                                      \
    {                                       \
        pin##_SETHIGH();                    \
        pin##_AFx_GPIO();                   \
        GPIO_SET_ANALOG_INPUT(pin);         \
    } while (0)

static volatile uint8_t s_i2cPa7Pa8Busy;

static void GPIO_ConfigOutput(GPIO_TypeDef *port, uint16_t pins, GPIO_PinState level)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    GPIO_InitStructure.Pins = pins;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(port, &GPIO_InitStructure);
    GPIO_WritePin(port, pins, level);
}

void sub_mcu_config(void)
{
    SYSCTRL_Configuration();
    GPIO_Configuration();
    SoftI2C_PB_Init();
    DISP_TimerInit();
    InitTick(CPU_Freq);
    PB04_OutputLowConfig();
    SysTickDelay(SWD_RELEASE_DELAY_MS);
#if RELEASE_PA07_PA08_SWD
    GPIO_SWD2GPIO();
#endif
    SysTickDelay(I2C_BOOT_REMAP_DELAY_MS);
#if !SOFT_I2C_PB_TEST_MODE
    I2C1_GPIO_Configuration();
    I2C_Configuration();
#endif
    RTC_Configuration();
#if USE_PA06_BAT_ADC
    ADC_Configuration();
#endif
    IWDT_SetPeriod(IWDT_2_SECS);
}

void sub_mcu_before_sleep(void)
{
    IWDT_Refresh();
    IWDT_Stop();
    UnusedOscPins_LowPowerConfig();
    UnusedBatAdcPin_LowPowerConfig();
    DisplayPins_LowPowerConfig();
    PB04_OutputLowConfig();
    ExternalEnable_LowPowerConfig();
    AnalogPeripherals_LowPowerConfig();

    BTIM_Cmd(CW_BTIM1, DISABLE);
    BTIM_DeInit(CW_BTIM1);
   __SYSCTRL_BTIM123_CLK_DISABLE();

#if !SOFT_I2C_PB_TEST_MODE
    I2C_Cmd(CW_I2C1, DISABLE);
    I2C1_DeInit();
    __SYSCTRL_I2C_CLK_DISABLE();
#endif
    I2CPins_LowPowerConfig();
    GPIOClock_LowPowerConfig();  
	//GPIO_Configuration();
}

void sub_mcu_sleep(void)
{
    SYSCTRL_GotoDeepSleep();
}

void sub_mcu_restart_rtc_wakeup(void)
{
    RTC_AWTCmd(DISABLE);
    RTC_AWT_RawConfig(RTC_AWTSOURCE_FROM_RTCCLK_16, RTC_AWT_PERIOD_TICKS);
    RTC_ClearITPendingBit(RTC_IT_AWTIMER);
    RTC_ITConfig(RTC_IT_AWTIMER, ENABLE);
    NVIC_ClearPendingIRQ(RTC_IRQn);
    NVIC_EnableIRQ(RTC_IRQn);
    RTC_AWTCmd(ENABLE);
}

void sub_mcu_release_hard_i2c_to_swd(void)
{
#if !SOFT_I2C_PB_TEST_MODE
    I2C_Cmd(CW_I2C1, DISABLE);
    I2C1_DeInit();
    __SYSCTRL_I2C_CLK_DISABLE();
#endif
    GPIO_GPIO2SWD();
}

void sub_mcu_restore_hard_i2c(void)
{
    GPIO_SWD2GPIO();
#if !SOFT_I2C_PB_TEST_MODE
    __SYSCTRL_I2C_CLK_ENABLE();
    I2C1_GPIO_Configuration();
    I2C_Configuration();
#endif
}

uint8_t I2C_PA7PA8_IsBusy(void)
{
    return s_i2cPa7Pa8Busy;
}

uint8_t I2C_PA7PA8_Write(uint8_t dev_addr_7bit, const uint8_t *data, uint16_t len)
{
    I2C_ErrorDef err;

    if ((data == 0) || (len == 0U))
    {
        return 0U;
    }

    s_i2cPa7Pa8Busy = 1U;
    err = I2C_MasterSendDataToSlave(CW_I2C1,
                                    (uint8_t)(dev_addr_7bit << 1),
                                    (uint8_t *)data,
                                    (uint32_t)len);
    s_i2cPa7Pa8Busy = 0U;

    return (err == I2C_NO_ERROR) ? 1U : 0U;
}

uint8_t I2C_PA7PA8_WriteRead(uint8_t dev_addr_7bit,
                             const uint8_t *wdata,
                             uint16_t wlen,
                             uint8_t *rdata,
                             uint16_t rlen)
{
    uint16_t write_index = 0U;
    uint16_t read_index = 0U;
    uint8_t state;
    uint8_t read_phase = 0U;
    uint8_t result = 0U;
    uint32_t timeout = I2C_TIMEOUT;

    if ((wdata == 0) || (wlen == 0U) || (rdata == 0) || (rlen == 0U))
    {
        return 0U;
    }

    s_i2cPa7Pa8Busy = 1U;
    I2C_ClearIrq(CW_I2C1);
    I2C_GenerateSTART(CW_I2C1, ENABLE);

    while (timeout != 0U)
    {
        while ((timeout != 0U) && (I2C_GetIrq(CW_I2C1) == 0U))
        {
            timeout--;
        }
        if (timeout == 0U)
        {
            break;
        }

        state = I2C_GetState(CW_I2C1);
        switch (state)
        {
        case 0x08U:
        case 0x10U:
            I2C_GenerateSTART(CW_I2C1, DISABLE);
            I2C_Send7bitAddress(CW_I2C1,
                                (uint8_t)(dev_addr_7bit << 1),
                                (read_phase != 0U) ? I2C_Direction_Receiver : I2C_Direction_Transmitter);
            timeout = I2C_TIMEOUT;
            break;

        case 0x18U:
        case 0x28U:
            if (write_index < wlen)
            {
                I2C_SendData(CW_I2C1, wdata[write_index]);
                write_index++;
            }
            else
            {
                read_phase = 1U;
                I2C_GenerateSTART(CW_I2C1, ENABLE);
            }
            timeout = I2C_TIMEOUT;
            break;

        case 0x40U:
            I2C_AcknowledgeConfig(CW_I2C1, (rlen > 1U) ? ENABLE : DISABLE);
            timeout = I2C_TIMEOUT;
            break;

        case 0x50U:
            rdata[read_index] = I2C_ReceiveData(CW_I2C1);
            read_index++;
            if (read_index == (uint16_t)(rlen - 1U))
            {
                I2C_AcknowledgeConfig(CW_I2C1, DISABLE);
            }
            timeout = I2C_TIMEOUT;
            break;

        case 0x58U:
            rdata[read_index] = I2C_ReceiveData(CW_I2C1);
            read_index++;
            result = (read_index == rlen) ? 1U : 0U;
            I2C_GenerateSTOP(CW_I2C1);
            I2C_ClearIrq(CW_I2C1);
            s_i2cPa7Pa8Busy = 0U;
            return result;

        case 0x20U:
        case 0x30U:
        case 0x38U:
        case 0x48U:
            timeout = 0U;
            break;

        default:
            break;
        }

        I2C_ClearIrq(CW_I2C1);
    }

    I2C_GenerateSTOP(CW_I2C1);
    I2C_AcknowledgeConfig(CW_I2C1, DISABLE);
    I2C_ClearIrq(CW_I2C1);
    s_i2cPa7Pa8Busy = 0U;
    return result;
}

void sub_mcu_after_wakeup(void)
{
    SYSCTRL_Configuration();
    GPIO_Configuration();
    SoftI2C_PB_Init();
    DISP_TimerInit();
#if !SOFT_I2C_PB_TEST_MODE
    I2C1_GPIO_Configuration();
    I2C_Configuration();
#endif
    PB04_OutputLowConfig();
    IWDT_SetPeriod(IWDT_2_SECS);
}

static void SYSCTRL_Configuration(void)
{
    SYSCTRL_HSI_Enable(HSIOSC_DIV);
    __SYSCTRL_GPIOA_CLK_ENABLE();
    __SYSCTRL_GPIOB_CLK_ENABLE();
    __SYSCTRL_FLASH_CLK_ENABLE();
    FLASH_SetLatency(FLASH_Latency_1);
    __SYSCTRL_I2C_CLK_ENABLE();
    __SYSCTRL_UART2_CLK_DISABLE();
    __SYSCTRL_IWDT_CLK_ENABLE();
#if USE_PA06_BAT_ADC
    __SYSCTRL_ADC_CLK_ENABLE();
#else
    __SYSCTRL_ADC_CLK_DISABLE();
#endif
    __SYSCTRL_RTC_CLK_ENABLE();
}

static void GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    GPIO_GPIO2RST();
    //SYSCTRL_SWDIO_Config(SYSCTRL_SWDIODIS);

    PA05_AFx_GPIO();
    GPIO_InitStructure.Pins = KEY_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_InitStructure.IT = GPIO_IT_FALLING;
    GPIO_Init(KEY_GPIO_PORT, &GPIO_InitStructure);
    NVIC_ClearPendingIRQ(GPIOA_IRQn);
    NVIC_EnableIRQ(GPIOA_IRQn);

    PA02_DIGTAL_ENABLE();//1
    PA03_DIGTAL_ENABLE();//4
    PA04_DIGTAL_ENABLE();//5
    PB00_DIGTAL_ENABLE();//2
    PB01_DIGTAL_ENABLE();//3
//    PB02_DIGTAL_ENABLE();//
//    PB03_DIGTAL_ENABLE();

    GPIO_ConfigOutput(LED1_GPIO_PORT, LED1_GPIO_PIN, GPIO_Pin_RESET);
    GPIO_ConfigOutput(LED2_GPIO_PORT, LED2_GPIO_PIN, GPIO_Pin_RESET);
    GPIO_ConfigOutput(LED3_GPIO_PORT, LED3_GPIO_PIN, GPIO_Pin_RESET);
    GPIO_ConfigOutput(LED4_GPIO_PORT, LED4_GPIO_PIN, GPIO_Pin_RESET);
    GPIO_ConfigOutput(LED5_GPIO_PORT, LED5_GPIO_PIN, GPIO_Pin_RESET);

    GPIO_ConfigOutput(USB_EN_GPIO_PORT, USB_EN_GPIO_PIN, GPIO_Pin_SET);
    GPIO_ConfigOutput(PB03_GPIO_PORT, PB03_GPIO_PIN, GPIO_Pin_RESET);

    UnusedBatAdcPin_LowPowerConfig();

    PB04_OutputLowConfig();

    UnusedOscPins_LowPowerConfig();
}

static void UnusedOscPins_LowPowerConfig(void)
{
#if !USE_EXTERNAL_OSC_PA00_PA01
    PA00_AFx_GPIO();
    PA01_AFx_GPIO();
    GPIO_SET_ANALOG_INPUT(PA00);
    GPIO_SET_ANALOG_INPUT(PA01);
#endif
}

static void UnusedBatAdcPin_LowPowerConfig(void)
{
    PA06_AFx_GPIO();
    GPIO_SET_ANALOG_INPUT(PA06);
}

static void DisplayPins_LowPowerConfig(void)
{
    PA02_AFx_GPIO();
    PA03_AFx_GPIO();
    PA04_AFx_GPIO();
    PB00_AFx_GPIO();
    PB01_AFx_GPIO();

    GPIO_SET_ANALOG_INPUT(PA02);
    GPIO_SET_ANALOG_INPUT(PA03);
    GPIO_SET_ANALOG_INPUT(PA04);
    GPIO_SET_ANALOG_INPUT(PB00);
    GPIO_SET_ANALOG_INPUT(PB01);
}

static void PB04_OutputLowConfig(void)
{
    __SYSCTRL_UART2_CLK_DISABLE();
    PB04_AFx_GPIO();
    PB04_DIGTAL_ENABLE();
    PB04_PUR_DISABLE();
    PB04_PUSHPULL_ENABLE();
    PB04_DIR_OUTPUT();
    PB04_SETLOW();
}

static void I2CPins_LowPowerConfig(void)
{
#if SLEEP_LOW_POWER_I2C_PINS
    GPIO_SET_HIGH_AND_ANALOG_INPUT(PA07);
    GPIO_SET_HIGH_AND_ANALOG_INPUT(PA08);
    GPIO_SET_HIGH_AND_ANALOG_INPUT(PB05);
    GPIO_SET_HIGH_AND_ANALOG_INPUT(PB06);
#endif
}

static void ExternalEnable_LowPowerConfig(void)
{
#if SLEEP_TEST_USB_EN_OFF
    PB02_AFx_GPIO();
    PB02_DIGTAL_ENABLE();
    PB02_PUR_DISABLE();
    PB02_PUSHPULL_ENABLE();
    PB02_DIR_OUTPUT();
    PB02_SETLOW();
#elif SLEEP_TEST_USB_EN_ANALOG
    PB02_AFx_GPIO();
    GPIO_SET_ANALOG_INPUT(PB02);
#endif
}

static void AnalogPeripherals_LowPowerConfig(void)
{
    __SYSCTRL_ADC_CLK_ENABLE();
    ADC_SoftwareStartConvCmd(DISABLE);
    ADC_Disable();
    ADC_DeInit();
    __SYSCTRL_ADC_CLK_DISABLE();
 
/*      __SYSCTRL_VC_CLK_ENABLE();
    VC_DeInit();
    __SYSCTRL_VC_CLK_DISABLE();   */
}

static void GPIOClock_LowPowerConfig(void)
{
    __SYSCTRL_UART1_CLK_DISABLE();
    __SYSCTRL_SPI_CLK_DISABLE();
    __SYSCTRL_ATIM_CLK_DISABLE();
    __SYSCTRL_GTIM1_CLK_DISABLE();
    __SYSCTRL_LPTIM_CLK_DISABLE();
    __SYSCTRL_CRC_CLK_DISABLE();

#if SLEEP_TEST_SWDIO_DISABLE
    SYSCTRL_SWDIO_Config(SYSCTRL_SWDIODIS);
#endif

#if SLEEP_TEST_GPIOB_CLK_OFF
    __SYSCTRL_GPIOB_CLK_DISABLE();
#endif
#if SLEEP_TEST_GPIOA_CLK_OFF
    __SYSCTRL_GPIOA_CLK_DISABLE();
#endif
}

#if !SOFT_I2C_PB_TEST_MODE
static void I2C1_GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    PA07_AFx_I2C1SDA();
    PA08_AFx_I2C1SCL();
    GPIO_InitStructure.Pins = I2C1_SCL_GPIO_PIN | I2C1_SDA_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_Init(I2C1_SCL_GPIO_PORT, &GPIO_InitStructure);
    //PA07_PUR_ENABLE();
    //PA08_PUR_ENABLE();
}

static void I2C_Configuration(void)
{
    I2C_InitTypeDef I2C_InitStruct = {0};

    I2C_InitStruct.PCLK_Freq = CPU_Freq;
    I2C_InitStruct.I2C_SCL_Freq = 100000U;
    I2C_InitStruct.I2C_SDA_Source = I2C_SDA_SRC_GPIO;
    I2C_InitStruct.I2C_SCL_Source = I2C_SCL_SRC_GPIO;

    I2C1_DeInit();
    I2C_Master_Init(CW_I2C1, &I2C_InitStruct);
    I2C_Cmd(CW_I2C1, ENABLE);
}
#endif

#if USE_PA06_BAT_ADC
static void ADC_Configuration(void)
{
    ADC_InitTypeDef ADC_InitStructure = {0};

    ADC_InitStructure.ADC_ClkDiv = ADC_Clk_Div4;
    ADC_InitStructure.ADC_ConvertMode = ADC_ConvertMode_Continuous;
    ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to1;
    ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputCH6;
    ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime70Clk;
    ADC_InitStructure.ADC_IN1.ADC_InputChannel = ADC_InputVref1P2;
    ADC_InitStructure.ADC_IN1.ADC_SampTime = ADC_SampTime70Clk;

    ADC_Init(&ADC_InitStructure);
    CW_ADC->ICR = 0x00;
    ADC_Enable();
    ADC_SoftwareStartConvCmd(ENABLE);
}
#endif

static void RTC_Configuration(void)
{
    RTC_InitTypeDef RTC_InitStruct = {0};

    SYSCTRL_LSI_Enable();

    RTC_InitStruct.RTC_ClockSource = RTC_RTCCLK_FROM_LSI;
    RTC_InitStruct.TimeStruct.Second = 0x00U;
    RTC_InitStruct.TimeStruct.Minute = 0x00U;
    RTC_InitStruct.TimeStruct.Hour = 0x00U;
    RTC_InitStruct.TimeStruct.H24 = RTC_HOUR24;
    RTC_InitStruct.DateStruct.Day = 0x01U;
    RTC_InitStruct.DateStruct.Month = 0x01U;
    RTC_InitStruct.DateStruct.Year = 0x26U;
    RTC_InitStruct.DateStruct.Week = 1U;
    RTC_Init(&RTC_InitStruct);
    RTC_SetClockSource(RTC_RTCCLK_FROM_LSI);
    RTC_Cmd(ENABLE);

    RTC_AWTCmd(DISABLE);
    RTC_AWT_RawConfig(RTC_AWTSOURCE_FROM_RTCCLK_16, RTC_AWT_PERIOD_TICKS);
    RTC_ClearITPendingBit(RTC_IT_AWTIMER);
    RTC_ITConfig(RTC_IT_AWTIMER, ENABLE);
    NVIC_ClearPendingIRQ(RTC_IRQn);
    NVIC_EnableIRQ(RTC_IRQn);
    RTC_AWTCmd(ENABLE);
}

static void RTC_AWT_RawConfig(uint8_t source, uint16_t arr)
{
    RTC_UNLOCK();

    if (IS_RTC_START())
    {
        CW_RTC->CR1_f.ACCESS = 1U;
        while (!CW_RTC->CR1_f.WINDOW)
        {
        }
    }

    CW_RTC->CR2 = (uint32_t)((CW_RTC->CR2 & ~0x07UL) | ((uint32_t)source & 0x07UL));
    CW_RTC->AWTARR = arr;

    CW_RTC->CR1_f.ACCESS = 0U;
    RTC_LOCK();
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
    (void)file;
    (void)line;
}
#endif
