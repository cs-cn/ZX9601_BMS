#ifndef USER_CRC8_H
#define USER_CRC8_H

#include <stdint.h>
#include <stddef.h>  // 用于 size_t

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief CRC8 配置参数（基于多项式 x^8 + x^2 + x + 1）
 * @note 修改参数需同步更新 crc8_table（当前表仅适用于 0x07 多项式）
 */
#define CRC8_POLYNOMIAL  0x07U   ///< CRC8 多项式 (MSB omitted)
#define CRC8_INIT        0x00U   ///< 初始值
#define CRC8_XOR_OUT     0x00U   ///< 输出异或值
#define CRC8_INPUT_REF   0       ///< 输入是否反转 (0: 否)
#define CRC8_OUTPUT_REF  0       ///< 输出是否反转 (0: 否)

/**
 * @brief 计算 CRC8 校验值（查表法，高效适用于 Cortex-M0 等资源受限平台）
 * @param data 待校验数据指针（不可为 NULL）
 * @param len  数据长度（字节数）
 * @return CRC8 校验结果 (0x00 ～ 0xFF)
 * @note 线程安全；查表存储于 ROM；时间复杂度 O(n)
 */
uint8_t crc8_calculate(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif // CRC8_H
