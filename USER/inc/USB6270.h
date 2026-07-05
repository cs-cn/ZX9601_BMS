#ifndef __USB6270_H
#define __USB6270_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define USB6270_ADDR_7BIT       0x5AU
#define USB6270_ADDR_WRITE      ((uint8_t)(USB6270_ADDR_7BIT << 1))

#define USB6270_REG_READ_LEN    0x20U
#define USB6270_REG_READ_DATA   0x21U
#define USB6270_REG_WRITE_LEN   0x40U
#define USB6270_REG_WRITE_DATA  0x41U

#define USB6270_CMD_BASIC       0x01U
#define USB6270_CMD_DYNAMIC     0x03U
#define USB6270_CMD_REPORT      0x04U
#define USB6270_CMD_HISTORY     0x06U

typedef struct
{
    uint8_t rsoc;
    uint8_t rsoh;
    uint16_t cycle_count;
    uint16_t voltage;
    uint16_t cell_voltage1;
    uint16_t cell_voltage2;
    int16_t current;
    int16_t temperature;
    uint16_t system_exception;
    uint16_t rx_len;
    uint16_t checksum_error_count;
    uint16_t frame_error_count;
    uint16_t i2c_error_count;
} USB6270_Data_t;

extern USB6270_Data_t gUsb6270;

void USB6270_Init(void);
void USB6270_Task1ms(void);
uint8_t USB6270_QueryDynamic(void);
uint8_t USB6270_ReportBms8570(void);
uint8_t USB6270_HasHostRequest(void);
void USB6270_Print(void);

#ifdef __cplusplus
}
#endif

#endif
