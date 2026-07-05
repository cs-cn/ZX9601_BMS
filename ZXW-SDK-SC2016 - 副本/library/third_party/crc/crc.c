#include "crc.h"

/**
 * @brief CRC8算法
 *
 * @param buffer 待计算的数据
 * @param len    待计算的数据长度
 * @param polynomial 计算使用的多项式
 * @param crc_init   默认CRC值
 * @return uint8_t   CRC8计算结果
 */
uint8_t crc8_calc(uint8_t* buffer, uint16_t len, uint8_t polynomial, uint8_t crc_init) {
    uint8_t crc = crc_init;
    uint8_t current;

    for (uint16_t i = 0; i < len; i++) {
        current = buffer[i];
        for (uint8_t j = 0; j < 8; j++) {
            if ((crc ^ current) & 0x80)
                crc = (crc << 1) ^ polynomial;
            else
                crc <<= 1;
            current <<= 1;
        }
    }

    return crc;
}
