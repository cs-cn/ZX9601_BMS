#ifndef _USER_NFC_H_
#define _USER_NFC_H_

#include "public.h"

#if ENABLE_USER_NFC

#define NFC_PORT_MODE     (1)     //1->软件主机 2->硬件主机

#define NFC_GT6699_PCB_OLD      1
#define NFC_GT6699_PCB_NEW      2
/* nfc 设备定位类型 */
#define NFC_DEVICE_TYPE    NFC_GT6699_PCB_NEW

// GT6699 默认 I2C 地址 (可被修改)
#define GT6699_DEFAULT_I2C_ADDR   	  0x55

// GT6699 SRAM_Config_Reg 地址
#define GT6699_SRAM_CONFIG_REG_ADDR   0xFE

// GT6699 NC_Reg 地址
#define GT6699_NC_REG_ADDR   		  0x00

// GT6699 NS_Reg 地址
#define GT6699_NS_REG_ADDR   		  0x06

// GT6699 内存块大小（每个块是16字节）
#define GT6699_BLOCK_SIZE         	  16

// GT6699 用户内存起始块地址（I2C）
#define GT6699_USER_MEM_START     	  0x01

// GT6699 SRAM 块地址（I2C）
#define GT6699_SRAM_I2C_START    	  0xF8

/* 一条 NDEF 记录的配置 */
typedef struct {
    uint8_t  tnf;          /* 3=绝对 URI，4=外部类型，1=well-known … */
    uint8_t  *type;        /* 类型字符串 */
    uint8_t  type_len;
    uint8_t  *payload;     /* 负载内容 */
    uint32_t payload_len;
    uint8_t  *id;          /* 可选的 ID 字段，没有就填 NULL */
    uint8_t  id_len;
} ndef_record_t;

/**
 *  4: 2.6us
 *  6: 3.4us
 * 10: 5us
 * 20: 7us
 * 24: 8us
 * 30: 10us
 * 40: 13us
 * 50: 17us
 * 60: 19us
 * 70: 22us
 * 74: 23us
 * 76: 24us
 * 80: 25us
 */
#define DELAY_PERIOD_NFC    80

/**
 * @brief 初始化GT6699 NFC模块
 */
void gt6699_init(void);

/**
 * @brief 读取GT6699某一块数据（按块读取，每块16字节）
 * @param block_addr: 内存块地址 (0x00 ~ 0xFE)
 * @param data: 数据输出缓冲区（至少16字节）
 * @return 0: 成功，其他: 失败
 */
uint8_t gt6699_read_block(uint8_t block_addr, uint8_t *data);

/**
 * @brief 写入GT6699某一块数据（按块写入，每块16字节）
 * @param block_addr: 内存块地址
 * @param data: 数据输入缓冲区（16字节）
 * @return 0: 成功，其他: 失败
 */
uint8_t gt6699_write_block(uint8_t block_addr, uint8_t *data);

/**
 * @brief 读取GT6699多个连续块数据
 * @param start_block: 起始块地址
 * @param block_count: 块数量
 * @param data: 输出缓冲区
 * @return 0: 成功，其他: 失败
 */
uint8_t gt6699_read_multi_blocks(uint8_t start_block, uint8_t block_count, uint8_t *data);

/**
 * @brief 写入GT6699多个连续块数据
 * @param start_block: 起始块地址
 * @param block_count: 块数量
 * @param data: 输入缓冲区
 * @return 0: 成功，其他: 失败
 */
uint8_t gt6699_write_multi_blocks(uint8_t start_block, uint8_t block_count, uint8_t *data);

/**
 * @brief 读取GT6699用户区域数据（简化接口）
 * @param offset: 偏移量（按字节计算）
 * @param len: 读取字节数（<= 255）
 * @param data: 输出缓冲区
 * @return 0: 成功，其他: 失败
 */
uint8_t gt6699_read_user_data(uint16_t offset, uint8_t len, uint8_t *data);

/**
 * @brief 写入GT6699用户区域数据（简化接口）
 * @param offset: 偏移量（按字节计算）
 * @param len: 写入字节数（<= 255）
 * @param data: 输入缓冲区
 * @return 0: 成功，其他: 失败
 */
uint8_t gt6699_write_user_data(uint16_t offset, uint8_t len, uint8_t *data);

uint8_t gt6699_sram_read(uint8_t *buf64);
uint8_t gt6699_sram_write(uint8_t *buf64);
uint8_t gt6699_passThru_write_enable(void);
uint8_t gt6699_passThru_read_enable(void);

/*========== 新链式接口，用户只用这几个 ==========*/
typedef struct gt6699_ndef_builder gt6699_ndef_builder;
/* 开始一条新 NDEF 链，返回 builder 指针 */
const gt6699_ndef_builder* gt6699_ndef_begin(void);
/* builder 方法声明 */
struct gt6699_ndef_builder {
    gt6699_ndef_builder* (*add_ios_url)(const char *url);
	gt6699_ndef_builder* (*add_personalized_url)(const char *url);
    gt6699_ndef_builder* (*add_android_pkg)(const char *pkg);
    gt6699_ndef_builder* (*add_text)(const char *text);
    uint8_t              (*commit)(void);
};

typedef struct 
{
    uint8_t data_1;
    uint8_t data_2;
}ONCE_PACK;


typedef union 
{
    uint8_t data[65];

        struct 
    {
        ONCE_PACK pack_title;   //0xB1

        ONCE_PACK pack_type;    //0x10
        
        ONCE_PACK pack_size_L;    //数据长度 低

        ONCE_PACK pack_size_H;    //数据长度 高

        ONCE_PACK state;                  //  1

        ONCE_PACK pack_maxvol_L;          //  2

        ONCE_PACK pack_maxvol_H;          //  3

        ONCE_PACK pack_minvol_L;          //  4
                
        ONCE_PACK pack_minvol_H;          //  5

        ONCE_PACK pack_capacity_L;        //  6

        ONCE_PACK pack_capacity_H;        //  7
        
        ONCE_PACK pack_chargefull_L;      //  8
        
        ONCE_PACK pack_chargefull_H;      //  9
        
        ONCE_PACK pack_dischargelow_L;    //  10
    
        ONCE_PACK pack_dischargelow_H;    //  11
        
        ONCE_PACK pack_temp_dir;          //  12
        
        ONCE_PACK pack_lowtemp_float;     //  13
        
        ONCE_PACK pack_lowtemp_integer;   //  14
        
        ONCE_PACK pack_hightemp_float;    //  15
        
        ONCE_PACK pack_hightemp_integer;  //  16
        
        ONCE_PACK pack_1batvol_L;         //  17
        
        ONCE_PACK pack_1batvol_H;         //  18
        
        ONCE_PACK pack_2batvol_L;         //  19
        
        ONCE_PACK pack_2batvol_H;         //  20
        
        ONCE_PACK pack_batvol_L;          //  21
        
        ONCE_PACK pack_batvol_H;          //  22

        ONCE_PACK pack_temp_float;        //  23
        
        ONCE_PACK pack_temp_integer;      //  24

        ONCE_PACK pack_cur_L;             //  25
        
        ONCE_PACK pack_cur_H;             //  26
        
        ONCE_PACK pack_circle_L;          //  27
        
        ONCE_PACK pack_circle_H;          //  28
    };
    // struct 
    // {
    //     uint8_t pack_title_1;   //0xB1
    //     uint8_t pack_title_2;   //0xB1

    //     uint8_t pack_type_1;    //0x10
    //     uint8_t pack_type_2;    //0x10
        
    //     uint8_t pack_size_L_1;    //数据长度 低
    //     uint8_t pack_size_L_2;    //数据长度 低

    //     uint8_t pack_size_H_1;    //数据长度 高
    //     uint8_t pack_size_H_2;    //数据长度 高

    //     uint8_t state_1;                  //  1
    //     uint8_t state_2;                  //  1

    //     uint8_t pack_maxvol_L_1;          //  2
    //     uint8_t pack_maxvol_L_2;          //  2

    //     uint8_t pack_maxvol_H_1;          //  3
    //     uint8_t pack_maxvol_H_2;          //  3

    //     uint8_t pack_minvol_L_1;          //  4
    //     uint8_t pack_minvol_L_2;          //  4
                
    //     uint8_t pack_minvol_H_1;          //  5
    //     uint8_t pack_minvol_H_2;          //  5

    //     uint8_t pack_capacity_L_1;        //  6
    //     uint8_t pack_capacity_L_2;        //  6

    //     uint8_t pack_capacity_H_1;        //  7
    //     uint8_t pack_capacity_H_2;        //  7
        
    //     uint8_t pack_chargefull_L_1;      //  8
    //     uint8_t pack_chargefull_L_2;      //  8
        
    //     uint8_t pack_chargefull_H_1;      //  9
    //     uint8_t pack_chargefull_H_2;      //  9
        
    //     uint8_t pack_dischargelow_L_1;    //  10
    //     uint8_t pack_dischargelow_L_2;    //  10
        
    //     uint8_t pack_dischargelow_H_1;    //  11
    //     uint8_t pack_dischargelow_H_2;    //  11
        
    //     uint8_t pack_temp_dir_1;          //  12
    //     uint8_t pack_temp_dir_2;          //  12
        
    //     uint8_t pack_lowtemp_float_1;     //  13
    //     uint8_t pack_lowtemp_float_2;     //  13
        
    //     uint8_t pack_lowtemp_integer_1;   //  14
    //     uint8_t pack_lowtemp_integer_2;   //  14
        
    //     uint8_t pack_hightemp_float_1;    //  15
    //     uint8_t pack_hightemp_float_2;    //  15
        
    //     uint8_t pack_hightemp_integer_1;  //  16
    //     uint8_t pack_hightemp_integer_2;  //  16
        
    //     uint8_t pack_1batvol_L_1;         //  17
    //     uint8_t pack_1batvol_L_2;         //  17
        
    //     uint8_t pack_1batvol_H_1;         //  18
    //     uint8_t pack_1batvol_H_2;         //  18
        
    //     uint8_t pack_2batvol_L_1;         //  19
    //     uint8_t pack_2batvol_L_2;         //  19
        
    //     uint8_t pack_2batvol_H_1;         //  20
    //     uint8_t pack_2batvol_H_2;         //  20
        
    //     uint8_t pack_batvol_L_1;          //  21
    //     uint8_t pack_batvol_L_2;          //  21
        
    //     uint8_t pack_batvol_H_1;          //  22
    //     uint8_t pack_batvol_H_2;          //  22
        
    //     uint8_t pack_temp_float_1;        //  23
    //     uint8_t pack_temp_float_2;        //  23
        
    //     uint8_t pack_temp_integer_1;      //  24
    //     uint8_t pack_temp_integer_2;      //  24

    //     uint8_t pack_cur_L_1;             //  25
    //     uint8_t pack_cur_L_2;             //  25
        
    //     uint8_t pack_cur_H_1;             //  26
    //     uint8_t pack_cur_H_2;             //  26
        
    //     uint8_t pack_circle_L_1;          //  27
    //     uint8_t pack_circle_L_2;          //  27
        
    //     uint8_t pack_circle_H_1;          //  28
    //     uint8_t pack_circle_H_2;          //  28
    // };
}NFC_DATA;

void gt6699_test_demo(void);
void gt6699_data_send(void);

#endif

#endif
