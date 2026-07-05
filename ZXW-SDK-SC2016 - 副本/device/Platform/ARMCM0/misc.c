/**
 * @file   misc.c
 * @author  <software@southchip>
 * @date   Tue Mar  9 13:38:35 2021
 * @brief  Copyright ©2018-2021 Southchip Semiconductor Technology(Shanghai) Co., Ltd.
 */
#include "device.h"

void SystemInit(void) {
    // hal_iic_s_init(IIC_S_SRAM, 0x60);
}

/**
 * @brief Chip init, enable interrupts and exceptions，set stack bottom to 0xdeadbeef
 *
 * @param stack_limit stack bottom pointer
 */
void chip_init(uint32_t* stack_limit) {
}

/**
 * The PC jumps 0 to reset the system.
 * Similar to NVIC_SystemReset
 */
void soft_reset(void) {
    pFunc jump_zero = NULL;
    __disable_irq();
    jump_zero();
}

/**
 * Computes the length of the string str up to, but not including the terminating null character.
 * @param str This is the string whose length is to be found.
 * @return This function returns the length of string.
 */
uint32_t slen(const char *str) {
    register const char *s;
    for (s = str; *s; ++s);
    return (s - str);
}

/**
 * Copies the string pointed to, by src to dest.
 * @param dest This is the pointer to the destination array where the content is to be copied.
 * @param src This is the string to be copied.
 * @return This returns a pointer to the destination string dest.
 */
char *strcpy(register char *dest, register const char *src) {
    char *save = dest;
    for (; *src; ++src, ++dest) {
        *dest = *src;
    }
    return (save);
}

/**
 * copies the character c (an unsigned char) to the
 * first n characters of the unsigned char pointed to,
 * by the argument ptr.
 * @param ptr This is a pointer to the block of memory to fill.
 * @param c This is the value to be set.
 * @param n This is the number of bytes to be set to the value.
 */
void memset8(uint8_t *ptr, uint8_t c, uint32_t n) {
    while (n--)
        *ptr++ = c;
}

/**
 * copies the character c (an unsigned int) to the
 * first n characters of the unsigned int pointed to,
 * by the argument ptr.
 * @param ptr This is a pointer to the block of memory to fill.
 * @param c This is the value to be set.
 * @param n This is the number of bytes to be set to the value.
 */
void memset32(uint32_t *ptr, uint32_t c, uint32_t n) {
    while (n--)
        *ptr++ = c;
}

/**
 * copies n characters from memory area src to memory area dest.
 * @param dest This is pointer to the destination array where
 *             the content is to be copied, type-casted to
 *             a pointer of type unsigned char*.
 * @param src This is pointer to the source of data to be copied,
 *            type-casted to a pointer of type unsigned char*.
 * @param n This is the number of bytes to be copied.
 */
void memcpy8(uint8_t *dest, uint8_t *src, uint32_t n) {
    while (n--)
        *dest++ = *src++;
}

/**
 * copies n unsigned short from memory area src to memory area dest.
 * @param dest This is pointer to the destination array where
 *             the content is to be copied, type-casted to
 *             a pointer of type unsigned short*.
 * @param src This is pointer to the source of data to be copied,
 *            type-casted to a pointer of type unsigned short*.
 * @param n This is the number of bytes to be copied.
 */
void memcpy16(uint16_t *dest, uint16_t *src, uint32_t n) {
    while (n--)
        *dest++ = *src++;
}

/**
 * copies n unsigned int from memory area src to memory area dest.
 * @param dest This is pointer to the destination array where
 *             the content is to be copied, type-casted to
 *             a pointer of type unsigned int*.
 * @param src This is pointer to the source of data to be copied,
 *            type-casted to a pointer of type unsigned int*.
 * @param n This is the number of bytes to be copied.
 */
void memcpy32(uint32_t *dest, uint32_t *src, uint32_t n) {
    while (n--)
        *dest++ = *src++;
}

/**
 * compares the first n bytes of memory area dest and
 * memory area src.
 * @param dest This is the pointer to a block of memory.
 * @param src This is the pointer to a block of memory.
 * @param n This is the number of bytes to be compared.
 * @return if Return value = true then it indicates dest is equal to src.
 */
bool memcmp8(uint8_t *dest, uint8_t *src, uint8_t n) {
    while (n--) {
        if (*dest++ != *src++) {
            return false;
        }
    }
    return true;
}

/**
 * @brief system enter sleep mode, mcu halt
 *
 * @param level
 *   _SLEEP  : HIRC and all Peripherals clock based on HIRC stop, LIRC works.
 *   _IDLE   : HIRC works, MCU AHB and APB clock stop, Peripherals controled by PMU->CLK, LIRC works.
 *   _STANDBY: HIRC works, MCU AHB and APB clock works, Peripherals controled by PMU->CLK, LIRC works.
 */
void mcu_sleep(SLEEP_CORE level) {
    switch (level) {
        case _SLEEP:
            SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
            __WFI();
            break;
        case _IDLE:
        case _STANDBY:
        default:
            SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
            __WFI();
            break;
    }
}
