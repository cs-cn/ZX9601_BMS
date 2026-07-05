#ifndef __SC2016_WDT_H__
#define __SC2016_WDT_H__

#include "types.h"

typedef enum {
    WDT_INTR = 0,  /**< 只产生中断 */
    WDT_RST  = 1   /**< 直接复位 */
} WDT_MODE;

/**
 * @brief 使能看门狗模块
 *
 * @param time_ms 配置的看门狗的超时时间
 * @param mode 看门狗触发后的行为模式
 */
void hal_wdt_enable(uint16_t time_ms, WDT_MODE mode);

/**
 * @brief 关闭看门狗模块
 */
void hal_wdt_disable(void);

/**
 * @brief 看门狗喂狗
 */
void hal_wdt_kick(void);

#endif
