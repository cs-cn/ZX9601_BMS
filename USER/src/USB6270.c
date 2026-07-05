/**
 * @file USB6270.c
 */

#include "..\inc\main.h"
#include "..\inc\USB6270.h"

#if ENABLE_USB6270

#define USB6270_ENABLE_ACTIVE_REPORT 0U

#define USB6270_FRAME_MAX          128U  /* 本地缓冲区支持的最大协议帧长度。 */
#define USB6270_REPORT_PERIOD_MS   1000U /* BMS 主动上报周期。 */
#define USB6270_RESPONSE_WAIT_MS   20U   /* 发送后等待响应再读取的时间。 */
#define USB6270_RX_POLL_PERIOD_MS  1U    /* 轮询主机下发帧的间隔。 */

/* i4s 帧格式：55 AA + 总长度小端 + 命令字 + 标志 + 数据域 + 校验和。 */
#define USB6270_FRAME_HEAD0        0x55U
#define USB6270_FRAME_HEAD1        0xAAU
#define USB6270_FRAME_MIN_LEN      7U
#define USB6270_FRAME_DATA_OFFSET  6U

/* Cmd 0x03/0x04 latest dynamic status dpids. */
#define USB6270_DPID_RSOC          0x01U
#define USB6270_DPID_RSOH          0x02U
#define USB6270_DPID_CYCLE_COUNT   0x03U
#define USB6270_DPID_VOLTAGE       0x04U
#define USB6270_DPID_CELL1         0x05U
#define USB6270_DPID_CELL2         0x06U
#define USB6270_DPID_CURRENT       0x07U
#define USB6270_DPID_TEMPERATURE   0x08U

#define USB6270_INFO_DPID_VENDOR       0x01U
#define USB6270_INFO_DPID_MODEL        0x02U
#define USB6270_INFO_DPID_DATE         0x03U
#define USB6270_INFO_DPID_SN           0x04U
#define USB6270_INFO_DPID_FW           0x05U
#define USB6270_INFO_DPID_BAT_MODEL    0x06U
#define USB6270_INFO_DPID_CELL1_CODE   0x07U
#define USB6270_INFO_DPID_CELL2_CODE   0x08U

#define USB6270_TYPE_RAW           0x00U
#define USB6270_TYPE_UINT8         0x02U
#define USB6270_TYPE_UINT16        0x04U
#define USB6270_TYPE_INT16         0x05U
#define USB6270_TYPE_UINT32        0x06U
#define USB6270_TYPE_STRING        0x07U
#define USB6270_TYPE_ENUM          0x08U

/* Cmd 0x06 请求子命令。 */
#define USB6270_HISTORY_SUB_STAT   0x00U /* 统计汇总。 */
#define USB6270_HISTORY_SUB_PAGE   0x01U /* 异常流水分页。 */
#define USB6270_HISTORY_SUB_CLEAR  0x02U /* 清空历史；010 不管理日志，因此不支持。 */

/* Cmd 0x06 使用的 dpid。 */
#define USB6270_HISTORY_DPID_SUB     0x01U /* 子命令。 */
#define USB6270_HISTORY_DPID_PAGE    0x02U /* 页码，从 0 开始。 */
#define USB6270_HISTORY_DPID_STAT    0x10U /* 状态码。 */
#define USB6270_HISTORY_DPID_SUMMARY 0x11U /* 统计列表，N x 9 字节。 */
#define USB6270_HISTORY_DPID_LIST    0x12U /* 分页流水列表，N x 7 字节。 */
#define USB6270_HISTORY_DPID_TOTAL   0x13U /* 异常总记录数。 */

/* Cmd 0x06 单次命令状态值。 */
#define USB6270_HISTORY_STATUS_OK        0x00U
#define USB6270_HISTORY_STATUS_FAIL      0x01U
#define USB6270_HISTORY_STATUS_UNSUPPORT 0x02U

/* Cmd 0x06 记录尺寸以及异常 bit 映射。 */
#define USB6270_HISTORY_PAGE_SIZE  10U /* 协议规定每页最多 10 条。 */
#define USB6270_HISTORY_REC_SIZE   7U  /* 单条流水：时间(4) + bit索引(1) + 数值(2)。 */
#define USB6270_HISTORY_STAT_SIZE  9U  /* 单条统计：bit索引(1) + 次数(2) + 时间(4) + 数值(2)。 */
#define USB6270_HISTORY_BIT_CHG_OT 0U  /* 充电过温。 */
#define USB6270_HISTORY_BIT_DSG_OT 1U  /* 放电过温。 */
#define USB6270_HISTORY_BIT_VENDOR 15U /* 厂商保留位：用于 8570 原始电压异常。 */

USB6270_Data_t gUsb6270;

#if USB6270_ENABLE_ACTIVE_REPORT
static uint16_t s_reportTimer;
#endif
static uint16_t s_rxPollTimer;
static uint8_t s_waitResponse;
static uint8_t s_waitTimer;
static uint8_t s_hostRequestFlag;
static uint8_t s_rxFrame[USB6270_FRAME_MAX];

static uint8_t USB6270_SendFrame(const uint8_t *frame, uint16_t len);

/* 将 2 个小端字节转换为 uint16_t。 */
static uint16_t USB6270_GetLe16(const uint8_t *data)
{
    return (uint16_t)data[0] | ((uint16_t)data[1] << 8);
}

/* 计算协议校验和：从帧头累加到校验和前一字节。 */
static uint8_t USB6270_Checksum(const uint8_t *data, uint16_t len)
{
    uint16_t i;
    uint8_t sum = 0U;

    if (data == 0)
    {
        return 0U;
    }

    for (i = 0U; i < len; i++)
    {
        sum = (uint8_t)(sum + data[i]);
    }

    return sum;
}

/* 写入 USB6270 一个邮箱寄存器，可携带帧数据。 */
static uint8_t USB6270_WriteReg(uint8_t reg, const uint8_t *data, uint16_t len)
{
    uint8_t buf[USB6270_FRAME_MAX + 1U];
    uint16_t i;

    if (len > USB6270_FRAME_MAX)
    {
        gUsb6270.frame_error_count++;
        return 0U;
    }

    buf[0] = reg;
    for (i = 0U; i < len; i++)
    {
        buf[1U + i] = data[i];
    }

    if (SoftI2C_PB_Write(USB6270_ADDR_7BIT, buf, (uint16_t)(len + 1U)) == 0U)
    {
        gUsb6270.i2c_error_count++;
        return 0U;
    }

    return 1U;
}

/* 读取 USB6270 一个邮箱寄存器。 */
static uint8_t USB6270_ReadReg(uint8_t reg, uint8_t *data, uint16_t len)
{
    if (SoftI2C_PB_WriteRead(USB6270_ADDR_7BIT, &reg, 1U, data, len) == 0U)
    {
        gUsb6270.i2c_error_count++;
        return 0U;
    }

    return 1U;
}

/* 根据命令字、标志位和 dpid 数据域构造完整 i4s 协议帧。 */
static uint8_t USB6270_BuildFrame(uint8_t cmd, uint8_t flag, const uint8_t *payload, uint16_t payloadLen, uint8_t *frame, uint16_t *frameLen)
{
    uint16_t totalLen;
    uint16_t i;

    if ((frame == 0) || (frameLen == 0) || ((payload == 0) && (payloadLen != 0U)))
    {
        return 0U;
    }

    totalLen = (uint16_t)(USB6270_FRAME_MIN_LEN + payloadLen);
    if (totalLen > USB6270_FRAME_MAX)
    {
        return 0U;
    }

    frame[0] = USB6270_FRAME_HEAD0;
    frame[1] = USB6270_FRAME_HEAD1;
    frame[2] = (uint8_t)totalLen;
    frame[3] = (uint8_t)(totalLen >> 8);
    frame[4] = cmd;
    frame[5] = flag;

    for (i = 0U; i < payloadLen; i++)
    {
        frame[USB6270_FRAME_DATA_OFFSET + i] = payload[i];
    }

    frame[totalLen - 1U] = USB6270_Checksum(frame, (uint16_t)(totalLen - 1U));
    *frameLen = totalLen;
    return 1U;
}

/* 追加一个 dpid 单元：dpid + type + len + value。 */
static uint8_t USB6270_AppendDpid(uint8_t *payload, uint16_t *pos, uint8_t dpid, uint8_t type, const uint8_t *value, uint8_t valueLen)
{
    uint16_t nextPos;
    uint8_t i;

    if ((payload == 0) || (pos == 0) || ((value == 0) && (valueLen != 0U)))
    {
        return 0U;
    }

    nextPos = (uint16_t)(*pos + 3U + valueLen);
    if ((uint16_t)(USB6270_FRAME_MIN_LEN + nextPos) > USB6270_FRAME_MAX)
    {
        return 0U;
    }

    payload[(*pos)++] = dpid;
    payload[(*pos)++] = type;
    payload[(*pos)++] = valueLen;

    for (i = 0U; i < valueLen; i++)
    {
        payload[(*pos)++] = value[i];
    }

    return 1U;
}

/* 追加一个 uint8 类型 dpid 单元。 */
static uint8_t USB6270_AppendU8(uint8_t *payload, uint16_t *pos, uint8_t dpid, uint8_t value)
{
    return USB6270_AppendDpid(payload, pos, dpid, USB6270_TYPE_UINT8, &value, 1U);
}

static uint8_t USB6270_AppendString(uint8_t *payload, uint16_t *pos, uint8_t dpid, const char *value)
{
    uint8_t len = 0U;

    if (value == 0)
    {
        return 0U;
    }

    while ((value[len] != '\0') && (len < 255U))
    {
        len++;
    }

    return USB6270_AppendDpid(payload, pos, dpid, USB6270_TYPE_STRING, (const uint8_t *)value, len);
}

/* 追加一个小端 16 位 dpid 单元。 */
static uint8_t USB6270_AppendLe16(uint8_t *payload, uint16_t *pos, uint8_t dpid, uint8_t type, uint16_t value)
{
    uint8_t data[2];

    data[0] = (uint8_t)value;
    data[1] = (uint8_t)(value >> 8);
    return USB6270_AppendDpid(payload, pos, dpid, type, data, 2U);
}

static uint8_t USB6270_AppendLe32(uint8_t *payload, uint16_t *pos, uint8_t dpid, uint32_t value)
{
    uint8_t data[4];

    data[0] = (uint8_t)value;
    data[1] = (uint8_t)(value >> 8);
    data[2] = (uint8_t)(value >> 16);
    data[3] = (uint8_t)(value >> 24);
    return USB6270_AppendDpid(payload, pos, dpid, USB6270_TYPE_UINT32, data, 4U);
}

/* 将 uint16_t 按小端序写入字节数组。 */
static void USB6270_PutLe16(uint8_t *data, uint16_t value)
{
    data[0] = (uint8_t)value;
    data[1] = (uint8_t)(value >> 8);
}

/* 将 uint32_t 按小端序写入字节数组。 */
static void USB6270_PutLe32(uint8_t *data, uint32_t value)
{
    data[0] = (uint8_t)value;
    data[1] = (uint8_t)(value >> 8);
    data[2] = (uint8_t)(value >> 16);
    data[3] = (uint8_t)(value >> 24);
}

/* 根据已准备好的数据域构造并发送协议帧。 */
static uint8_t USB6270_SendPayload(uint8_t cmd, uint8_t flag, const uint8_t *payload, uint16_t payloadLen)
{
    uint8_t frame[USB6270_FRAME_MAX];
    uint16_t frameLen = 0U;

    if (USB6270_BuildFrame(cmd, flag, payload, payloadLen, frame, &frameLen) == 0U)
    {
        gUsb6270.frame_error_count++;
        return 0U;
    }

    return USB6270_SendFrame(frame, frameLen);
}

/* 将 BMS8570 温度异常类型映射为协议异常 bit 索引。 */
/* Build latest dynamic status payload, excluding input/output power dpids. */
static uint8_t USB6270_BuildDynamicPayload(uint8_t *payload, uint16_t *payloadLen)
{
    if ((payload == 0) || (payloadLen == 0))
    {
        return 0U;
    }

    *payloadLen = 0U;
    gUsb6270.rsoc = bms.rsoc;
    gUsb6270.rsoh = bms.rsoh;
    gUsb6270.cycle_count = bms.cycle_count;
    gUsb6270.voltage = bms.voltage;
    gUsb6270.cell_voltage1 = bms.cell_voltage1;
    gUsb6270.cell_voltage2 = bms.cell_voltage2;
    gUsb6270.current = bms.current;
    gUsb6270.temperature = bms.temperature;

    if (USB6270_AppendU8(payload, payloadLen, USB6270_DPID_RSOC, bms.rsoc) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendU8(payload, payloadLen, USB6270_DPID_RSOH, bms.rsoh) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendLe16(payload, payloadLen, USB6270_DPID_CYCLE_COUNT, USB6270_TYPE_UINT16, bms.cycle_count) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendLe16(payload, payloadLen, USB6270_DPID_VOLTAGE, USB6270_TYPE_UINT16, bms.voltage) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendLe16(payload, payloadLen, USB6270_DPID_CELL1, USB6270_TYPE_UINT16, bms.cell_voltage1) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendLe16(payload, payloadLen, USB6270_DPID_CELL2, USB6270_TYPE_UINT16, bms.cell_voltage2) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendLe16(payload, payloadLen, USB6270_DPID_CURRENT, USB6270_TYPE_INT16, (uint16_t)bms.current) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendLe16(payload, payloadLen, USB6270_DPID_TEMPERATURE, USB6270_TYPE_INT16, (uint16_t)bms.temperature) == 0U)
    {
        return 0U;
    }

    return 1U;
}

static uint8_t USB6270_SendBasicInfo(void)
{
    uint8_t payload[USB6270_FRAME_MAX - USB6270_FRAME_MIN_LEN];
    uint16_t payloadLen = 0U;

    if (USB6270_AppendString(payload, &payloadLen, USB6270_INFO_DPID_VENDOR, "ZM") == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendString(payload, &payloadLen, USB6270_INFO_DPID_MODEL, "NY-CDD01") == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendLe32(payload, &payloadLen, USB6270_INFO_DPID_DATE, 20260603UL) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendString(payload, &payloadLen, USB6270_INFO_DPID_SN, "TKW7DEG63-BAA2606030001") == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendString(payload, &payloadLen, USB6270_INFO_DPID_FW, "S02-V1.0.0") == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendString(payload, &payloadLen, USB6270_INFO_DPID_BAT_MODEL, "INR21700/50E") == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendString(payload, &payloadLen, USB6270_INFO_DPID_CELL1_CODE, "JQCT82Y915281J") == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendString(payload, &payloadLen, USB6270_INFO_DPID_CELL2_CODE, "JQCT82Y915282J") == 0U)
    {
        return 0U;
    }

    return USB6270_SendPayload(USB6270_CMD_BASIC, 0U, payload, payloadLen);
}

static uint8_t USB6270_SendDynamicStatus(uint8_t cmd)
{
    uint8_t payload[USB6270_FRAME_MAX - USB6270_FRAME_MIN_LEN];
    uint16_t payloadLen = 0U;

    if (USB6270_BuildDynamicPayload(payload, &payloadLen) == 0U)
    {
        return 0U;
    }

    return USB6270_SendPayload(cmd, 0U, payload, payloadLen);
}

static uint8_t USB6270_HistoryBitFromTempType(uint16_t type)
{
    if (type == 1U)
    {
        return USB6270_HISTORY_BIT_CHG_OT;
    }
    if (type == 2U)
    {
        return USB6270_HISTORY_BIT_DSG_OT;
    }
    return USB6270_HISTORY_BIT_VENDOR;
}

/* 返回较大的 uint16_t 值，用作电压异常代表值。 */
static uint16_t USB6270_MaxU16(uint16_t a, uint16_t b)
{
    return (a > b) ? a : b;
}

/* 填充一条 Cmd 0x06 流水记录：时间(4) + bit索引(1) + 数值(2)。 */
static void USB6270_FillHistoryRecord(uint8_t *data, uint32_t timestamp, uint8_t bitIndex, uint16_t value)
{
    USB6270_PutLe32(&data[0], timestamp);
    data[4] = bitIndex;
    USB6270_PutLe16(&data[5], value);
}

/* 填充一条 Cmd 0x06 统计记录：bit索引 + 次数 + 最近时间 + 最近数值。 */
static void USB6270_FillHistoryStat(uint8_t *data, uint8_t bitIndex, uint16_t count, uint32_t timestamp, uint16_t value)
{
    data[0] = bitIndex;
    USB6270_PutLe16(&data[1], count);
    USB6270_PutLe32(&data[3], timestamp);
    USB6270_PutLe16(&data[7], value);
}

/* 通过 USB6270 写长度/写数据寄存器发送完整协议帧。 */
static uint8_t USB6270_SendFrame(const uint8_t *frame, uint16_t len)
{
    uint8_t lenBuf[2];

    if ((frame == 0) || (len < USB6270_FRAME_MIN_LEN) || (len > USB6270_FRAME_MAX))
    {
        gUsb6270.frame_error_count++;
        return 0U;
    }

    lenBuf[0] = (uint8_t)len;
    lenBuf[1] = (uint8_t)(len >> 8);

    if (USB6270_WriteReg(USB6270_REG_WRITE_LEN, lenBuf, 2U) == 0U)
    {
        return 0U;
    }

    return USB6270_WriteReg(USB6270_REG_WRITE_DATA, frame, len);
}

/* 通过 USB6270 读长度/读数据寄存器读取完整协议帧。 */
static uint8_t USB6270_ReadFrame(uint8_t *frame, uint16_t *len)
{
    uint8_t lenBuf[2] = {0U};
    uint16_t frameLen;

    if ((frame == 0) || (len == 0))
    {
        return 0U;
    }

    if (USB6270_ReadReg(USB6270_REG_READ_LEN, lenBuf, 2U) == 0U)
    {
        return 0U;
    }

    frameLen = USB6270_GetLe16(lenBuf);
    if (frameLen == 0U)
    {
        *len = 0U;
        return 1U;
    }

    if ((frameLen < USB6270_FRAME_MIN_LEN) || (frameLen > USB6270_FRAME_MAX))
    {
        gUsb6270.frame_error_count++;
        return 0U;
    }

    if (USB6270_ReadReg(USB6270_REG_READ_DATA, frame, frameLen) == 0U)
    {
        return 0U;
    }

    *len = frameLen;
    return 1U;
}

/* 解析动态状态 dpid，并更新到 gUsb6270 缓存。 */
static uint8_t USB6270_ParseDpid(uint8_t dpid, uint8_t type, const uint8_t *value, uint8_t valueLen)
{
    (void)type;

    if (value == 0)
    {
        return 0U;
    }

    switch (dpid)
    {
    case USB6270_DPID_RSOC:
        if (valueLen == 1U)
        {
            gUsb6270.rsoc = value[0];
        }
        break;

    case USB6270_DPID_VOLTAGE:
        if (valueLen == 2U)
        {
            gUsb6270.voltage = USB6270_GetLe16(value);
        }
        break;

    case USB6270_DPID_CELL1:
        if (valueLen == 2U)
        {
            gUsb6270.cell_voltage1 = USB6270_GetLe16(value);
        }
        break;

    case USB6270_DPID_CELL2:
        if (valueLen == 2U)
        {
            gUsb6270.cell_voltage2 = USB6270_GetLe16(value);
        }
        break;

    case USB6270_DPID_CURRENT:
        if (valueLen == 2U)
        {
            gUsb6270.current = (int16_t)USB6270_GetLe16(value);
        }
        break;

    case USB6270_DPID_TEMPERATURE:
        if (valueLen == 2U)
        {
            gUsb6270.temperature = (int16_t)USB6270_GetLe16(value);
        }
        break;

    case USB6270_DPID_RSOH:
        if (valueLen == 1U)
        {
            gUsb6270.rsoh = value[0];
        }
        break;

    case USB6270_DPID_CYCLE_COUNT:
        if (valueLen == 2U)
        {
            gUsb6270.cycle_count = USB6270_GetLe16(value);
        }
        break;

    default:
        break;
    }

    return 1U;
}

/* 从主机请求帧中提取 Cmd 0x06 子命令和页码。 */
static uint8_t USB6270_ParseHistoryRequest(const uint8_t *frame, uint16_t len, uint8_t *subCmd, uint8_t *page)
{
    uint16_t pos;
    uint8_t dpid;
    uint8_t type;
    uint8_t valueLen;

    if ((frame == 0) || (subCmd == 0) || (page == 0) || (len < USB6270_FRAME_MIN_LEN))
    {
        return 0U;
    }

    *subCmd = USB6270_HISTORY_SUB_STAT;
    *page = 0U;
    pos = USB6270_FRAME_DATA_OFFSET;
    while ((uint16_t)(pos + 3U) <= (uint16_t)(len - 1U))
    {
        dpid = frame[pos++];
        type = frame[pos++];
        valueLen = frame[pos++];
        if ((uint16_t)(pos + valueLen) > (uint16_t)(len - 1U))
        {
            return 0U;
        }

        if ((dpid == USB6270_HISTORY_DPID_SUB) && (valueLen == 1U))
        {
            (void)type;
            *subCmd = frame[pos];
        }
        else if ((dpid == USB6270_HISTORY_DPID_PAGE) && (valueLen == 1U))
        {
            (void)type;
            *page = frame[pos];
        }

        pos = (uint16_t)(pos + valueLen);
    }

    return 1U;
}

/* 回复 Cmd 0x06，仅包含子命令回显和状态码。 */
static uint8_t USB6270_SendHistoryStatus(uint8_t subCmd, uint8_t status)
{
    uint8_t payload[16];
    uint16_t payloadLen = 0U;

    if (USB6270_AppendDpid(payload, &payloadLen, USB6270_HISTORY_DPID_SUB, USB6270_TYPE_ENUM, &subCmd, 1U) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendU8(payload, &payloadLen, USB6270_HISTORY_DPID_STAT, status) == 0U)
    {
        return 0U;
    }

    return USB6270_SendPayload(USB6270_CMD_HISTORY, 0U, payload, payloadLen);
}

/* 回复 Cmd 0x06 子命令 0x00：电压/温度异常统计汇总。 */
static uint8_t USB6270_SendHistorySummary(void)
{
    uint8_t payload[48];
    uint8_t stats[USB6270_HISTORY_STAT_SIZE * 2U];
    uint16_t payloadLen = 0U;
    uint16_t voltageCount = bms.error_v.count;
    uint16_t temperatureCount = bms.error_t.count;
    uint8_t subCmd = USB6270_HISTORY_SUB_STAT;
    uint8_t status = USB6270_HISTORY_STATUS_OK;
    uint8_t tempBit = USB6270_HISTORY_BIT_VENDOR;
    uint16_t voltValue = 0U;

    if (voltageCount != 0U)
    {
        voltValue = USB6270_MaxU16(bms.error_v.info.voltage.cell1_mv,
                                   bms.error_v.info.voltage.cell2_mv);
    }
    if (temperatureCount != 0U)
    {
        tempBit = USB6270_HistoryBitFromTempType(bms.error_t.info.temperature.type);
    }

    USB6270_FillHistoryStat(&stats[0],
                            USB6270_HISTORY_BIT_VENDOR,
                            voltageCount,
                            bms.error_v.info.voltage.timestamp,
                            voltValue);
    USB6270_FillHistoryStat(&stats[USB6270_HISTORY_STAT_SIZE],
                            tempBit,
                            temperatureCount,
                            bms.error_t.info.temperature.timestamp,
                            bms.error_t.info.temperature.value);

    if (USB6270_AppendDpid(payload, &payloadLen, USB6270_HISTORY_DPID_SUB, USB6270_TYPE_ENUM, &subCmd, 1U) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendU8(payload, &payloadLen, USB6270_HISTORY_DPID_STAT, status) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendDpid(payload, &payloadLen, USB6270_HISTORY_DPID_SUMMARY, USB6270_TYPE_RAW, stats, (uint8_t)sizeof(stats)) == 0U)
    {
        return 0U;
    }

    return USB6270_SendPayload(USB6270_CMD_HISTORY, 0U, payload, payloadLen);
}

/* Reply Cmd 0x06 page from cached BMS8570 records only; do not access I2C1 here. */
static uint8_t USB6270_SendHistoryPage(uint8_t page)
{
    uint8_t payload[USB6270_FRAME_MAX - USB6270_FRAME_MIN_LEN];
    uint8_t list[USB6270_HISTORY_PAGE_SIZE * USB6270_HISTORY_REC_SIZE];
    uint16_t payloadLen = 0U;
    uint16_t voltageCount = bms.error_v.count;
    uint16_t temperatureCount = bms.error_t.count;
    uint16_t totalCount = (uint16_t)(voltageCount + temperatureCount);
    uint16_t start = (uint16_t)((uint16_t)page * USB6270_HISTORY_PAGE_SIZE);
    uint16_t offset = start;
    uint8_t recordCount = 0U;
    uint8_t subCmd = USB6270_HISTORY_SUB_PAGE;

    while ((recordCount < USB6270_HISTORY_PAGE_SIZE) && (offset < totalCount))
    {
        if ((offset < voltageCount) &&
            (recordCount == 0U) &&
            (bms.error_v.index != 0xFFU))
        {
            USB6270_FillHistoryRecord(&list[(uint16_t)recordCount * USB6270_HISTORY_REC_SIZE],
                                      bms.error_v.info.voltage.timestamp,
                                      USB6270_HISTORY_BIT_VENDOR,
                                      USB6270_MaxU16(bms.error_v.info.voltage.cell1_mv,
                                                    bms.error_v.info.voltage.cell2_mv));
            recordCount++;
        }
        else if ((offset >= voltageCount) &&
                 (recordCount == 0U) &&
                 (bms.error_t.index != 0xFFU))
        {
            USB6270_FillHistoryRecord(&list[(uint16_t)recordCount * USB6270_HISTORY_REC_SIZE],
                                      bms.error_t.info.temperature.timestamp,
                                      USB6270_HistoryBitFromTempType(bms.error_t.info.temperature.type),
                                      bms.error_t.info.temperature.value);
            recordCount++;
        }
        offset++;
    }

    if (USB6270_AppendDpid(payload, &payloadLen, USB6270_HISTORY_DPID_SUB, USB6270_TYPE_ENUM, &subCmd, 1U) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendU8(payload, &payloadLen, USB6270_HISTORY_DPID_STAT, USB6270_HISTORY_STATUS_OK) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendLe16(payload, &payloadLen, USB6270_HISTORY_DPID_TOTAL, USB6270_TYPE_UINT16, totalCount) == 0U)
    {
        return 0U;
    }
    if (USB6270_AppendDpid(payload, &payloadLen, USB6270_HISTORY_DPID_LIST, USB6270_TYPE_RAW, list, (uint8_t)((uint16_t)recordCount * USB6270_HISTORY_REC_SIZE)) == 0U)
    {
        return 0U;
    }

    return USB6270_SendPayload(USB6270_CMD_HISTORY, 0U, payload, payloadLen);
}

static uint8_t USB6270_HandleHistoryFrame(const uint8_t *frame, uint16_t len)
{
    uint8_t subCmd;
    uint8_t page;

    if (USB6270_ParseHistoryRequest(frame, len, &subCmd, &page) == 0U)
    {
        return USB6270_SendHistoryStatus(USB6270_HISTORY_SUB_STAT, USB6270_HISTORY_STATUS_FAIL);
    }

    if (subCmd == USB6270_HISTORY_SUB_STAT)
    {
        return USB6270_SendHistorySummary();
    }
    if (subCmd == USB6270_HISTORY_SUB_PAGE)
    {
        return USB6270_SendHistoryPage(page);
    }
    if (subCmd == USB6270_HISTORY_SUB_CLEAR)
    {
        return USB6270_SendHistoryStatus(subCmd, USB6270_HISTORY_STATUS_UNSUPPORT);
    }

    return USB6270_SendHistoryStatus(subCmd, USB6270_HISTORY_STATUS_UNSUPPORT);
}

/* 校验接收帧，然后处理 Cmd 0x06 或解析动态状态 dpid。 */
static uint8_t USB6270_ParseFrame(const uint8_t *frame, uint16_t len)
{
    uint16_t totalLen;
    uint16_t pos;
    uint8_t dpid;
    uint8_t type;
    uint8_t valueLen;

    if ((frame == 0) || (len < USB6270_FRAME_MIN_LEN))
    {
        gUsb6270.frame_error_count++;
        return 0U;
    }

    totalLen = USB6270_GetLe16(&frame[2]);
    if ((frame[0] != USB6270_FRAME_HEAD0) || (frame[1] != USB6270_FRAME_HEAD1) || (totalLen != len))
    {
        gUsb6270.frame_error_count++;
        return 0U;
    }

    if (USB6270_Checksum(frame, (uint16_t)(len - 1U)) != frame[len - 1U])
    {
        gUsb6270.checksum_error_count++;
        return 0U;
    }

    gUsb6270.rx_len = len;
    if (frame[4] == USB6270_CMD_BASIC)
    {
        s_hostRequestFlag = 1U;
        return USB6270_SendBasicInfo();
    }
    if (frame[4] == USB6270_CMD_DYNAMIC)
    {
        s_hostRequestFlag = 1U;
        return USB6270_SendDynamicStatus(USB6270_CMD_DYNAMIC);
    }
    if (frame[4] == USB6270_CMD_HISTORY)
    {
        s_hostRequestFlag = 1U;
        return USB6270_HandleHistoryFrame(frame, len);
    }

    pos = USB6270_FRAME_DATA_OFFSET;
    while ((uint16_t)(pos + 3U) <= (uint16_t)(len - 1U))
    {
        dpid = frame[pos++];
        type = frame[pos++];
        valueLen = frame[pos++];
        if ((uint16_t)(pos + valueLen) > (uint16_t)(len - 1U))
        {
            gUsb6270.frame_error_count++;
            return 0U;
        }

        (void)USB6270_ParseDpid(dpid, type, &frame[pos], valueLen);
        pos = (uint16_t)(pos + valueLen);
    }

    return 1U;
}

void USB6270_Init(void)
{
    gUsb6270.rsoc = 0U;
    gUsb6270.rsoh = 0U;
    gUsb6270.voltage = 0U;
    gUsb6270.cell_voltage1 = 0U;
    gUsb6270.cell_voltage2 = 0U;
    gUsb6270.current = 0;
    gUsb6270.temperature = 0;
    gUsb6270.cycle_count = 0U;
    gUsb6270.system_exception = 0U;
    gUsb6270.rx_len = 0U;
    gUsb6270.checksum_error_count = 0U;
    gUsb6270.frame_error_count = 0U;
    gUsb6270.i2c_error_count = 0U;
#if USB6270_ENABLE_ACTIVE_REPORT
    s_reportTimer = 0U;
#endif
    s_rxPollTimer = 0U;
    s_waitResponse = 0U;
    s_waitTimer = 0U;
    s_hostRequestFlag = 0U;
}

uint8_t USB6270_HasHostRequest(void)
{
    uint8_t active = s_hostRequestFlag;

    s_hostRequestFlag = 0U;
    return active;
}

uint8_t USB6270_QueryDynamic(void)
{
    uint8_t frame[USB6270_FRAME_MIN_LEN];
    uint16_t frameLen = 0U;

    if (USB6270_BuildFrame(USB6270_CMD_DYNAMIC, 0U, 0, 0U, frame, &frameLen) == 0U)
    {
        gUsb6270.frame_error_count++;
        return 0U;
    }

    return USB6270_SendFrame(frame, frameLen);
}

uint8_t USB6270_ReportBms8570(void)
{
    uint8_t payload[USB6270_FRAME_MAX - USB6270_FRAME_MIN_LEN];
    uint16_t payloadLen = 0U;
    uint16_t exception = 0U;

    if (bms.i2c_error_count != 0U)
    {
        exception |= 0x0001U;
    }
    if (bms.crc_error_count != 0U)
    {
        exception |= 0x0002U;
    }

    gUsb6270.system_exception = exception;

    if (USB6270_BuildDynamicPayload(payload, &payloadLen) == 0U)
    {
        gUsb6270.frame_error_count++;
        return 0U;
    }

    return USB6270_SendPayload(USB6270_CMD_REPORT, 0U, payload, payloadLen);
}

void USB6270_Print(void)
{
}

void USB6270_Task1ms(void)
{
    uint16_t rxLen;

    if (s_waitResponse != 0U)
    {
        s_waitTimer++;
        if (s_waitTimer >= USB6270_RESPONSE_WAIT_MS)
        {
            s_waitTimer = 0U;
            s_waitResponse = 0U;
            if (USB6270_ReadFrame(s_rxFrame, &rxLen) != 0U)
            {
                if (rxLen != 0U)
                {
                    (void)USB6270_ParseFrame(s_rxFrame, rxLen);
                    USB6270_Print();
                }
            }
        }
        return;
    }

    s_rxPollTimer++;
    if (s_rxPollTimer >= USB6270_RX_POLL_PERIOD_MS)
    {
        s_rxPollTimer = 0U;
        if (USB6270_ReadFrame(s_rxFrame, &rxLen) != 0U)
        {
            if (rxLen != 0U)
            {
                (void)USB6270_ParseFrame(s_rxFrame, rxLen);
                USB6270_Print();
                return;
            }
        }
    }

#if USB6270_ENABLE_ACTIVE_REPORT
    s_reportTimer++;
    if (s_reportTimer >= USB6270_REPORT_PERIOD_MS)
    {
        s_reportTimer = 0U;
        if (USB6270_ReportBms8570() != 0U)
        {
            USB6270_Print();
            s_waitResponse = 1U;
            s_waitTimer = 0U;
        }
    }
#endif
}

#endif /* ENABLE_USB6270 */
