/**
 * @file BMS8570.c
 */

#include "..\inc\main.h"
#include "..\inc\BMS8570.h"

#define BMS8570_READ_WORD_LEN     2U
#define BMS8570_READ_WORD_PEC     3U
#define BMS8570_NEW_NATION_LEN    7U
#define BMS8570_NEW_NATION_PEC    8U
#define BMS8570_VOLT_ERROR_DATA_LEN 15U
#define BMS8570_VOLT_ERROR_DATA_PEC 16U
#define BMS8570_TEMP_ERROR_DATA_LEN 12U
#define BMS8570_TEMP_ERROR_DATA_PEC 13U
#define BMS8570_CMD_READ_VOLT_ERROR 0xB5U
#define BMS8570_CMD_READ_TEMP_ERROR 0xB6U
#define BMS8570_BLOCK_U32_LEN     4U
#define BMS8570_REG_TOTAL         25U
#define BMS8570_POLL_PERIOD_MS    20U

BMS_Data_t bms;

static uint8_t s_pollTimer;
static uint8_t s_regIndex;

static uint8_t bms_crc8_calculate(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0U;
    uint8_t i;
    uint8_t bit;

    if (data == 0)
    {
        return 0U;
    }

    for (i = 0U; i < len; i++)
    {
        crc ^= data[i];
        for (bit = 0U; bit < 8U; bit++)
        {
            if ((crc & 0x80U) != 0U)
            {
                crc = (uint8_t)((crc << 1) ^ 0x07U);
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return crc;
}

static uint8_t bms_check_crc(uint8_t reg, const uint8_t *data, uint8_t dataLen)
{
    uint8_t pecBuf[24];
    uint8_t i;

    if ((data == 0) || ((uint8_t)(dataLen + 3U) > (uint8_t)sizeof(pecBuf)))
    {
        return 0U;
    }

    pecBuf[0] = BMS8570_ADDR_WRITE;
    pecBuf[1] = reg;
    pecBuf[2] = BMS8570_ADDR_READ;

    for (i = 0U; i < dataLen; i++)
    {
        pecBuf[3U + i] = data[i];
    }

    return (bms_crc8_calculate(pecBuf, (uint8_t)(3U + dataLen)) == data[dataLen]) ? 1U : 0U;
}

static uint8_t bms_read_bytes(uint8_t reg, uint8_t *data, uint8_t len)
{
    if (I2C_PA7PA8_WriteRead(BMS8570_ADDR_7BIT, &reg, 1U, data, len) == 0U)
    {
        bms.i2c_error_count++;
        return 0U;
    }

    return 1U;
}

static uint8_t bms_write_with_crc(uint8_t reg, const uint8_t *data, uint8_t len)
{
    uint8_t buf[10];
    uint8_t pecBuf[10];
    uint8_t i;

    if ((data == 0) || ((uint8_t)(len + 2U) > (uint8_t)sizeof(buf)) || ((uint8_t)(len + 2U) > (uint8_t)sizeof(pecBuf)))
    {
        return 0U;
    }

    pecBuf[0] = BMS8570_ADDR_WRITE;
    pecBuf[1] = reg;
    for (i = 0U; i < len; i++)
    {
        pecBuf[2U + i] = data[i];
    }

    buf[0] = reg;
    for (i = 0U; i < len; i++)
    {
        buf[1U + i] = data[i];
    }
    buf[1U + len] = bms_crc8_calculate(pecBuf, (uint8_t)(len + 2U));

    if (I2C_PA7PA8_Write(BMS8570_ADDR_7BIT, buf, (uint16_t)(len + 2U)) == 0U)
    {
        bms.i2c_error_count++;
        return 0U;
    }

    return 1U;
}

static uint8_t bms_read_word(uint8_t reg, uint16_t *value)
{
    uint8_t data[BMS8570_READ_WORD_PEC] = {0U};

    if (value == 0)
    {
        return 0U;
    }

    if (bms_read_bytes(reg, data, BMS8570_READ_WORD_PEC) == 0U)
    {
        return 0U;
    }

    if (bms_check_crc(reg, data, BMS8570_READ_WORD_LEN) == 0U)
    {
        bms.crc_error_count++;
        return 0U;
    }

    *value = (uint16_t)data[0] | ((uint16_t)data[1] << 8);
    return 1U;
}

static uint16_t bms_get_le16(const uint8_t *data)
{
    return (uint16_t)data[0] | ((uint16_t)data[1] << 8);
}

static uint32_t bms_get_le32(const uint8_t *data)
{
    return (uint32_t)data[0] | ((uint32_t)data[1] << 8) | ((uint32_t)data[2] << 16) | ((uint32_t)data[3] << 24);
}

static uint8_t bms_read_block_u32_no_crc(uint8_t reg, uint32_t *value)
{
    uint8_t data[BMS8570_BLOCK_U32_LEN] = {0U};

    if (value == 0)
    {
        return 0U;
    }

    if (bms_read_bytes(reg, data, BMS8570_BLOCK_U32_LEN) == 0U)
    {
        return 0U;
    }

    *value = bms_get_le32(data);
    return 1U;
}

static void bms_put_le32(uint8_t *data, uint32_t value)
{
    data[0] = (uint8_t)value;
    data[1] = (uint8_t)(value >> 8);
    data[2] = (uint8_t)(value >> 16);
    data[3] = (uint8_t)(value >> 24);
}

static uint8_t bms_write_rtc_unlock(void)
{
    uint8_t data[3];

    data[0] = 0x02U;
    data[1] = 0xB8U;
    data[2] = 0x00U;
    return bms_write_with_crc(BMS8570_REG_NEW_NATION, data, 3U);
}

static uint8_t bms_read_rtc_datetime(void)
{
    uint8_t data[BMS8570_NEW_NATION_PEC] = {0U};

    if (bms_read_bytes(BMS8570_REG_NEW_NATION, data, BMS8570_NEW_NATION_PEC) == 0U)
    {
        return 0U;
    }

    if (bms_check_crc(BMS8570_REG_NEW_NATION, data, BMS8570_NEW_NATION_LEN) == 0U)
    {
        bms.crc_error_count++;
        return 0U;
    }

    bms.rtc_datetime = bms_get_le32(&data[3]);
    return 1U;
}

static uint8_t bms_write_rtc_datetime(uint32_t rtc)
{
    uint8_t data[7];

    data[0] = 0x06U;
    data[1] = 0xB8U;
    data[2] = 0x00U;
    bms_put_le32(&data[3], rtc);
    return bms_write_with_crc(BMS8570_REG_NEW_NATION, data, 7U);
}

static uint8_t bms_select_error_record(uint8_t cmd, uint8_t index)
{
    uint8_t data[4];

    data[0] = 0x03U;
    data[1] = cmd;
    data[2] = 0x00U;
    data[3] = index;
    return bms_write_with_crc(BMS8570_REG_NEW_NATION, data, 4U);
}

static uint8_t bms_read_voltage_error_data(uint8_t index, BMS_Error_type *record)
{
    uint8_t data[BMS8570_VOLT_ERROR_DATA_PEC] = {0U};

    if (record == 0)
    {
        return 0U;
    }

    if (bms_read_bytes(BMS8570_REG_NEW_NATION, data, BMS8570_VOLT_ERROR_DATA_PEC) == 0U)
    {
        return 0U;
    }

    if (bms_check_crc(BMS8570_REG_NEW_NATION, data, BMS8570_VOLT_ERROR_DATA_LEN) == 0U)
    {
        bms.crc_error_count++;
        return 0U;
    }

    record->count = bms.error_v.count;
    record->index = index;
    record->info.voltage.timestamp = bms_get_le32(&data[3]);
    record->info.voltage.cell1_mv = bms_get_le16(&data[7]);
    record->info.voltage.cell2_mv = 0U;
    return 1U;
}

static uint8_t bms_read_temperature_error_data(uint8_t index, BMS_Error_type *record)
{
    uint8_t data[BMS8570_TEMP_ERROR_DATA_PEC] = {0U};

    if (record == 0)
    {
        return 0U;
    }

    if (bms_read_bytes(BMS8570_REG_NEW_NATION, data, BMS8570_TEMP_ERROR_DATA_PEC) == 0U)
    {
        return 0U;
    }

    if (bms_check_crc(BMS8570_REG_NEW_NATION, data, BMS8570_TEMP_ERROR_DATA_LEN) == 0U)
    {
        bms.crc_error_count++;
        return 0U;
    }

    record->count = bms.error_t.count;
    record->index = index;
    record->info.temperature.timestamp = bms_get_le32(&data[3]);
    record->info.temperature.value = bms_get_le16(&data[7]);
    record->info.temperature.type = bms_get_le16(&data[9]);
    return 1U;
}

static void bms_reset_voltage_error(void)
{
    bms.error_v.count = 0U;
    bms.error_v.index = 0xFFU;
    bms.error_v.info.voltage.timestamp = 0UL;
    bms.error_v.info.voltage.cell1_mv = 0U;
    bms.error_v.info.voltage.cell2_mv = 0U;
}

static void bms_reset_temperature_error(void)
{
    bms.error_t.count = 0U;
    bms.error_t.index = 0xFFU;
    bms.error_t.info.temperature.timestamp = 0UL;
    bms.error_t.info.temperature.value = 0U;
    bms.error_t.info.temperature.type = 0U;
}

static void bms_reset_runtime_data(void)
{
    bms.rsoc = 0U;
    bms.rsoh = 0U;
    bms.voltage = 0U;
    bms.current = 0;
    bms.temperature = 0;
    bms.temperature_sample_seq = 0UL;
    bms.temperature_valid = 0U;
    bms.cell_voltage1 = 0U;
    bms.cell_voltage2 = 0U;
    bms.cycle_count = 0U;
    bms.full_charge_capacity = 0U;
    bms.remaining_capacity = 0U;
    bms.design_capacity = 0U;
    bms.full_charge_voltage = 0U;
    bms.safety_alert = 0UL;
    bms.pf_alert = 0UL;
    bms.rtc_datetime = 0UL;
    bms.set_rtc_flag = 0U;
    bms_reset_voltage_error();
    bms_reset_temperature_error();
    bms.crc_error_count = 0U;
    bms.i2c_error_count = 0U;
}

static void bms_advance_poll_index(void)
{
    s_regIndex++;
    if (s_regIndex >= BMS8570_REG_TOTAL)
    {
        s_regIndex = 0U;
    }
}

static void bms_update_error_index(uint16_t count, uint8_t *index)
{
    if (count == 0U)
    {
        *index = 0xFFU;
    }
    else if ((*index == 0xFFU) || (*index >= count))
    {
        *index = 0U;
    }
}

static void bms_handle_basic_word_read(uint8_t reg, uint16_t *field)
{
    uint16_t value;

    if (bms_read_word(reg, &value) != 0U)
    {
        *field = value;
    }
}

static void bms_handle_current_read(void)
{
    uint16_t value;

    if (bms_read_word(BMS8570_REG_CURRENT, &value) != 0U)
    {
        bms.current = (int16_t)value;
    }
}

static void bms_handle_temperature_read(void)
{
    uint16_t value;

    if (bms_read_word(BMS8570_REG_TEMPERATURE, &value) != 0U)
    {
        bms.temperature = (int16_t)((int32_t)value - 2731);
        bms.temperature_valid = 1U;
        bms.temperature_sample_seq++;
    }
}

static void bms_handle_voltage_error_record_poll(void)
{
    BMS_Error_type record;

    if ((bms.error_v.count != 0U) &&
        (bms_read_voltage_error_data(bms.error_v.index, &record) != 0U))
    {
        bms.error_v = record;
    }
}

static void bms_handle_temperature_error_record_poll(void)
{
    BMS_Error_type record;

    if ((bms.error_t.count != 0U) &&
        (bms_read_temperature_error_data(bms.error_t.index, &record) != 0U))
    {
        bms.error_t = record;
    }
}

void BMS_Init(void)
{
    bms_reset_runtime_data();
    bms.crc_error_count = 0U;
    bms.i2c_error_count = 0U;
    s_pollTimer = 0U;
    s_regIndex = 0U;
}

uint8_t BMS_ReadRsoc(void)
{
    uint16_t value;

    if (bms_read_word(BMS8570_REG_RSOC, &value) == 0U)
    {
        return 0U;
    }

    bms.rsoc = (uint8_t)value;
    return 1U;
}

void BMS_Read_All(void)
{
    switch (s_regIndex)
    {
    case 0:
        (void)BMS_ReadRsoc();
        break;

    case 1:
        bms_handle_basic_word_read(BMS8570_REG_VOLTAGE, &bms.voltage);
        break;

    case 2:
        bms_handle_current_read();
        break;

    case 3:
        bms_handle_temperature_read();
        break;

    case 4:
        bms_handle_basic_word_read(BMS8570_REG_DESIGN_CAP, &bms.design_capacity);
        break;

    case 5:
        bms_handle_basic_word_read(BMS8570_REG_FULL_VOLT, &bms.full_charge_voltage);
        break;

    case 6:
        bms_handle_basic_word_read(BMS8570_REG_CELL2, &bms.cell_voltage2);
        break;

    case 7:
        bms_handle_basic_word_read(BMS8570_REG_CELL1, &bms.cell_voltage1);
        break;

    case 8:
        bms_handle_basic_word_read(BMS8570_REG_CYCLE_COUNT, &bms.cycle_count);
        break;

    case 9:
        bms_handle_basic_word_read(BMS8570_REG_FULL_CAP, &bms.full_charge_capacity);
        break;

    case 10:
        bms_handle_basic_word_read(BMS8570_REG_REMAIN_CAP, &bms.remaining_capacity);
        break;

    case 11:
    case 12:
        break;

    case 13:
        {
            uint16_t value;

            if (bms_read_word(BMS8570_REG_RSOH, &value) != 0U)
            {
                bms.rsoh = (uint8_t)value;
            }
        }
        break;

    case 14:
        (void)bms_write_rtc_unlock();
        break;

    case 15:
        (void)bms_read_rtc_datetime();
        break;

    case 16:
        {
            uint16_t value;

            (void)BMS_ReadVoltageErrorCount(&value);
        }
        break;

    case 17:
        if (bms.error_v.count != 0U)
        {
            (void)bms_select_error_record(BMS8570_CMD_READ_VOLT_ERROR, bms.error_v.index);
        }
        break;

    case 18:
        bms_handle_voltage_error_record_poll();
        break;

    case 19:
        {
            uint16_t value;

            (void)BMS_ReadTemperatureErrorCount(&value);
        }
        break;

    case 20:
        if (bms.error_t.count != 0U)
        {
            (void)bms_select_error_record(BMS8570_CMD_READ_TEMP_ERROR, bms.error_t.index);
        }
        break;

    case 21:
        bms_handle_temperature_error_record_poll();
        break;

    case 22:
        if (bms.set_rtc_flag != 0U)
        {
            bms.set_rtc_flag = 0U;
            (void)bms_write_rtc_datetime(bms.rtc_datetime);
        }
        break;

    case 23:
        (void)bms_read_block_u32_no_crc(BMS8570_REG_SAFETY_ALERT, &bms.safety_alert);
        break;

    case 24:
        (void)bms_read_block_u32_no_crc(BMS8570_REG_PF_ALERT, &bms.pf_alert);
        break;

    default:
        break;
    }

    bms_advance_poll_index();
}

uint8_t BMS_ReadVoltageErrorCount(uint16_t *count)
{
    uint16_t value;

    if (count == 0)
    {
        return 0U;
    }

    if (bms_read_word(BMS8570_REG_VOLT_ERR_COUNT, &value) == 0U)
    {
        return 0U;
    }

    bms.error_v.count = value;
    bms_update_error_index(value, &bms.error_v.index);
    *count = value;
    return 1U;
}

uint8_t BMS_ReadTemperatureErrorCount(uint16_t *count)
{
    uint16_t value;

    if (count == 0)
    {
        return 0U;
    }

    if (bms_read_word(BMS8570_REG_TEMP_ERR_COUNT, &value) == 0U)
    {
        return 0U;
    }

    bms.error_t.count = value;
    bms_update_error_index(value, &bms.error_t.index);
    *count = value;
    return 1U;
}

uint8_t BMS_ReadVoltageErrorRecord(uint8_t index, BMS_Error_type *record)
{
    if (bms_select_error_record(BMS8570_CMD_READ_VOLT_ERROR, index) == 0U)
    {
        return 0U;
    }

    if (bms_read_voltage_error_data(index, record) == 0U)
    {
        return 0U;
    }

    bms.error_v = *record;
    return 1U;
}

uint8_t BMS_ReadTemperatureErrorRecord(uint8_t index, BMS_Error_type *record)
{
    if (bms_select_error_record(BMS8570_CMD_READ_TEMP_ERROR, index) == 0U)
    {
        return 0U;
    }

    if (bms_read_temperature_error_data(index, record) == 0U)
    {
        return 0U;
    }

    bms.error_t = *record;
    return 1U;
}

void BMS_8570_TASK(void)
{
    s_pollTimer++;
    if (s_pollTimer >= BMS8570_POLL_PERIOD_MS)
    {
        s_pollTimer = 0U;
        BMS_Read_All();
    }
}
