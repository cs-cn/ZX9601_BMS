/**
 * @file SC2016.c
 * @brief Read SC2016 CMD0~CMD9 and cache charge/discharge port state.
 */
#include "..\inc\main.h"
#include "..\inc\SC2016.h"
#include "..\inc\soft_i2c_pb.h"

#define SC2016_POLL_PERIOD_MS          100U
#define SC2016_TEMP_WRITE_PERIOD_MS    1000U
#define SC2016_ERROR_CLEAR_THRESHOLD   3U
#define SC2016_CMD_READ_REG            0x0000U
#define SC2016_CMD_READ_LEN            SC2016_CMD_PACKET_LEN
#define SC2016_CMD_CRC_DATA_LEN        8U
#define SC2016_CMD_CRC_H_INDEX         8U
#define SC2016_CMD_CRC_L_INDEX         9U
#define SC2016_REG_CMD10_TEMP          0x000AU
#define SC2016_REG_CMD11_TEMP_CRC_H    0x000BU
#define SC2016_REG_CMD12_TEMP_CRC_L    0x000CU

#define SC2016_CMD0_C1_OUT_MASK        0x01U
#define SC2016_CMD0_C2_OUT_MASK        0x02U
#define SC2016_CMD0_A1_OUT_MASK        0x04U
#define SC2016_CMD0_C1_IN_MASK         0x08U
#define SC2016_CMD0_C2_IN_MASK         0x10U
#define SC2016_CMD0_RELEASE1_MASK      0x20U
#define SC2016_CMD0_RELEASE2_MASK      0x40U

static const uint16_t crc16_small_table[16] = {
    0x0000U, 0xCC01U, 0xD801U, 0x1400U,
    0xF001U, 0x3C00U, 0x2800U, 0xE401U,
    0xA001U, 0x6C00U, 0x7800U, 0xB401U,
    0x5000U, 0x9C01U, 0x8801U, 0x4400U
};

static uint16_t s_pollTimerMs;
static uint16_t s_tempWriteTimerMs;
static uint8_t s_sourceMask;
static uint8_t s_sinkMask;
static uint8_t s_i2cFailStreak;
static uint8_t s_cmd0PortType;
static uint8_t s_cmd4Error;

static uint16_t sc2016_crc16_modbus(const uint8_t *data, uint16_t length)
{
    uint16_t crc = 0xFFFFU;
    uint16_t i;

    if (data == 0)
    {
        return crc;
    }

    for (i = 0U; i < length; i++)
    {
        crc ^= data[i];
        crc = (uint16_t)((crc >> 4) ^ crc16_small_table[crc & 0x0FU]);
        crc = (uint16_t)((crc >> 4) ^ crc16_small_table[crc & 0x0FU]);
    }

    return crc;
}

static void sc2016_clear_all_ports(void)
{
    s_sourceMask = 0U;
    s_sinkMask = 0U;
    s_cmd0PortType = 0U;
    s_cmd4Error = 0U;
}

static void sc2016_record_success(void)
{
    s_i2cFailStreak = 0U;
}

static void sc2016_record_error(void)
{
    if (s_i2cFailStreak < SC2016_ERROR_CLEAR_THRESHOLD)
    {
        s_i2cFailStreak++;
    }
    if (s_i2cFailStreak >= SC2016_ERROR_CLEAR_THRESHOLD)
    {
        sc2016_clear_all_ports();
    }
}

static uint8_t sc2016_is_port_active(void)
{
    return ((s_sourceMask != 0U) || (s_sinkMask != 0U)) ? 1U : 0U;
}

static void sc2016_set_source(uint8_t port)
{
    uint8_t mask;

    mask = (uint8_t)(1U << port);
    s_sinkMask = (uint8_t)(s_sinkMask & (uint8_t)(~mask));
    s_sourceMask = (uint8_t)(s_sourceMask | mask);
}

static void sc2016_set_sink(uint8_t port)
{
    uint8_t mask;

    mask = (uint8_t)(1U << port);
    s_sourceMask = (uint8_t)(s_sourceMask & (uint8_t)(~mask));
    s_sinkMask = (uint8_t)(s_sinkMask | mask);
}

static void sc2016_update_from_cmd0(uint8_t cmd0)
{
    s_sourceMask = 0U;
    s_sinkMask = 0U;

    if ((cmd0 & SC2016_CMD0_C1_OUT_MASK) != 0U)
    {
        sc2016_set_source(0U);
    }
    else if ((cmd0 & SC2016_CMD0_C1_IN_MASK) != 0U)
    {
        sc2016_set_sink(0U);
    }

    if ((cmd0 & SC2016_CMD0_C2_OUT_MASK) != 0U)
    {
        sc2016_set_source(1U);
    }
    else if ((cmd0 & SC2016_CMD0_C2_IN_MASK) != 0U)
    {
        sc2016_set_sink(1U);
    }

    if ((cmd0 & SC2016_CMD0_A1_OUT_MASK) != 0U)
    {
        sc2016_set_source(2U);
    }
}

static uint8_t sc2016_read_cmd_packet(void)
{
    uint8_t data[SC2016_CMD_READ_LEN] = {0U};
    uint8_t reg[2];
    uint16_t crc;
    uint16_t rx_crc;

    reg[0] = (uint8_t)(SC2016_CMD_READ_REG >> 8);
    reg[1] = (uint8_t)(SC2016_CMD_READ_REG & 0xFFU);
    if (I2C_PA7PA8_WriteRead(SC2016_ADDR_7BIT, reg, 2U, data, SC2016_CMD_READ_LEN) == 0U)
    {
        return 0U;
    }

    crc = sc2016_crc16_modbus(data, SC2016_CMD_CRC_DATA_LEN);
    rx_crc = (uint16_t)(((uint16_t)data[SC2016_CMD_CRC_H_INDEX] << 8) | data[SC2016_CMD_CRC_L_INDEX]);
    if (crc != rx_crc)
    {
        return 0U;
    }

    s_cmd0PortType = data[0];
    s_cmd4Error = data[4];
    sc2016_update_from_cmd0(data[0]);
    return 1U;
}

static uint8_t sc2016_encode_temperature(int16_t temperature)
{
    int16_t temp_c;
    uint8_t sign;

    if (temperature >= 0)
    {
        temp_c = (int16_t)((temperature + 5) / 10);
        sign = 0x80U;
    }
    else
    {
        temp_c = (int16_t)(((-temperature) + 5) / 10);
        sign = 0U;
    }

    if (temp_c > 127)
    {
        temp_c = 127;
    }

    return (uint8_t)(sign | (uint8_t)temp_c);
}

static void sc2016_write_temperature(void)
{
    uint8_t temp_raw;
    uint8_t write_buf[3];
    uint16_t crc;
    uint8_t crc_h;
    uint8_t crc_l;

    temp_raw = sc2016_encode_temperature(bms.temperature);
    crc = sc2016_crc16_modbus(&temp_raw, 1U);
    crc_h = (uint8_t)(crc >> 8);
    crc_l = (uint8_t)(crc & 0xFFU);

    write_buf[0] = (uint8_t)(SC2016_REG_CMD11_TEMP_CRC_H >> 8);
    write_buf[1] = (uint8_t)(SC2016_REG_CMD11_TEMP_CRC_H & 0xFFU);
    write_buf[2] = crc_h;
    (void)I2C_PA7PA8_Write(SC2016_ADDR_7BIT, write_buf, 3U);

    write_buf[0] = (uint8_t)(SC2016_REG_CMD12_TEMP_CRC_L >> 8);
    write_buf[1] = (uint8_t)(SC2016_REG_CMD12_TEMP_CRC_L & 0xFFU);
    write_buf[2] = crc_l;
    (void)I2C_PA7PA8_Write(SC2016_ADDR_7BIT, write_buf, 3U);

    write_buf[0] = (uint8_t)(SC2016_REG_CMD10_TEMP >> 8);
    write_buf[1] = (uint8_t)(SC2016_REG_CMD10_TEMP & 0xFFU);
    write_buf[2] = temp_raw;
    (void)I2C_PA7PA8_Write(SC2016_ADDR_7BIT, write_buf, 3U);
}

static void sc2016_handle_temperature_task(void)
{
    if (s_tempWriteTimerMs < SC2016_TEMP_WRITE_PERIOD_MS)
    {
        s_tempWriteTimerMs++;
        return;
    }

    s_tempWriteTimerMs = 0U;
    sc2016_write_temperature();
}

static void sc2016_handle_poll_task(void)
{
    if (s_pollTimerMs < SC2016_POLL_PERIOD_MS)
    {
        s_pollTimerMs++;
        return;
    }

    s_pollTimerMs = 0U;
    if (sc2016_read_cmd_packet() == 0U)
    {
        sc2016_record_error();
    }
    else
    {
        sc2016_record_success();
    }
}

static uint8_t sc2016_refresh_once(void)
{
    uint8_t ok;

    ok = sc2016_read_cmd_packet();
    if (ok == 0U)
    {
        sc2016_record_error();
    }
    else
    {
        sc2016_record_success();
    }
    return ok;
}

void SC2016_Init(void)
{
    sc2016_clear_all_ports();
    s_pollTimerMs = 0U;
    s_tempWriteTimerMs = 0U;
    s_i2cFailStreak = 0U;
    s_cmd0PortType = 0U;
    s_cmd4Error = 0U;
}

void SC2016_Task1ms(void)
{
    sc2016_handle_temperature_task();
    sc2016_handle_poll_task();
}

uint8_t SC2016_RefreshNow(void)
{
    return sc2016_refresh_once();
}

uint8_t SC2016_GetSourceMask(void)
{
    return s_sourceMask;
}

uint8_t SC2016_GetSinkMask(void)
{
    return s_sinkMask;
}

uint8_t SC2016_GetReleaseMask(void)
{
    uint8_t releaseMask = 0U;

    if ((s_cmd0PortType & SC2016_CMD0_RELEASE1_MASK) != 0U)
    {
        releaseMask = (uint8_t)(releaseMask | 0x01U);
    }
    if ((s_cmd0PortType & SC2016_CMD0_RELEASE2_MASK) != 0U)
    {
        releaseMask = (uint8_t)(releaseMask | 0x02U);
    }

    return releaseMask;
}

uint8_t SC2016_GetErrorFlags(void)
{
    return s_cmd4Error;
}

uint8_t SC2016_PowerSceneIsActive(void)
{
    return sc2016_is_port_active();
}

uint8_t SC2016_IsBusy(void)
{
    return I2C_PA7PA8_IsBusy();
}
