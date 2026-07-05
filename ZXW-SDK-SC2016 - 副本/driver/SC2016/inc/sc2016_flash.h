#ifndef __SC2016_FLASH_H__
#define __SC2016_FLASH_H__

#include "types.h"

#define FLASH_MAIN  0
#define FLASH_NVR   1

#define FLASH_BASE  0x50000000
#define FLASH_SIZE  0x20000
#define FLASH_START 0x00000
#define FLASH_END   (FLASH_START + FLASH_SIZE)

typedef enum {
    FLASH_1BIT_ERR = 0x01,
    FLASH_2BIT_ERR = 0x02
} FLASH_ERR_TYPE;

/**
 * @brief 擦除FLASH扇区
 *
 * @param area FLASH区域选择:
 *             FLASH_MAIN: 主FLASH区域
 *             FLASH_NVR:  NVR区域
 * @param addr 擦除起始地址
 * @param len 擦除长度
 * @retval bool 擦除结果:
 *              true:  擦除成功
 *              false: 擦除失败
 */
bool hal_flash_sector_erase(uint8_t area, uint32_t addr, uint32_t len);

/**
 * @brief 擦除整个FLASH芯片
 *
 * @retval bool 擦除结果:
 *              true:  擦除成功
 *              false: 擦除失败
 */
bool hal_flash_chip_erase(void);

/**
 * @brief 向FLASH编程数据
 *
 * @param addr 编程起始地址
 * @param buf 数据缓冲区指针
 * @param len 编程数据长度(字节)
 * @retval bool 编程结果:
 *              true:  编程成功
 *              false: 编程失败
 */
bool hal_flash_program(uint32_t addr, uint32_t *buf, uint32_t len);

/**
 * @brief 从FLASH读取数据
 *
 * @param addr 读取起始地址
 * @param buf 数据缓冲区指针
 * @param len 读取数据长度(字数)
 * @retval bool 读取结果:
 *              true:  读取成功
 *              false: 读取失败
 */
bool hal_flash_read(uint32_t addr, uint32_t *buf, uint32_t len);

/**
 * @brief 使能或禁用FLASH中断
 *
 * @param en 中断使能状态:
 *           true:  使能中断
 *           false: 禁用中断
 * @param intr 中断类型:
 *             FLASH_1BIT_ERR: 1位错误中断
 *             FLASH_2BIT_ERR: 2位错误中断
 */
void hal_flash_enable_intr(bool en, uint8_t intr);

/**
 * @brief 获取FLASH中断标志
 *
 * @return uint32_t 中断标志值
 */
uint32_t hal_flash_get_intr_flag(void);

/**
 * @brief 注册FLASH中断回调函数
 *
 * @param p_flash_cb FLASH中断回调函数指针
 */
void hal_flash_register_callback(pFunc p_flash_cb);

#endif
