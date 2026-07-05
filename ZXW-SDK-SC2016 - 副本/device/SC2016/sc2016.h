#ifndef __SC2016_H__
#define __SC2016_H__

/// -----------------------------------------------------------------
///                      System Clock
/// -----------------------------------------------------------------
#define CPU_FREQ                12000000UL   /**< 12M */
#define HCLK_FREQ               24000000UL   /**< 24M */
#define LCLK_FREQ               375000UL     /**< 375K */
#define IIC_M_FREQ              12000000UL   /**< 12M */
#define IIC_ML_FREQ             24000000UL   /**< 24M */

/// -----------------------------------------------------------------
///                      System Clock
/// -----------------------------------------------------------------
#define NVM_SIZE                0x20000     /**< 128K FLASH */

/// -----------------------------------------------------------------
///                      Core Config
/// -----------------------------------------------------------------
#define __CM0_REV               0       /*!< Core Revision r0p0                            */
#define __MPU_PRESENT           0       /*!< STM32F0xx do not provide MPU                  */
#define __NVIC_PRIO_BITS        2       /*!< STM32F0xx uses 2 Bits for the Priority Levels */
#define __Vendor_SysTickConfig  0       /*!< Set to 1 if different SysTick Config is used  */

typedef enum IRQn {
    /* ----------------------  Cortex-M0 Processor Exceptions Numbers ------------------*/
    NonMaskableInt_IRQn     = -14,    /*!< 2 Non Maskable Interrupt           */
    HardFault_IRQn          = -13,    /*!< 3 Cortex-M0 Hard Fault Interrupt   */
    SVC_IRQn                = -5,     /*!< 11 Cortex-M0 SV Call Interrupt     */
    PendSV_IRQn             = -2,     /*!< 14 Cortex-M0 Pend SV Interrupt     */
    SysTick_IRQn            = -1,     /*!< 15 Cortex-M0 System Tick Interrupt */

    /* ----------------------  SmartL Specific Interrupt Numbers  --------------------- */
    TIM0_IRQn               = 0,      /*  0:  TIM0    */
    TIM1_IRQn               = 1,      /*  1:  TIM1    */
    TIM2_IRQn               = 2,      /*  2:  TIM2    */
    TPWM_IRQn               = 3,      /*  3:  TPWM    */
    WDT_IRQn                = 4,      /*  4:  WDT     */
    UART0_IRQn              = 5,      /*  5:  UART0   */
    UART1_IRQn              = 6,      /*  6:  UART1   */
    UART2_IRQn              = 7,      /*  7:  UART2   */
    IIC_ML_IRQn             = 8,      /*  8:  IIC_ML  */
    IIC_M0_IRQn             = 9,      /*  9:  IIC_M0  */
    IIC_M1_IRQn             = 10,     /* 10:  IIC_M1  */
    PD0_IRQn                = 11,     /* 11:  PD0     */
    PD1_IRQn                = 12,     /* 12:  PD1     */
    AFCP0_IRQn              = 13,     /* 13:  AFCP0   */
    AFCP1_IRQn              = 14,     /* 14:  AFCP1   */
    IIC_S_IRQn              = 15,     /* 15:  IIC_S   */
    DGPIO_IRQn              = 16,     /* 16:  DGPIO   */
    FLASH_IRQn              = 17,     /* 17:  FLASH   */
    ANA_IRQn                = 18,     /* 18:  ANA     */
    DPDM0_IRQn              = 19,     /* 19:  DPDM0   */
    DPDM1_IRQn              = 20,     /* 20:  DPDM1   */
    DUMMY0_IRQn             = 21,     /* 21:  DUMMY0  */
    DUMMY1_IRQn             = 22,     /* 22:  DUMMY1  */
} IRQn_Type;

//-------------std lib related hearders-------------//
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
//---------------core related hearders-------------//
#include "core_cm0.h"
//---------------mcu related hearders-------------//
#include "sc2016_d_registers.h"
#include "misc.h"

/**
 * 微秒延时函数
 * @param usec us
 */
static inline void udelay(uint32_t usec) {
    __IO uint32_t t = (usec * (CPU_FREQ / 1000000)) >> 3;
    while (t--) {
        // __NOP();
    }
}

#endif
