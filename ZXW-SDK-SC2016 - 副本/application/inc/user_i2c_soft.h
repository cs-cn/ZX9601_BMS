#ifndef __I2C_SOFT_H__
#define __I2C_SOFT_H__

#include "public.h"

#define USE_GPIO
// #define USE_DPDM

void i2c_soft_addr(uint8_t dev);

void i2c_soft_init(uint8_t dev);

// 从24c02的地址address中读取一个字节数据
uint8_t i2c_soft_read(uint8_t reg_addr);

// 向slave_addr的reg_addr地址中写入一个字节数据
int8_t i2c_soft_write(uint8_t reg_addr, uint8_t data);

// 向slave_addr传输IIC字节流
int8_t i2c_soft_transfer(uint8_t* wdata, uint8_t wlen, uint8_t* rdata, uint8_t rlen);

#endif
