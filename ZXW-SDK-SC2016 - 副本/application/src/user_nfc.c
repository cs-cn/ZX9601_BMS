#include "all.h"

#if ENABLE_USER_NFC

#if NFC_PORT_MODE == 1

// 内部函数声明
static uint8_t gt6699_read_bytes(uint8_t iic_addr, uint8_t block_addr, uint8_t *buff, uint8_t len);
static uint8_t gt6699_write_bytes(uint8_t iic_addr, uint8_t block_addr, uint8_t *buff, uint8_t len);


void gt6699_init(void)
{
    i2c_soft_init(GT6699_DEFAULT_I2C_ADDR);
}

uint8_t iic_Write_handle(uint8_t addr, uint8_t reg, uint8_t* data, uint8_t len)
{
    uint8_t r_ack;
    uint8_t temp_data[10];

    temp_data[0] = reg;
    memcpy8(&temp_data[1], data, len);

    i2c_soft_addr(addr);
    r_ack = i2c_soft_transfer(temp_data, len+1, NULL, 0);

    return r_ack;
}

uint8_t iic_Read_handle(uint8_t addr, uint8_t reg, uint8_t* data, uint8_t len)
{
    uint8_t r_ack;
    i2c_soft_addr(addr);
    r_ack = i2c_soft_transfer(&reg, 1, data, len);

    return r_ack;
}

static void gt6699_unlock_i2c(void)         // 解锁
{
    uint8_t cmd[2] = {0x00, 0x00};          // 寄存器偏移 0x00，数据 0x00
    uint8_t ret = iic_Write_handle(GT6699_DEFAULT_I2C_ADDR, 0xFE, cmd, 2);
//	co_printf("[DBG] unlock ret=%d\r\n", ret);
}

/**
 * @brief 读一个块（16字节）
 */
uint8_t gt6699_read_block(uint8_t block_addr, uint8_t *data)
{
    return gt6699_read_bytes(GT6699_DEFAULT_I2C_ADDR, block_addr, data, GT6699_BLOCK_SIZE);
}

/**
 * @brief 写一个块（16字节）
 */
uint8_t gt6699_write_block(uint8_t block_addr, uint8_t *data)
{
    return gt6699_write_bytes(GT6699_DEFAULT_I2C_ADDR, block_addr, data, GT6699_BLOCK_SIZE);
}

/**
 * @brief 读多个连续块
 */
uint8_t gt6699_read_multi_blocks(uint8_t start_block, uint8_t block_count, uint8_t *data)
{
    uint8_t res = 0;
    for(uint8_t i = 0; i < block_count; i++)
    {
        res = gt6699_read_block(start_block + i, data + i * GT6699_BLOCK_SIZE);
        if(res == 0)
        {
            PRINT((LOG_POWER | INFO), "[GT6699] Read block %d failed, err = %d" NEWLINE, start_block + i, res);
            return res;
        }
    }
    return 0;
}

/**
 * @brief 写多个连续块
 */
uint8_t gt6699_write_multi_blocks(uint8_t start_block, uint8_t block_count, uint8_t *data)
{
    uint8_t res = 0;
    for(uint8_t i = 0; i < block_count; i++)
    {
        res = gt6699_write_block(start_block + i, data + i * GT6699_BLOCK_SIZE);
        if(res == 0)
        {
            PRINT((LOG_POWER | INFO), "[GT6699] Write block %d failed, err = %d" NEWLINE, start_block + i, res);
            return res;
        }
    }
    return 0;
}

/**
 * @brief 读用户数据（按字节偏移和长度）
 */
uint8_t gt6699_read_user_data(uint16_t offset, uint8_t len, uint8_t *data)
{
    uint8_t block_start = GT6699_USER_MEM_START + (offset / GT6699_BLOCK_SIZE);
    uint8_t byte_offset = offset % GT6699_BLOCK_SIZE;

    uint8_t temp[GT6699_BLOCK_SIZE * 2] = {0};

    // 读入两个块以覆盖跨块边界的情况
    uint8_t res = gt6699_read_multi_blocks(block_start, 2, temp);
    if(res != 0)
    {
        PRINT((LOG_POWER | INFO), "[GT6699] Read user data failed at block %d" NEWLINE, block_start);
        return res;
    }

    for(uint8_t i = 0; i < len; i++)
    {
        data[i] = temp[byte_offset + i];
    }

    return 0;
}

/**
 * @brief 写用户数据（按字节偏移和长度）
 */
uint8_t gt6699_write_user_data(uint16_t offset, uint8_t len, uint8_t *data)
{
    uint8_t block_start = GT6699_USER_MEM_START + (offset / GT6699_BLOCK_SIZE);
    uint8_t byte_offset = offset % GT6699_BLOCK_SIZE;

    uint8_t temp[GT6699_BLOCK_SIZE * 2] = {0};

    // 先读入两个块
    uint8_t res = gt6699_read_multi_blocks(block_start, 2, temp);
    if(res != 0)
    {
        PRINT((LOG_POWER | INFO), "[GT6699] Write user data read base failed" NEWLINE);
        return res;
    }

    // 填入新数据
    for(uint8_t i = 0; i < len; i++)
    {
        temp[byte_offset + i] = data[i];
    }

    // 写回两个块
    return gt6699_write_multi_blocks(block_start, 2, temp);
}

/**
 * @brief 等待eeprom写完
 */
static void gt6699_wait_eeprom(void)        
{
	DELAY(0xFFFF);
}

/**
 * @brief 带iic_addr读任意字节的数据
 */
static uint8_t gt6699_read_bytes(uint8_t iic_addr, uint8_t block_addr, uint8_t *buff, uint8_t len)
{
//    gt6699_unlock_i2c();                    // ?????
    uint8_t res = iic_Read_handle(iic_addr, block_addr, buff, len);
    if(res == 0)
        PRINT((LOG_POWER | INFO), "[GT6699] I2C Read error addr=0x%02X, len=%d" NEWLINE, block_addr, len);
    return res;
}

/**
 * @brief 带iic_addr写任意字节的数据
 */
static uint8_t gt6699_write_bytes(uint8_t iic_addr, uint8_t block_addr, uint8_t *buff, uint8_t len)
{
//    gt6699_unlock_i2c();                    // ?????
    uint8_t res = iic_Write_handle(iic_addr, block_addr, buff, len);
    if(res == 0)
        PRINT((LOG_POWER | INFO), "[GT6699] I2C Write error addr=0x%02X" NEWLINE, block_addr);
	gt6699_wait_eeprom();
    return res;
}


/* 写 session 寄存器字节 */
static uint8_t gt6699_write_reg(uint8_t reg_addr, uint8_t val)
{
    uint8_t tmp[2] = {reg_addr, val};
    /* START + DevAddr(W) + 0xFE + reg_addr + val + STOP */
    return iic_Write_handle(GT6699_DEFAULT_I2C_ADDR, 0xFE, tmp, 2);
}

/* 读 SRAM，返回 0=ok */
uint8_t gt6699_sram_read(uint8_t *buf64)
{
    return gt6699_read_multi_blocks(GT6699_SRAM_I2C_START, 4, buf64);
}

/* 写 SRAM，返回 0=ok */
uint8_t gt6699_sram_write(uint8_t *buf64)
{
    return gt6699_write_multi_blocks(GT6699_SRAM_I2C_START, 4, buf64);
}

/* 进入 Pass-through 模式，写 session 寄存器字节使能，reg_addr: 0x00~0x07 */
uint8_t gt6699_passThru_write_enable(void)
{
    uint8_t read_reg_buf[2] = {0};
	uint8_t write_reg_buf[3] = {0x00,0xFF,0x7C}; 
	
    /* 使用你已有的软 I2C 驱动：寄存器读时序 */
    /* START + DevAddr(W) + 0xFE + reg_addr + RESTART + DevAddr(R) + data + STOP */
    if( iic_Write_handle(GT6699_DEFAULT_I2C_ADDR, GT6699_SRAM_CONFIG_REG_ADDR, write_reg_buf, 3) == 0 )
        return 0;                 /* 写子地址失败 */

    if( iic_Read_16B_Reg_handle(GT6699_DEFAULT_I2C_ADDR, GT6699_SRAM_CONFIG_REG_ADDR, GT6699_NC_REG_ADDR, &read_reg_buf[0], 1) == 0 )
        return 0;                 /* 读数据失败 */
	// co_printf("NC_Reg=0x%02X\r\n",read_reg_buf[0]);
	
    if( iic_Read_16B_Reg_handle(GT6699_DEFAULT_I2C_ADDR, GT6699_SRAM_CONFIG_REG_ADDR, GT6699_NS_REG_ADDR, &read_reg_buf[1], 1) == 0 )
        return 0;                 /* 读数据失败 */
	// co_printf("NS_Reg=0x%02X\r\n",read_reg_buf[1]);

    return 1;
}

/* 进入 Pass-through 模式，读 session 寄存器字节使能，reg_addr: 0x00~0x07 */
uint8_t gt6699_passThru_read_enable(void)
{
    uint8_t read_reg_buf[2] = {0};
	uint8_t write_reg_buf[3] = {0x00,0xFF,0x7D}; 
	
    /* 使用你已有的软 I2C 驱动：寄存器读时序 */
    /* START + DevAddr(W) + 0xFE + reg_addr + RESTART + DevAddr(R) + data + STOP */
    if( iic_Write_handle(GT6699_DEFAULT_I2C_ADDR, GT6699_SRAM_CONFIG_REG_ADDR, write_reg_buf, 3) == 0 )
        return 0;                 /* 写子地址失败 */

    if( iic_Read_16B_Reg_handle(GT6699_DEFAULT_I2C_ADDR, GT6699_SRAM_CONFIG_REG_ADDR, GT6699_NC_REG_ADDR, &read_reg_buf[0], 1) == 0 )
        return 0;                 /* 读数据失败 */
	// co_printf("NC_Reg=0x%02X\r\n",read_reg_buf[0]);
	
    if( iic_Read_16B_Reg_handle(GT6699_DEFAULT_I2C_ADDR, GT6699_SRAM_CONFIG_REG_ADDR, GT6699_NS_REG_ADDR, &read_reg_buf[1], 1) == 0 )
        return 0;                 /* 读数据失败 */
	// co_printf("NS_Reg=0x%02X\r\n",read_reg_buf[1]);

    return 1;
}

static uint8_t ndef_chain[32];   
static uint16_t chain_idx;        
static uint8_t  chain_rec_cnt;    

// 内部方法前置声明
static gt6699_ndef_builder* _add_ios_url(const char *url);
static gt6699_ndef_builder* _add_personalized_url(const char *url);
static gt6699_ndef_builder* _add_android_pkg(const char *pkg);
static gt6699_ndef_builder* _add_text(const char *text);
static uint8_t _commit(void);

// 构建器实例（常量表，节省 RAM）
static const gt6699_ndef_builder builder = {
    .add_ios_url     	  = _add_ios_url,
	.add_personalized_url = _add_personalized_url,
    .add_android_pkg 	  = _add_android_pkg,
    .add_text        	  = _add_text,
    .commit          	  = _commit,
};

// 用户入口：开始构建一条全新 NDEF 链
const gt6699_ndef_builder* gt6699_ndef_begin(void)
{
    chain_idx     = 0;          // 清空“尾指针”
    chain_rec_cnt = 0;          // 清空记录计数
    // 写入 NDEF 全局头：大长度 TLV（0x03 0xFF + 2 字节长度占位）
    ndef_chain[chain_idx++] = 0x03; // NDEF TLV 类型：NDEF 消息
    ndef_chain[chain_idx++] = 0xFF; // 长度标志：后续 2 字节表示长度
    ndef_chain[chain_idx++] = 0;    // 长度高字节，稍后回填
    ndef_chain[chain_idx++] = 0;    // 长度低字节，稍后回填
    return &builder; 			    // 返回构建器实例，供链式调用
}

// 添加 iOS Universal Link 记录（URI RTD）
static gt6699_ndef_builder* _add_ios_url(const char *url)
{
    // 1. 构造记录头第 1 字节（MB/ME/TNF/SR/IL）
    uint8_t mb = (chain_rec_cnt == 0) ? 0x80 : 0x00; // 仅第一条置 MB=1
    uint8_t flags = mb | 0x10 | 0x01; 				 // SR=1, TNF=1 (Well-Known), ME=0（最后统一置）
    // 2. 去掉固定前缀 "https://www."，节省空间
    const char *pfx = "https://www.";
    if (strncmp(url, pfx, strlen(pfx)) == 0) url += strlen(pfx);
    // 3. 构造 payload：URI ID（1 B）+ URL 字符串
    uint8_t uri_pld[128];
    uri_pld[0] = 0x04; 					  // URI ID 码：0x04 代表 "https://www."
    strcpy((char*)&uri_pld[1], url);      // 拷贝剩余部分
    uint8_t uri_len = 1 + strlen(url);    // 总长度
    // 4. 写入记录头
    ndef_chain[chain_idx++] = flags;      // Flags
    ndef_chain[chain_idx++] = 0x01;       // Type Length：'U' 为 1 B
    ndef_chain[chain_idx++] = uri_len;    // Payload Length
    ndef_chain[chain_idx++] = 'U';        // Type：'U' 表示 URI RTD
    // 5. 写入 payload
    memcpy(&ndef_chain[chain_idx], uri_pld, uri_len);
    chain_idx += uri_len;
    chain_rec_cnt++; 					   // 记录数 +1
    return (gt6699_ndef_builder*)&builder; // 返回自身，支持链式
}

// 添加 个性化URL 记录（URI）
static gt6699_ndef_builder* _add_personalized_url(const char *url)
{
    // 1. 构造记录头第 1 字节（MB/ME/TNF/SR/IL）
    uint8_t mb = (chain_rec_cnt == 0) ? 0x80 : 0x00; // 仅第一条置 MB=1
    uint8_t flags = mb | 0x10 | 0x01; 				 // SR=1, TNF=1 (Well-Known), ME=0（最后统一置）
    // 2. payload：URI ID(0x00 无缩写) + 完整 URL
    uint8_t uri_pld[128];
    uri_pld[0] = 0x00; 					  // URI ID = 0x00: 无缩写
    strcpy((char*)&uri_pld[1], url);      // 拷贝完整 URL
    uint8_t uri_len = 1 + strlen(url);    // 总长度
    // 3. 写入记录头
    ndef_chain[chain_idx++] = flags;      // Flags
    ndef_chain[chain_idx++] = 0x01;       // Type Length：'U' 为 1 B
    ndef_chain[chain_idx++] = uri_len;    // Payload Length
    ndef_chain[chain_idx++] = 'U';        // Type：'U' 表示 URI RTD
    // 4. 写入 payload
    memcpy(&ndef_chain[chain_idx], uri_pld, uri_len);
    chain_idx += uri_len;
    chain_rec_cnt++; 					   // 记录数 +1
    return (gt6699_ndef_builder*)&builder; // 返回自身，支持链式
}

// 添加 Android 包名记录（External Type）
static gt6699_ndef_builder* _add_android_pkg(const char *pkg)
{
    // 1. 构造记录头第 1 字节
    uint8_t mb = (chain_rec_cnt == 0) ? 0x80 : 0x00;
    uint8_t flags = mb | 0x10 | 0x04; // SR=1, TNF=4 (External), ME=0
    // 2. 固定类型字符串
    const char *type = "android.com:pkg";
    uint8_t tlen = strlen(type);
    uint8_t plen = strlen(pkg);
    // 3. 写入记录头
    ndef_chain[chain_idx++] = flags;  // Flags
    ndef_chain[chain_idx++] = tlen;   // Type Length
    ndef_chain[chain_idx++] = plen;   // Payload Length（External 中=包名字节数）
    // 4. 写入 Type 与 Payload
    memcpy(&ndef_chain[chain_idx], type, tlen);
    chain_idx += tlen;
    memcpy(&ndef_chain[chain_idx], pkg, plen);
    chain_idx += plen;
    chain_rec_cnt++;					    // 记录数 +1
    return (gt6699_ndef_builder*)&builder;  // 返回自身，支持链式
}

// 添加大文本记录（Text RTD）
static gt6699_ndef_builder* _add_text(const char *text)
{
    // 1. 构造记录头第 1 字节
    uint8_t mb = (chain_rec_cnt == 0) ? 0x80 : 0x00;
    uint32_t pay_len = 3 + strlen(text);    	  // status(1) + "zh"(2) + text
    uint8_t  sr = (pay_len <= 255) ? 1 : 0; 	  // 短记录判断
    uint8_t  flags = mb | (sr ? 0x10 : 0) | 0x01; // TNF=1, ME=0
    // 2. 写入记录头
    ndef_chain[chain_idx++] = flags; 			  // Flags
    ndef_chain[chain_idx++] = 0x01;  			  // Type Length：'T' 为 1 B
    if (sr) {
        ndef_chain[chain_idx++] = pay_len & 0xFF; // 短长度
    } else {
        // 长长度：4 字节
        ndef_chain[chain_idx++] = (pay_len >> 24) & 0xFF;
        ndef_chain[chain_idx++] = (pay_len >> 16) & 0xFF;
        ndef_chain[chain_idx++] = (pay_len >>  8) & 0xFF;
        ndef_chain[chain_idx++] = (pay_len      ) & 0xFF;
    }
    ndef_chain[chain_idx++] = 'T'; 			      		// Type：'T' 表示 Text RTD
    // 3. 写入 Text payload（状态字节 + 语言码 + 文本）
    ndef_chain[chain_idx++] = 0x02; 			 		// Language Code Length
    ndef_chain[chain_idx++] = 'z';  			  		// 语言：zh
    ndef_chain[chain_idx++] = 'h';
    memcpy(&ndef_chain[chain_idx], text, strlen(text)); // 拷贝大文本
    chain_idx += strlen(text);
    chain_rec_cnt++;									// 记录数 +1
    return (gt6699_ndef_builder*)&builder;		  		// 返回自身，支持链式
}

// 提交：置 ME、补 Terminator、回填长度、写卡
static uint8_t _commit(void)
{
    // 1. 为最后一条记录置 ME=1（必须，否则手机拒包）
    if (chain_rec_cnt) {
        uint16_t p = 4; 								  // 从 NDEF 消息体开始（跳过 0x03 0xFF + 2 长度）
        uint16_t last_rec_start = p; 						
														  // 记录最后一条起始
        while (p < chain_idx && ndef_chain[p] != 0xFE) {  // 遇到 Terminator 结束
            uint8_t flags = ndef_chain[p];
            uint8_t sr = (flags & 0x10) ? 1 : 0;
            uint8_t il = (flags & 0x08) ? 1 : 0;
            p++; 							      // 跳过 flags
            uint8_t type_len = ndef_chain[p++];   // 取 Type Length
            uint32_t payload_len = 0;
            if (sr) {
                payload_len = ndef_chain[p++];    // 短长度
            } else {
                payload_len = (ndef_chain[p] << 24) | (ndef_chain[p + 1] << 16) |
                              (ndef_chain[p + 2] << 8) | ndef_chain[p + 3];
                p += 4; 					      // 长长度
            }
            if (il) {
                uint8_t id_len = ndef_chain[p++]; // 取 ID Length
                p += id_len; 					  // 跳过 ID
            }
            p += type_len;						  // 跳过 Type
            p += payload_len; 					  // 跳过 Payload
            // 若还没到 Terminator，更新最后一条起始
            if (p < chain_idx && ndef_chain[p] != 0xFE) {
                last_rec_start = p;
            }
        }
        ndef_chain[last_rec_start] |= 0x40;		  // 置 ME=1
    }
    // 2. 补 Terminator TLV（0xFE）
    ndef_chain[chain_idx++] = 0xFE;
    // 3. 回填 NDEF 长度（不含 0x03 0xFF 本身）
    uint16_t msg_len = chain_idx - 5;
    ndef_chain[2] = (msg_len >> 8) & 0xFF; 			// 高字节
    ndef_chain[3] = msg_len & 0xFF;        			// 低字节
    // 4. 写 CC 块（Capability Container）
    uint8_t blk0[16];
    if (gt6699_read_block(0, blk0) == 0) return 1;  // 读失败
    blk0[0]  = 0xAA;  							    // 固定魔术码
    blk0[12] = 0xE1; 								// NDEF 映射版本
    blk0[13] = 0x10;								// 读权限：无限
    blk0[14] = 0x04;								// 数据区大小：872 B
    blk0[15] = 0x00; 								// 写权限：无限
    if (gt6699_write_block(0, blk0) == 0) return 2; // 写失败
    // 5. 写数据块（从 block 1 开始）
    uint16_t blocks = (chain_idx + 15) / 16; 		// 向上取整
    for (uint16_t i = 0; i < blocks; ++i)
        if (gt6699_write_block(1 + i, ndef_chain + i * 16) == 0) {
            // co_printf("write block %d fail\r\n", 1 + i);
            return 3 + (uint8_t)i; 					// 返回错误码
        }
    // co_printf("chain NDEF ok,%d rec\r\n", chain_rec_cnt);
    return 0; // 成功
}

static uint8_t *buf_with_header(const uint8_t *src, uint8_t *dst, size_t len)//加上包头跟长度字节  -小端模式
{
    static const char hex[16] = "0123456789ABCDEF";
    /* 1. 包头 4 字节 → 8 个 HEX 字符 */
    dst[0] = 0xB1;      	  // 0xB1
    dst[1] = 0x10;      	  // 0x10
    dst[3] = (len+4)&0xFF;    // len_L
    dst[4] = (len+4)>>8;	  // len_H
    /* 2. 主体数据转 HEX */
    for (size_t i = 0; i < len; ++i) {
        dst[4 + i] = src[i];
    }
    return dst;
}

#if NFC_DEVICE_TYPE == NFC_GT6699_PCB_OLD
NFC_DATA nfc_data;

static void nfc_data_update(void);
static void data_split_function(ONCE_PACK* pack_data,uint16_t target_data);
static int split_ascii_to_hex(char *str, uint8_t *hex1, uint8_t *hex2);
static void uint8_to_hex_chars(uint8_t value, char *output);

const char str[23]="solaranfc://nfc?id=123";
static const char https_url[] = "qr.alipay.com";
static const char pkg_name[] = "com.solara.nfc";
static const char IOS_name[] = "https://www.baidu.com";

void gt6699_test_demo(void)
{
	gt6699_init();//iic初始化
	gt6699_ndef_begin()
            // ->add_ios_url(https_url)
			-> add_personalized_url(str)
            // -> add_android_pkg(pkg_name)
            // -> add_android_pkg(IOS_name)
  	->commit();
}

void gt6699_data_send(void)
{
    /*            1  2 3  4 5  6 7  8 9  1011 12 1314 1516 1718 1920 2122 2324 2526 2728*/
    /* B1 10 2200 01 6810 B80B 1027 0410 800C 00 5005 202D D80E CE0E A61D 3019 0000 2000 */
    // char tx[65] = "B1102200016810B80B10270410800C005005202DD80ECE0EA61D301900002000";
    // gt6699_sram_write((uint8_t *)(&tx));          // 写SRAM
    // uint8_t buf[1] = {0};
    // DELAY(0xFFFF);
    // gt6699_passThru_write_enable();
    // memset(tx,0,63);
    // char tx1[] = "5F00";
    // memcpy(tx,tx1,5);
    // gt6699_sram_write((uint8_t *)(&tx));

    nfc_data_update();
    gt6699_sram_write((uint8_t *)(&nfc_data.data)); 

    uint8_t buf[1] = {0};
    DELAY(0xFFFF);
    gt6699_passThru_write_enable();
    memset(nfc_data.data,0,63);
    char tx1[] = "5F00";
    memcpy(nfc_data.data,tx1,5);
    gt6699_sram_write((uint8_t *)(&nfc_data.data));
}

static void nfc_data_update(void)
{
    NFC_DATA nfc_data_temp;

    uint16_t vbat_low = 0,vbat_high = 0,sys_state = 0,vol_max_high = 0,vol_max_low = 0,vol_min_h = 0,vol_min_l = 0,cur_l = 0,cur_h = 0;

    vbat_high =  (*adcval.battery_voltage & 0xFF00) >> 8;
    vbat_low = (*adcval.battery_voltage & 0x00FF);

    if(buffer_Master_tx.fields.CMD0_PORT_TYPE.bits.C2_IN == 1)
        sys_state = 1;
    else if(buffer_Master_tx.fields.CMD0_PORT_TYPE.bits.C2_OUT == 1)
        sys_state = 2;
    else
        sys_state = 0;

    vol_max_high = (16800 & 0xFF00) >> 8;
    vol_max_low =  (16800 & 0x00FF);

    vol_min_h = (10000 & 0xFF00) >> 8;
    vol_min_l = (10000 & 0x00FF);

    cur_h = ((*adcval.battery_current) & 0xFF00) >> 8;
    cur_l = ((*adcval.battery_current) & 0x00FF); 

    data_split_function(&nfc_data.pack_title,0xB1);

    data_split_function(&nfc_data.pack_type,0x10);

    data_split_function(&nfc_data.pack_size_L,0x22);

    data_split_function(&nfc_data.pack_size_H,0x00);

    data_split_function(&nfc_data.state,sys_state);

    data_split_function(&nfc_data.pack_maxvol_L,vol_max_low);

    data_split_function(&nfc_data.pack_maxvol_H,vol_max_high);
    
    data_split_function(&nfc_data.pack_minvol_L,vol_min_l);

    data_split_function(&nfc_data.pack_minvol_H,vol_min_h);

    data_split_function(&nfc_data.pack_capacity_L,0x20);

    data_split_function(&nfc_data.pack_capacity_H,0x4E);

    data_split_function(&nfc_data.pack_chargefull_L,0x20);

    data_split_function(&nfc_data.pack_chargefull_H,0x4E);

    data_split_function(&nfc_data.pack_dischargelow_L,0x10);

    data_split_function(&nfc_data.pack_dischargelow_H,0x27);

    data_split_function(&nfc_data.pack_temp_dir,0x00);

    data_split_function(&nfc_data.pack_lowtemp_float,0x00);
    
    data_split_function(&nfc_data.pack_lowtemp_integer,0x00);

    data_split_function(&nfc_data.pack_hightemp_float,0x00);

    data_split_function(&nfc_data.pack_hightemp_integer,0x46);

    data_split_function(&nfc_data.pack_1batvol_L,vbat_low/4);
   
    data_split_function(&nfc_data.pack_1batvol_H,vbat_high/4);

    data_split_function(&nfc_data.pack_2batvol_L,vbat_low/4);

    data_split_function(&nfc_data.pack_2batvol_H,vbat_high/4);

    data_split_function(&nfc_data.pack_batvol_L,vbat_low);

    data_split_function(&nfc_data.pack_batvol_H,vbat_high);

    data_split_function(&nfc_data.pack_temp_float,0x30);
    
    data_split_function(&nfc_data.pack_temp_integer,0x19);

    data_split_function(&nfc_data.pack_cur_L,cur_l);

    data_split_function(&nfc_data.pack_cur_H,cur_h);

    data_split_function(&nfc_data.pack_circle_L,0x00);

    data_split_function(&nfc_data.pack_circle_H,0x00);
}

static void data_split_function(ONCE_PACK* pack_data,uint16_t target_data)
{
    char data[2] = {0};
    uint8_to_hex_chars(target_data,data);
    split_ascii_to_hex(data,&pack_data->data_1,&pack_data->data_2);
}

static int split_ascii_to_hex(char *str, uint8_t *hex1, uint8_t *hex2) 
{
    if (!str || !hex1 || !hex2) {
        return -1;  // 参数无效
    }
    
    // 检查字符串长度
    size_t len = strlen(str);
    if (len < 2) {
        return -1;  // 字符串长度不足
    }
    
    // 获取两个字符
    char char1 = str[0];  // 'B'
    char char2 = str[1];  // '1'
    // PRINT((LOG_POWER | INFO), "nfd_data-C: %d %d %d %d" NEWLINE,char1,char2,str[0],str[1]);
    
    // 转换为十六进制ASCII值
    *hex1 = (uint8_t)char1;  // 'B' -> 0x42
    *hex2 = (uint8_t)char2;  // '1' -> 0x31
    
    return 0;
}

static void uint8_to_hex_chars(uint8_t value, char *output) 
{
    if (!output) {
        return;
    }
    
    // 提取高4位和低4位
    uint8_t high_nibble = (value >> 4) & 0x0F;  // 高4位：0xB (11)
    uint8_t low_nibble = value & 0x0F;          // 低4位：0x1 (1)
    
    // 将4位值转换为十六进制字符
    // 0-9 -> '0'-'9' (0x30-0x39)
    // 10-15 -> 'A'-'F' (0x41-0x46)
    output[0] = (high_nibble < 10) ? 
                (high_nibble + '0') : 
                (high_nibble - 10 + 'A');
    
    output[1] = (low_nibble < 10) ? 
                (low_nibble + '0') : 
                (low_nibble - 10 + 'A');
}

#endif

#if NFC_DEVICE_TYPE == NFC_GT6699_PCB_NEW
typedef struct {
	//设备状态
	uint16_t status;
    // 电压最大值
    uint16_t voltage_max;  // BYTE2 (低位) + BYTE3 (高位)
    
    // 电压最小值
    uint16_t voltage_min;  // BYTE4 (低位) + BYTE5 (高位)
    
    // 电池容量
    uint16_t capacity;     // BYTE6 (低位) + BYTE7 (高位)
    
    // 充电阈值
    uint16_t charge_threshold;  // BYTE8 (低位) + BYTE9 (高位)
    
    // 放电阈值
    uint16_t discharge_threshold;  // BYTE10 (低位) + BYTE11 (高位)
    
    // 温度范围符号标志
    uint8_t temp_sign_flag;  // BYTE12
    
    // 下限温度
    uint16_t temp_lower_limit;  // BYTE13 (小数部分/低位) + BYTE14 (整数部分/高位)
    
    // 上限温度
    uint16_t temp_upper_limit;  // BYTE15 (小数部分/低位) + BYTE16 (整数部分/高位)
    
    // 第1节电池电压
    uint16_t cell_voltage_1;  // BYTE17 (低位) + BYTE18 (高位)
    
    // 第2节电池电压
    uint16_t cell_voltage_2;  // BYTE19 (低位) + BYTE20 (高位)
    
    // 电池组总电压
    uint16_t pack_voltage;  // BYTE21 (低位) + BYTE22 (高位)
    
    // 温度数据
    uint16_t temperature;   // BYTE23 (小数部分/低位) + BYTE24 (整数部分/高位)
    
    // 电流数据
    uint16_t current;       // BYTE25 (低位) + BYTE26 (高位)
    
    // 充电循环次数
    uint16_t cycle_count;   // BYTE27 (低位) + BYTE28 (高位) 
    
    // 电池健康状态
    uint16_t soh;           // BYTE29 (低位) + BYTE30 (高位)

	// 电池电量
    uint16_t battery_level; // BYTE31
	
} powerbank_t;

void pack_powerbank_all_data(const powerbank_t powerbank, uint8_t *data) 
{
	// 第1字节：设备状态
	data[0] = (uint8_t)(powerbank.status & 0xFF);

	// 第2-3字节：电压最大值（低位在前，高位在后）
	data[1] = (uint8_t)(powerbank.voltage_max & 0xFF);      // 低位
	data[2] = (uint8_t)((powerbank.voltage_max >> 8) & 0xFF); // 高位

	// 第4-5字节：电压最小值
	data[3] = (uint8_t)(powerbank.voltage_min & 0xFF);      // 低位
	data[4] = (uint8_t)((powerbank.voltage_min >> 8) & 0xFF); // 高位

	// 第6-7字节：电池容量
	data[5] = (uint8_t)(powerbank.capacity & 0xFF);         // 低位
	data[6] = (uint8_t)((powerbank.capacity >> 8) & 0xFF);   // 高位

	// 第8-9字节：充电阈值
	data[7] = (uint8_t)(powerbank.charge_threshold & 0xFF);  // 低位
	data[8] = (uint8_t)((powerbank.charge_threshold >> 8) & 0xFF); // 高位

	// 第10-11字节：放电阈值
	data[9] = (uint8_t)(powerbank.discharge_threshold & 0xFF); // 低位
	data[10] = (uint8_t)((powerbank.discharge_threshold >> 8) & 0xFF); // 高位

	// 第12字节：温度范围符号标志
	data[11] = powerbank.temp_sign_flag;

	// 第13-14字节：下限温度（注意：低位是小数部分，高位是整数部分）
	data[12] = (uint8_t)(powerbank.temp_lower_limit & 0xFF);  // 小数部分/低位
	data[13] = (uint8_t)((powerbank.temp_lower_limit >> 8) & 0xFF); // 整数部分/高位

	// 第15-16字节：上限温度
	data[14] = (uint8_t)(powerbank.temp_upper_limit & 0xFF);  // 小数部分/低位
	data[15] = (uint8_t)((powerbank.temp_upper_limit >> 8) & 0xFF); // 整数部分/高位

	// 第17-18字节：第1节电池电压
	data[16] = (uint8_t)(powerbank.cell_voltage_1 & 0xFF);    // 低位
	data[17] = (uint8_t)((powerbank.cell_voltage_1 >> 8) & 0xFF); // 高位

	// 第19-20字节：第2节电池电压
	data[18] = (uint8_t)(powerbank.cell_voltage_2 & 0xFF);    // 低位
	data[19] = (uint8_t)((powerbank.cell_voltage_2 >> 8) & 0xFF); // 高位

	// 第21-22字节：电池组总电压
	data[20] = (uint8_t)(powerbank.pack_voltage & 0xFF);      // 低位
	data[21] = (uint8_t)((powerbank.pack_voltage >> 8) & 0xFF); // 高位

	// 第23-24字节：温度数据（低位是小数部分，高位是整数部分）
	data[22] = (uint8_t)(powerbank.temperature & 0xFF);       // 小数部分/低位
	data[23] = (uint8_t)((powerbank.temperature >> 8) & 0xFF);  // 整数部分/高位

	// 第25-26字节：电流数据
	data[24] = (uint8_t)(powerbank.current & 0xFF);           // 低位
	data[25] = (uint8_t)((powerbank.current >> 8) & 0xFF);    // 高位

	// 第27-28字节：充电循环次数
	data[26] = (uint8_t)(powerbank.cycle_count & 0xFF);       // 低位
	data[27] = (uint8_t)((powerbank.cycle_count >> 8) & 0xFF); // 高位

	// 第29-30字节：电池健康状态
	data[28] = (uint8_t)(powerbank.soh & 0xFF);               // 低位
	data[29] = (uint8_t)((powerbank.soh >> 8) & 0xFF);        // 高位
	
	// 第31字节：当前电池电量
	data[30] = (uint8_t)powerbank.battery_level;        // 高位
}

// 带小数温度值的初始化函数
void init_powerbank_detailed(powerbank_t *pb) {
	if (pb == NULL) return;

    uint16_t vbat_low = 0,vbat_high = 0,sys_state = 0,vol_max_high = 0,vol_max_low = 0,vol_min_h = 0,vol_min_l = 0,cur_l = 0,cur_h = 0;
	
    if(buffer_Master_tx.fields.CMD0_PORT_TYPE.bits.C2_IN == 1)
        sys_state = 1;
    else if(buffer_Master_tx.fields.CMD0_PORT_TYPE.bits.C2_OUT == 1)
        sys_state = 2;
    else
        sys_state = 0;

	// 设备状态
	pb->status = sys_state;  // 充电
	
	// 电压参数
	pb->voltage_max = 4200;     
	pb->voltage_min = 3000;     
	pb->charge_threshold = 4100;
	pb->discharge_threshold = 3200;
	
	// 电池容量
	pb->capacity = 10000;
	
	// 温度参数
	pb->temp_sign_flag = 0x00;
	pb->temp_lower_limit = (5 << 8) | 50;    // 下限温度：5.5°C 
	pb->temp_upper_limit = (45 << 8) | 20;   // 上限温度：45.2°C 
	pb->temperature = (25 << 8) | 30;        // 当前温度：25.3°C 

	pb->cell_voltage_1 = 0;   
	pb->cell_voltage_2 = 0;   
	pb->pack_voltage   = 0;     
	
	// 电流数据
	pb->current = *adcval.battery_current / 1000;            
	
	// 电池寿命
	pb->cycle_count = 25;       
	pb->soh = 95;       
    pb->battery_level = 80;
}

powerbank_t powerbank1;
uint8_t powerbank_data[31] = {0};
uint8_t tx[64] = {0};    

void nfc_passThru_timer_fn(void)
{
	if(powerbank1.cycle_count<99)
	{
		powerbank1.cycle_count++;
		powerbank1.battery_level++;
	}
	else
	{
		powerbank1.cycle_count=0;
		powerbank1.battery_level=0;
	}
			
    powerbank1.pack_voltage = *adcval.battery_voltage;
    powerbank1.cell_voltage_1 = *adcval.battery_voltage/4;
    powerbank1.cell_voltage_2 = *adcval.battery_voltage/4;
    powerbank1.current        = *adcval.battery_current/1000;

	pack_powerbank_all_data(powerbank1,powerbank_data);				  // 结构体数据转化成数组--小端模式
	buf_with_header(powerbank_data,tx, sizeof(powerbank_data)); // 数组加入协议头

	/*-------测试写入GT6699 SRAM透传功能-------*/
	gt6699_passThru_write_enable();

	gt6699_sram_write((uint8_t *)tx);          // 往SRAM写4块
}

const char str[23]="solaranfc://nfc?id=123";
static const char pkg_name[] = "com.solara.nfc";
static const char https_url[] = "qr.alipay.com";
static const char IOS_name[] = "https://www.baidu.com";

void gt6699_test_demo(void)
{
	gt6699_init();//iic初始化
	gt6699_ndef_begin()
            // ->add_ios_url(https_url)
			-> add_personalized_url(str)
            // -> add_android_pkg(pkg_name)
            // -> add_android_pkg(IOS_name)
  	->commit();
    init_powerbank_detailed(&powerbank1);
}

void gt6699_data_send(void)
{
    // /*            1  2 3  4 5  6 7  8 9  1011 12 1314 1516 1718 1920 2122 2324 2526 2728*/
    // /* B1 10 2200 01 6810 B80B 1027 0410 800C 00 5005 202D D80E CE0E A61D 3019 0000 2000 */
    // char tx[65] = "B1102200016810B80B10270410800C005005202DD80ECE0EA61D301900002000";
    // gt6699_sram_write((uint8_t *)(&tx));          // 写SRAM
    // uint8_t buf[1] = {0};
    // DELAY(0xFFFF);
    // gt6699_passThru_write_enable();
    // memset(tx,0,63);
    // char tx1[] = "5F00";
    // memcpy(tx,tx1,5);
    // gt6699_sram_write((uint8_t *)(&tx));

    nfc_passThru_timer_fn();
}
#endif

#endif

#endif

