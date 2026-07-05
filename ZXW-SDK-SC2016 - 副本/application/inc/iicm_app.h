#ifndef __IICM_APP_H
#define __IICM_APP_H
#include "public.h"

#define IICM_NUM   2
#define IICM_REG_NUM   16

enum {
    SC8815_ADDR_ARRAY_0X00 = 0,
    SC8815_ADDR_ARRAY_0X01,
    SC8815_ADDR_ARRAY_0X02,
    SC8815_ADDR_ARRAY_0X03,
    SC8815_ADDR_ARRAY_0X04,
    SC8815_ADDR_ARRAY_0X05,
    SC8815_ADDR_ARRAY_0X06,
    SC8815_ADDR_ARRAY_0X07,
    SC8815_ADDR_ARRAY_0X08,
    SC8815_ADDR_ARRAY_0X09,
    SC8815_ADDR_ARRAY_0X0A,
    SC8815_ADDR_ARRAY_0X0B,
    SC8815_ADDR_ARRAY_0X0C,
};

enum {
    SC8911_ADDR_ARRAY_0X00 = 0,
    SC8911_ADDR_ARRAY_0X01,
    SC8911_ADDR_ARRAY_0X02,
    SC8911_ADDR_ARRAY_0X03,
    SC8911_ADDR_ARRAY_0X04,
    SC8911_ADDR_ARRAY_0X05,
    SC8911_ADDR_ARRAY_0X06,
    SC8911_ADDR_ARRAY_0X07,
    SC8911_ADDR_ARRAY_0X08,
    SC8911_ADDR_ARRAY_0X09,
    SC8911_ADDR_ARRAY_0X0A,
    SC8911_ADDR_ARRAY_0X0B,
    SC8911_ADDR_ARRAY_0X0C,
    SC8911_ADDR_ARRAY_0X0D,
};

enum {
    SC8933_ADDR_ARRAY_0X01 = 0,
    SC8933_ADDR_ARRAY_0X02,
    SC8933_ADDR_ARRAY_0X03,
    SC8933_ADDR_ARRAY_0X04,
    SC8933_ADDR_ARRAY_0X05,
    SC8933_ADDR_ARRAY_0X06,
    SC8933_ADDR_ARRAY_0X07,
    SC8933_ADDR_ARRAY_0X08,
    SC8933_ADDR_ARRAY_0X09,
    SC8933_ADDR_ARRAY_0X0A,
    SC8933_ADDR_ARRAY_0X0B,
    SC8933_ADDR_ARRAY_0X0C,
    SC8933_ADDR_ARRAY_0X11,
};

enum {
    SC2016_ADDR_ARRAY_0X00 = 0,
    SC2016_ADDR_ARRAY_0X01,
    SC2016_ADDR_ARRAY_0X02,
    SC2016_ADDR_ARRAY_0X03,
    SC2016_ADDR_ARRAY_0X04,
    SC2016_ADDR_ARRAY_0X05,
    SC2016_ADDR_ARRAY_0X10,
    SC2016_ADDR_ARRAY_0X11,
    SC2016_ADDR_ARRAY_0X12,
    SC2016_ADDR_ARRAY_0X15,
    SC2016_ADDR_ARRAY_0X16,
    SC2016_ADDR_ARRAY_0X19,
    SC2016_ADDR_ARRAY_0X1A,
    SC2016_ADDR_ARRAY_0X1D,
};

enum {
    SC8808_ADDR_ARRAY_0X00 = 0,
    SC8808_ADDR_ARRAY_0X01,
    SC8808_ADDR_ARRAY_0X02,
    SC8808_ADDR_ARRAY_0X03,
    SC8808_ADDR_ARRAY_0X04,
    SC8808_ADDR_ARRAY_0X05,
    SC8808_ADDR_ARRAY_0X06,
    SC8808_ADDR_ARRAY_0X07,
    SC8808_ADDR_ARRAY_0X10,
    SC8808_ADDR_ARRAY_0X11,
    SC8808_ADDR_ARRAY_0X12,
    SC8808_ADDR_ARRAY_0X15,
    SC8808_ADDR_ARRAY_0X16,
    SC8808_ADDR_ARRAY_0X17,
    SC8808_ADDR_ARRAY_0X1A,
};

typedef struct {
    // uint8_t reg[IICM_REG_NUM];
    uint8_t reg_temp[IICM_REG_NUM];
    uint8_t all_trig;
    uint8_t count;
    uint8_t addr_reg[2];
} STRUCT_IICM_WRITE;

typedef struct {
    uint8_t state;
    uint16_t timer;
    uint16_t battery_voltage;
    uint16_t battery_current;
    uint16_t vbus_voltage;
    uint16_t vbus_current;
    uint16_t eoc_flag;
    uint8_t reg_temp[24];
    uint8_t reg_addr; // 添加这一行，为每个IM实例维护独立的reg_addr变量
} STRUCT_IICM_READ;

typedef struct {
    STRUCT_IICM_WRITE write;
    STRUCT_IICM_READ read;
} STRUCT_IICM;

extern STRUCT_IICM iicm[IICM_NUM];

void dcdc_module(void);
void iicm_reg_init(uint8_t id);
void iicm_init(void);
void iicm_write_ctrl(uint8_t im, uint8_t ip);
void iicm_read_ctrl(uint8_t im, uint8_t ip);
void iicm_ce_sw(uint8_t im, uint8_t en);
void iicm_pstop_sw(uint8_t im, uint8_t en);
void hal_charge_write_byte(uint8_t addr, uint8_t val);
void iicm_ce_disable_all(void);

// 新增函数声明
void iicm_read_register_sequence(uint8_t im, uint8_t ip);
void iicm_print_cached_registers(uint8_t im);

void iicm_write_byte(uint8_t im, uint8_t addr, uint8_t reg, uint8_t* data, uint8_t len);
void iicm_read_byte(uint8_t im, uint8_t addr, uint8_t reg, uint8_t* data, uint8_t len);


#endif
