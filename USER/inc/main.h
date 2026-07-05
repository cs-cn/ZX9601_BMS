/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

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

#include "board_config.h"
#include "feature_config.h"
#include "timing_config.h"

#define I2C1_SCL_GPIO_PORT      CW_GPIOA
#define I2C1_SCL_GPIO_PIN       GPIO_PIN_8
#define I2C1_SDA_GPIO_PIN       GPIO_PIN_7

#include "mcu_config.h"
#include "BMS8570.h"
#include "USB6270.h"
#include "soft_i2c_pb.h"

extern volatile uint8_t systick_1ms;
extern volatile uint8_t gWakeUp_by_Key;
extern volatile uint8_t gWakeUp_by_RTC;

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

