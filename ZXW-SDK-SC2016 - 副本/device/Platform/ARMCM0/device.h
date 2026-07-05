#ifndef __DEVICE_H__
#define __DEVICE_H__

// 标准定义
#include "types.h"

// 芯片选择
#if defined(SC3532)

#include "sc3532.h"
#include "sc3532_registers.h"
#include "sc3532_isr.h"
#include "sc3532_driver.h"

#define NVM_SIZE 0x8000 // 32K OTP

#elif defined(SC2006)

#include "sc2006.h"
#include "sc2006_d_registers.h"
#include "sc2006_isr.h"
#include "sc2006_driver.h"

#define NVM_SIZE 0x20000 // 128K FLASH

#elif defined(SC2016)

#include "sc2016.h"
#include "sc2016_d_registers.h"
#include "sc2016_isr.h"
#include "sc2016_driver.h"

#define NVM_SIZE 0x20000 // 128K FLASH

#elif defined(SCXXXX)

#include "scxxxx.h"
#include "scxxxx_registers.h"
#include "scxxxx_isr.h"
#include "scxxxx_driver.h"

#define NVM_SIZE 0x8000 // 32K OTP

#else

#error "Chip Select Error !!!"

#endif

// 用户定义
#if !defined(SRAM_TEST)
#include "config.h"
#include "settings.h"
#endif

// LOG输出
#include "log.h"

#endif
