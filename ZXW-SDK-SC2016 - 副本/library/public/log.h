#ifndef __LOG_H__
#define __LOG_H__

#include <stdio.h>
#include <stdarg.h>
#include "device.h"

#define LOG_UART 2
#define NEWLINE  "\r\n"

#if (LOG_EN)
#define PRINT(level, fmt, ...)                                           \
    do {                                                                 \
        if ((level & (LOG_ENABLE_MODULE | LOG_ENABLE_LEVEL)) == level) { \
            log_printf(fmt, ##__VA_ARGS__);                              \
        }                                                                \
    } while (0)

#define PRINT_LINE(level, fmt, ...)                                      \
    do {                                                                 \
        if ((level & (LOG_ENABLE_MODULE | LOG_ENABLE_LEVEL)) == level) { \
            log_printf(fmt, ##__VA_ARGS__);                              \
            log_printf_string(NEWLINE);                                  \
        }                                                                \
    } while (0)

#define PRINT_STR(level, string)                                         \
    do {                                                                 \
        if ((level & (LOG_ENABLE_MODULE | LOG_ENABLE_LEVEL)) == level) { \
            log_printf_string(string);                                   \
        }                                                                \
    } while (0)

#define PRINT_POSITION  PRINT((LOG_APP|INFO), "[%s]-%d"NEWLINE, __func__, __LINE__)
#else
#define PRINT(level, fmt, ...)
#define PRINT_LINE(level, fmt, ...)
#define PRINT_STR(level, string)
#define PRINT_POSITION
#endif

typedef enum {
    NONE  = 0,
    ERR   = BIT(0),
    DEBUG = BIT(1),
    INFO  = BIT(2),
    FULL  = BIT(3)
} LOG_LEVEL;

typedef enum {
    LOG_TYPEC   = BIT(4),
    LOG_PD      = BIT(5),
    LOG_DPDM    = BIT(6),
    LOG_AFCP    = BIT(7),
    LOG_VOOC    = BIT(8),
    LOG_UFCS    = BIT(9),
    LOG_PORT    = BIT(11),
    LOG_POWER   = BIT(11),
    LOG_PROTECT = BIT(12),
    LOG_SLEEP   = BIT(13),
    LOG_DRIVER  = BIT(14),
    LOG_LIB     = BIT(15),
    LOG_APP     = BIT(16),

    LOG_KEY      = BIT(17),
    LOG_DISPLAY  = BIT(18),
    LOG_IICS     = BIT(19),
    LOG_IICM     = BIT(20),
    LOG_DCDC     = BIT(21),

    LOG_SETTINGS     = BIT(22),
} LOG_MODULE;

/**
 * @brief 简化的打印函数，支持%d、%x、%s格式化输出
 *
 * @param format 打印格式字符串
 * @param args 打印参数
 */
void log_print(const char* format, va_list args);

/**
 * @brief 可变参的打印函数
 *
 * @param format 打印格式字符串
 */
void log_printf(const char* format, ...);

/**
 * @brief 字符串打印函数
 *
 * @param string 打印字符串
 */
void log_printf_string(char* string);

/**
 * @brief 使用GPIO模拟UART输出
 *
 * @param pin 输出的GPIO Pin脚
 * @param ch 打印的字符
 */
void log_gpio_put_char(GPIO_PIN pin, char ch);

#endif
