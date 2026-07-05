#include "device.h"

#if IO_LOG_EN
#define _putc(c) log_gpio_put_char(IO_LOG_PIN, c)
#define _puts(s) (void)(s)
#else
#define _putc(c) hal_uart_put_char(LOG_UART, c)
#define _puts(s) hal_uart_put_string(LOG_UART, s)
#endif

/**
 * @brief 简化的打印函数，支持%d、%x、%s格式化输出
 *
 * @param format 打印格式字符串
 * @param args 打印参数
 */
void log_print(const char* format, va_list args) {
    char BlankChar, SignChar;
    int CharPitch;
    char ArgBuf[16];

    for (; *format != 0; format++) {
        if (*format != '%')
            _putc(*format);
        else {
            format++;
            CharPitch = 0;
            if (*format == '0') {
                BlankChar = '0';
                format++;
            } else
                BlankChar = ' ';

            for (; *format >= '0' && *format < '9'; format++) {
                CharPitch *= 10;
                CharPitch += (*format - '0');
            }

            if (*format == 'd') {
                int Value = va_arg(args, int);
                int ArgLen = 0;
                if (Value < 0) {
                    SignChar = '-';
                    Value *= -1;
                    CharPitch -= 1;
                } else
                    SignChar = '+';
                do {
                    ArgBuf[ArgLen++] = (char)((Value % 10) + '0');
                } while (Value /= 10);
                CharPitch -= ArgLen;
                if ((BlankChar == '0') && (SignChar == '-'))
                    _putc(SignChar);
                for (; CharPitch > 0; CharPitch--)
                    _putc(BlankChar);
                if ((BlankChar == ' ') && (SignChar == '-'))
                    _putc(SignChar);
                for (; ArgLen > 0; ArgLen--)
                    _putc(ArgBuf[ArgLen - 1]);
                // continue;
            }
            if ((*format == 'x') || (*format == 'X')) {
                unsigned Value = va_arg(args, unsigned);
                int ArgLen = 0;
                do {
                    ArgBuf[ArgLen] = Value & 0xf;
                    if (ArgBuf[ArgLen] < 10)
                        ArgBuf[ArgLen++] += '0';
                    else
                        ArgBuf[ArgLen++] += (*format - 23 - 10);
                } while (Value >>= 4);
                CharPitch -= ArgLen;
                for (; CharPitch > 0; CharPitch--)
                    _putc(BlankChar);
                for (; ArgLen > 0; ArgLen--)
                    _putc(ArgBuf[ArgLen - 1]);
                continue;
            }

            if (*format == 's') {
                char* s = va_arg(args, char*);
                for (; *s; s++)
                    _putc(*s);
                continue;
            }
            if (*format == '%') {
                _putc('%');
                continue;
            }
        }
    }
}

/**
 * @brief 可变参的打印函数
 *
 * @param format 打印格式字符串
 */
void log_printf(const char* format, ...) {
    va_list args;

    va_start(args, format);
    log_print(format, args);
    va_end(args);
}

/**
 * @brief 字符串打印函数
 *
 * @param string 打印字符串
 */
void log_printf_string(char* string) {
    _puts(string);
}

static inline void short_delay(uint32_t usec) {
    volatile uint32_t t = usec;
    while (t--) {
        __NOP();
    }
}

/**
 * @brief 使用GPIO模拟UART输出
 *
 * @param pin 输出的GPIO Pin脚
 * @param ch 打印的字符
 */
void log_gpio_put_char(GPIO_PIN pin, char ch) {
    uint16_t chr = ((uint16_t)ch << 1) | 0x200; // add 1bit start and 1bit stop
    hal_gpio_mode(pin, GPIO_MODE_OUTPUT);
    __disable_irq();
    for (uint8_t i = 0; i < 10; i++) {
        short_delay(5); // 115200
        if (chr & 0x01) {
            hal_gpio_output(pin, ENABLE);
        } else {
            hal_gpio_output(pin, DISABLE);
        }
        chr >>= 1;
    }
    __enable_irq();
}
