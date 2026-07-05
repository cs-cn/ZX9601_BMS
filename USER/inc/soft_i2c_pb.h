#ifndef __SOFT_I2C_PB_H
#define __SOFT_I2C_PB_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

void SoftI2C_PB_Init(void);
uint8_t SoftI2C_PB_IsBusy(void);
uint8_t SoftI2C_PB_Write(uint8_t dev_addr_7bit, const uint8_t *data, uint16_t len);
uint8_t SoftI2C_PB_WriteRead(uint8_t dev_addr_7bit, const uint8_t *wdata, uint16_t wlen, uint8_t *rdata, uint16_t rlen);
uint8_t SoftI2C_PB_WriteReg(uint8_t dev_addr_7bit, uint8_t reg, uint8_t data);
uint8_t SoftI2C_PB_WriteReg16(uint8_t dev_addr_7bit, uint16_t reg, uint8_t data);
uint8_t SoftI2C_PB_ReadRegs(uint8_t dev_addr_7bit, uint8_t reg, uint8_t *data, uint16_t len);
uint8_t SoftI2C_PB_ReadReg16(uint8_t dev_addr_7bit, uint16_t reg, uint8_t *data);
uint8_t SoftI2C_PB_ReadRegs16(uint8_t dev_addr_7bit, uint16_t reg, uint8_t *data, uint16_t len);

#ifdef __cplusplus
}
#endif

#endif /* __SOFT_I2C_PB_H */
