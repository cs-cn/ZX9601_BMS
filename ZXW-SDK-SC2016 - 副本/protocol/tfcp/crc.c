#include "crc.h"

/*****************************************************************************
 * @brief : 8 bit反转，如1100 0101 反转后为1010 0011
 * @param :
 *   data : 8 bit
 * @return:
 *   temp : 反转后的 8 bit
 *****************************************************************************/
static uint8_t reverse8(uint8_t data) {
    uint8_t i;
    uint8_t temp = 0;
    // 字节反转
    for (i = 0; i < 8; i++) {
        temp |= ((data >> i) & 0x01) << (7 - i);
    }
    return temp;
}

/*****************************************************************************
 * @brief : CRC 校验，校验值为 8 位
 * @param :
 *   addr : 数据首地址
 *   num  : 数据长度（字节）
 *   type : CRC8 的算法类型
 * @return:
 *   crc  : 8 位校验值
 ******************************************************************************/
uint8_t crc8(uint8_t* addr, int num, CRC_8 type) {
    uint8_t data;
    uint8_t crc = type.InitValue; // 初始值
    int i;
    for (; num > 0; num--) {
        data = *addr++;
        if (type.InputReverse == 1) {
            data = reverse8(data);
        }
        // 与crc初始值异或
        crc = crc ^ data;
        for (i = 0; i < 8; i++) {
            // 左移移出的位为1，左移后与多项式异或
            if (crc & 0x80) {
                crc = (crc << 1) ^ type.Poly;
            } else {
                crc <<= 1;
            }
        }
    }
    // 满足条件，反转
    if (type.OutputReverse == 1) {
        crc = reverse8(crc);
    }
    crc = crc ^ type.XorOut; // 最后返与结果异或值异或
    return (crc);            // 返回最终校验值
}
