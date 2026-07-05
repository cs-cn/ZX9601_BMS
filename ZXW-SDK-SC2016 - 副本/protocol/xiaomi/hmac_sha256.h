#ifndef __HMAC_SHA256_H__
#define __HMAC_SHA256_H__

#include "sha256.h"

#define HMAC_SHA256_DIGEST_SIZE 32  // 与 SHA-256输出大小一致 32-byte

/********************************************************************
 * 将 256-bit 摘要信息, 转换为 64位 char数组, 每位字符表示一个十六进制数.
 * 如 {0x5C, 0x5C, ... , 0x5C} 将转化为 {'5', 'C', '5', 'C', ... , '5', 'C'}.
 *
 * 参数说明:
 *  digest:     32-byte 摘要信息
 *  digest_hex: 出参, 转换后的 64位 字符, 每位表示一个十六进制数, 以 ASCII码 形式存储
 ********************************************************************/
void digest2hex(unsigned char digest[HMAC_SHA256_DIGEST_SIZE], char digest_hex[HMAC_SHA256_DIGEST_SIZE * 2]);

/********************************************************************
 * HMAC-SHA256 摘要生成算法：
 *  HMAC(K, M) == H(K ^ opad, H(K ^ ipad, M))
 *      H:      哈希函数 (sha256)
 *      K:      密钥
 *      M:      待加密信息
 *      ipad:   内部填充字符串
 *      opad:   外部填充字符串
 *
 *  参数说明：
 *      digest: 出参, 输出 32-byte 加密结果
 *      msg:    要加密的数据
 *      msgLen: 数据长度
 *      key:    加密因子
 *      keyLen: 加密因子长度
 ********************************************************************/
void hmac_sha256(unsigned char digest[HMAC_SHA256_DIGEST_SIZE],
                 uint8_t* msg,
                 uint8_t msg_len,
                 uint8_t* key,
                 uint8_t key_len);

#endif
