/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    interrupts.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  */
/* USER CODE END Header */

#include "..\inc\main.h"
#include "..\inc\disp.h"
#include "cw32l010_btim.h"
#include "interrupts_cw32l010.h"

void NMI_Handler(void)
{
}

void HardFault_Handler(void)
{
    while (1)
    {
    }
}

void SVC_Handler(void)
{
}

void PendSV_Handler(void)
{
}

void WDT_IRQHandler(void)
{
}

void LVD_IRQHandler(void)
{
}

void RTC_IRQHandler(void)
{
    if (RTC_GetITState(RTC_IT_AWTIMER) != RESET)
    {
        RTC_ClearITPendingBit(RTC_IT_AWTIMER);
        gWakeUp_by_RTC = 1U;
    }
}

void FLASHRAM_IRQHandler(void)
{
}

void SYSCTRL_IRQHandler(void)
{
}

void GPIOA_IRQHandler(void)
{
    gWakeUp_by_Key = 1U;
    GPIOA_INTFLAG_CLR(KEY_GPIO_PIN);
}

void GPIOB_IRQHandler(void)
{
}

void ADC_IRQHandler(void)
{
    CW_ADC->ICR = 0x00;
}

void ATIM_IRQHandler(void)
{
}

void VC1_IRQHandler(void)
{
}

void VC2_IRQHandler(void)
{
}

void GTIM1_IRQHandler(void)
{
}

void LPTIM_IRQHandler(void)
{
}

void BTIM1_IRQHandler(void)
{
    if (BTIM_GetITStatus(CW_BTIM1, BTIM_IT_UPDATE) != RESET)
    {
        BTIM_ClearITPendingBit(CW_BTIM1, BTIM_IT_UPDATE);
        LED_Scan();
    }
}

void BTIM2_IRQHandler(void)
{
}

void BTIM3_IRQHandler(void)
{
}

void I2C1_IRQHandler(void)
{
}

void SPI1_IRQHandler(void)
{
}

void UART1_IRQHandler(void)
{
}

void UART2_IRQHandler(void)
{
}

void CLKFAULT_IRQHandler(void)
{
}

