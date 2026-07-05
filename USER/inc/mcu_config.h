#ifndef __MCU_CONFIG_H
#define __MCU_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

void sub_mcu_config(void);
void sub_mcu_before_sleep(void);
void sub_mcu_sleep(void);
void sub_mcu_after_wakeup(void);
void sub_mcu_restart_rtc_wakeup(void);
void sub_mcu_release_hard_i2c_to_swd(void);
void sub_mcu_restore_hard_i2c(void);
uint8_t I2C_PA7PA8_IsBusy(void);
uint8_t I2C_PA7PA8_Write(uint8_t dev_addr_7bit, const uint8_t *data, uint16_t len);
uint8_t I2C_PA7PA8_WriteRead(uint8_t dev_addr_7bit,
                             const uint8_t *wdata,
                             uint16_t wlen,
                             uint8_t *rdata,
                             uint16_t rlen);

#ifdef __cplusplus
}
#endif

#endif /* __MCU_CONFIG_H */
