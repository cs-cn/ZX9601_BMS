#ifndef __SHA256_H__
#define __SHA256_H__

#define SHA256_DIGEST_SIZE 32   // SHA256 输出 32-byte 摘要

/* 带符号整数类型 */
// typedef   signed        char    int8_t;
// typedef   signed short  int     int16_t;
// typedef   signed        int     int32_t;

/* 无符号整数类型 */
// typedef unsigned        char    uint8_t;    //  8-bit -> byte
// typedef unsigned short  int     uint16_t;
// typedef unsigned        int     uint32_t;   // 32-bit -> word

/********************************************************************
 * Context Structure
 *
 * SHA256 运算所使用的数据结构
 *********************************************************************/
typedef struct {
    uint8_t             data[64];   // 数据缓冲区: 消息的当前分块(512-bit)
    uint32_t            datalen;    // 数据缓冲区当前长度
    uint32_t            state[8];   // 存储哈希运算的中间状态
    unsigned long long  bitlen;     // 消息总长度: 单位 bit
} SHA256_CTX;

/********************************************************************
 * SHA-256 加密算法
 *
 * 参数说明：
 *  digest:     输出加密结果, 出参
 *  msg:        要加密的数据
 *  msg_len:    数据长度
 ********************************************************************/
void sha256(unsigned char digest[SHA256_DIGEST_SIZE], uint8_t* msg, uint8_t msg_len);

/********************************************************************
 * SHA256 上下文初始化
 *
 * 参数说明：
 *  ctx:    数据结构 SHA256_CTX
 ********************************************************************/
void sha256_init(SHA256_CTX* ctx);

/********************************************************************
 * 导入待计算数据, 更新上下文
 *
 * 参数说明：
 *  ctx:    数据结构 SHA256_CTX
 *  data:   待加密数据
 *  len:    待加密数据长度
 ********************************************************************/
void sha256_update(SHA256_CTX* ctx, const uint8_t data[], uint8_t len);

/********************************************************************
 * 生成 SHA-256 加密后的哈希值
 *
 * 参数说明：
 *  ctx:    数据结构 SHA256_CTX
 *  hash:   出参, 算法生成的哈希值
 ********************************************************************/
void sha256_finish(SHA256_CTX* ctx, uint8_t hash[]);

#endif   /* __SHA256_H__ */
