#ifndef __ALL_H
#define __ALL_H


#include "config.h"
#include "device.h"
#include "public.h"
#include "protocol.h"
#include "ports.h"
#include "power.h"
#include "sleep.h"
#include "dpdm.h"
#include "crc.h"
#include "log.h"

#include "sys_api.h"
#include "protocol_app.h"
#include "iicm_app.h"

#if ENABLE_IICS_APP
#include "iics_app.h"
#endif

#include "other.h"

#include "settings_app.h"
#include "pid.h"
#include "power_allocation.h"

#include "afcp_api.h"
#include "ufcs_api.h"

#include "main.h"

#if ENABLE_USER_KEY
#include "user_key.h"
#endif

#include "user_pdo_set.h"
#include "user_other.h"
#include "user_ntc.h"


#include "user_middleware_api.h"

#include "user_port_power_binding.h"
#include "user_port_mos_manger.h"
#include "user_port_actual_power.h"

#include "user_sys_charge.h"
#include "user_init.h"

#if ENABLE_USER_DISPLAY
#include "user_display.h"
#endif

#if ENABLE_USER_NTC
#include "user_ntc.h"
#endif

#if ENABLE_USER_CAPACITY
#include "user_capacity.h"
#endif

#if ENABLE_POWER_ALLOCATION
#include "user_port_power_allocation.h"
#endif

#if ENABLE_SOFT_PROJECT
#include "user_protect.h"
#endif


#if ENABLE_PORT_BYPASS
#include "user_port_bypass.h"
#endif 

#if ENABLE_DEBUG_MODE
#include "user_debug.h"
#endif

#if ENABLE_PORT_SELF_INSERTION
#include "user_port_self_insertion.h"
#endif

#if ENABLE_USER_UART
#include "user_uart.h"
#endif

#if ENABLE_USER_I2C_SOFT
#include "user_i2c_soft.h"
#endif

#if ENABLE_USER_WIRELESS
#include "user_wireless.h"
#endif


#if ENABLE_USER_TFT_UART
#include "user_tft_uart.h"
#endif

#if ENABLE_USER_TFT_IIC
#include "user_tft_iic.h"
#endif

#if ENABLE_DPDM_UART
#include "user_dpdm_uart.h"
#endif

#if ENABLE_USER_PWM_LED
#include "user_pwm_led.h"
#endif

#include "user_assert.h"
#include "user_algorithm_library.h"


#if ENABLE_8580_BMS
#include "user_8580_bms.h"
#endif

#if ENABLE_8570_BMS
#include "user_8570_bms.h"
#endif


#if ENABLE_DPDM_IICS
#include "user_dpdm_iics.h"
#endif



#include "user_crc8.h"
#endif
