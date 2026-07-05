#ifndef __BMS8570_H
#define __BMS8570_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* BMS8570 I2C address. */
#define BMS8570_ADDR_7BIT       0x55U
#define BMS8570_ADDR_WRITE      ((uint8_t)(BMS8570_ADDR_7BIT << 1))
#define BMS8570_ADDR_READ       ((uint8_t)(BMS8570_ADDR_WRITE | 0x01U))

/* BMS8570 common data registers. Multi-byte data is little-endian. */
#define BMS8570_REG_RSOC        0x2CU
#define BMS8570_REG_VOLTAGE     0x08U
#define BMS8570_REG_CURRENT     0x0CU
#define BMS8570_REG_TEMPERATURE 0x06U
#define BMS8570_REG_CELL1       0x34U
#define BMS8570_REG_CELL2       0x36U
#define BMS8570_REG_CYCLE_COUNT 0x2AU
#define BMS8570_REG_FULL_CAP    0x12U
#define BMS8570_REG_REMAIN_CAP  0x10U
#define BMS8570_REG_RSOH        0x2EU
#define BMS8570_REG_DESIGN_CAP  0x3CU
#define BMS8570_REG_FULL_VOLT   0x30U
#define BMS8570_REG_SAFETY_ALERT 0xA8U
#define BMS8570_REG_PF_ALERT     0xAAU

/* SDK 0x44 new-nation/RTC register. */
#define BMS8570_REG_NEW_NATION  0x44U

/* Error counts are read from independent registers; records are selected/read via 0x44 SDK commands. */
#define BMS8570_REG_VOLT_ERR_COUNT 0xDAU
#define BMS8570_REG_TEMP_ERR_COUNT 0xD9U

typedef struct
{
    uint16_t count;
    uint8_t index;
    union
    {
        struct
        {
            uint32_t timestamp;
            uint16_t cell1_mv;
            uint16_t cell2_mv;
        } voltage;
        struct
        {
            uint32_t timestamp;
            uint16_t value;
            uint16_t type;
        } temperature;
    } info;
} BMS_Error_type;

typedef struct
{
    uint8_t rsoc;
    uint8_t rsoh;
    uint16_t voltage;
    int16_t current;
    int16_t temperature;
    uint32_t temperature_sample_seq;
    uint8_t temperature_valid;
    uint16_t cell_voltage1;
    uint16_t cell_voltage2;
    uint16_t cycle_count;
    uint16_t full_charge_capacity;
    uint16_t remaining_capacity;
    uint16_t design_capacity;
    uint16_t full_charge_voltage;
    uint32_t safety_alert;
    uint32_t pf_alert;
    uint32_t rtc_datetime;
    uint8_t set_rtc_flag;
    BMS_Error_type error_v;
    BMS_Error_type error_t;
    uint16_t crc_error_count;
    uint16_t i2c_error_count;
} BMS_Data_t;

extern BMS_Data_t bms;

void BMS_Init(void);
void BMS_8570_TASK(void);
uint8_t BMS_ReadRsoc(void);
void BMS_Read_All(void);
uint8_t BMS_ReadVoltageErrorCount(uint16_t *count);
uint8_t BMS_ReadTemperatureErrorCount(uint16_t *count);
uint8_t BMS_ReadVoltageErrorRecord(uint8_t index, BMS_Error_type *record);
uint8_t BMS_ReadTemperatureErrorRecord(uint8_t index, BMS_Error_type *record);

#ifdef __cplusplus
}
#endif

#endif /* __BMS8570_H */
