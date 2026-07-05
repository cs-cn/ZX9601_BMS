/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 CW.
  * All rights reserved.</center></h2>
  *
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif
// ==================== APP 配置区  ===================
#define  __DEBUG_LOG        1
#define  __DEBUG_LOG_comm   0

#define C_OT_sleep     5000                         //超时休眠时间
// ====================================================


// ==================== 系统时钟 配置区 ===============
#define HSIOSC_DIV   SYSCTRL_HSIOSC_DIV4               //系统时钟12M
#define CPU_Freq     12000000
// ====================================================

// ==================== IO 配置区 =====================
#define  SET_OC_PIN_H()              GPIO_WritePin(CW_GPIOB, GPIO_PIN_3, GPIO_Pin_SET)
#define  SET_OC_PIN_L()              GPIO_WritePin(CW_GPIOB, GPIO_PIN_3, GPIO_Pin_RESET)

#define  SET_OD_PIN_H()              GPIO_WritePin(CW_GPIOB, GPIO_PIN_2, GPIO_Pin_SET)
#define  SET_OD_PIN_L()              GPIO_WritePin(CW_GPIOB, GPIO_PIN_2, GPIO_Pin_RESET)

// ====================================================


// ==================== I2C 配置区  ===================
#define I2C_SLAVEADDRESS          0xC2                  //从机地址
#define I2C_SLAVEADDRESS_OTHER1   0xC2
#define I2C_SLAVEADDRESS_OTHER2   0xC2

#define  I2C1_SCL_GPIO_PORT       CW_GPIOA
#define  I2C1_SCL_GPIO_PIN        GPIO_PIN_1            //如果改动口线则GPIO初始化代码需要做同步修改
#define  I2C1_SDA_GPIO_PORT       CW_GPIOA
#define  I2C1_SDA_GPIO_PIN        GPIO_PIN_0            //如果改动口线则GPIO初始化代码需要做同步修改
// ====================================================


// ==================== UART 配置区  ==================
//UARTx
#define  DEBUG_UARTx                   CW_UART1
#define  DEBUG_UART_CLK                SYSCTRL_APB1_PERIPH_UART1
#define  DEBUG_UART_APBClkENx          SYSCTRL_APBPeriphClk_Enable1
#define  DEBUG_UART_BaudRate           115200
//#define  DEBUG_UART_UclkFreq         12000000

//UARTx GPIO
#define  DEBUG_UART_GPIO_CLK           (SYSCTRL_AHB_PERIPH_GPIOA)
#define  DEBUG_UART_TX_GPIO_PORT       CW_GPIOA
#define  DEBUG_UART_TX_GPIO_PIN        GPIO_PIN_6
#define  DEBUG_UART_RX_GPIO_PORT       CW_GPIOA
#define  DEBUG_UART_RX_GPIO_PIN        GPIO_PIN_5

//GPIO AF
#define  DEBUG_UART_AFTX               PA06_AFx_UART1TXD()
#define  DEBUG_UART_AFRX               PA05_AFx_UART1RXD()
// ====================================================


// ==================== NTC 配置区 ====================
#define R0        100000.0f   // NTC 25℃电阻
#define B         3950.0f     // B值
#define T0        298.15f     // 25℃ 对应的绝对温度（25+273.15 K）
#define R_PULL    510000.0f   // 上拉电阻
#define ADC_MAX   4095.0f     // 12位ADC
#define R_SHORT   2000        // 短路阻值(约150℃，低于该阻值，以改阻值计算)
// ====================================================


/* Includes ------------------------------------------------------------------*/

#include "system_cw32l010.h"
#include "interrupts_cw32l010.h"
#include "cw32l010_sysctrl.h"
#include "cw32l010_uart.h"
#include "cw32l010_i2c.h"
#include "cw32l010_gpio.h"
#include "cw32l010_iwdt.h"
#include "cw32l010_adc.h"
#include "cw32l010_systick.h"
#include "cw32l010_flash.h"
#include "cw32l010_rtc.h"

#include "mcu_config.h"
#include "BMS.h"

#include <stdio.h>


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* USER CODE END Includes */

void I2c1EepromReadWriteInterruptFunction(void);


/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
/* USER CODE END ET */


/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
/* USER CODE END EC */


/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */
/* USER CODE END EM */


/* Exported functions prototypes ---------------------------------------------*/
/* USER CODE BEGIN EFP */
/* USER CODE END EFP */


/* Private defines -----------------------------------------------------------*/
/* USER CODE BEGIN Private defines */
/* USER CODE END Private defines */
extern uint8_t  systick_1ms;
extern uint16_t Cnt_time_to_sleep;
extern uint8_t  gWakeUp_by_RTC;
extern uint8_t  gWakeUp_by_I2C;
extern uint8_t  gWakeUp_by_VC1;
extern uint8_t  gWakeUp_by_VC2;
extern uint8_t  gWakeUp_by_LVD;
extern uint8_t  gBMS_ST;
extern uint8_t  gUvChargeOdAllow;   /* 欠压充电时是否允许旁路打开 OD */

extern uint16_t cal_vref;
extern uint16_t BAT_V;
extern uint16_t BAT_I;
extern uint16_t NTC_T;
extern uint16_t ERR_num;
extern uint16_t gLatestPercent;      /* F0 容量信息读写使用的最新电量 */
extern uint16_t gLatestCycleCount;   /* F0 容量信息读写使用的最新循环次数 */

void sub_restore_cap_info_state(void);
uint8_t sub_write_cap_info_record(uint16_t percent, uint16_t cycleCount);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT CW *****END OF FILE****/
