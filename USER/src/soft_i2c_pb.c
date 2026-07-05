/**
 * @file soft_i2c_pb.c
 */

#include "..\inc\main.h"
#include "..\inc\soft_i2c_pb.h"

#define SOFT_I2C_PB_DELAY_COUNT  20U
#define SOFT_I2C_PB_ACK_TIMEOUT  200U

#define SOFT_I2C_PB_SDA_PIN      GPIO_PIN_5
#define SOFT_I2C_PB_SCL_PIN      GPIO_PIN_6

#define SOFT_I2C_PB_SDA_HIGH()   GPIO_WritePin(CW_GPIOB, SOFT_I2C_PB_SDA_PIN, GPIO_Pin_SET)
#define SOFT_I2C_PB_SDA_LOW()    GPIO_WritePin(CW_GPIOB, SOFT_I2C_PB_SDA_PIN, GPIO_Pin_RESET)
#define SOFT_I2C_PB_SCL_HIGH()   GPIO_WritePin(CW_GPIOB, SOFT_I2C_PB_SCL_PIN, GPIO_Pin_SET)
#define SOFT_I2C_PB_SCL_LOW()    GPIO_WritePin(CW_GPIOB, SOFT_I2C_PB_SCL_PIN, GPIO_Pin_RESET)
#define SOFT_I2C_PB_SDA_READ()   PB05_GETVALUE()

static volatile uint8_t s_softI2cPbBusy;

uint8_t SoftI2C_PB_IsBusy(void)
{
    return s_softI2cPbBusy;
}

static void SoftI2C_PB_Delay(void)
{
    volatile uint16_t i;

    for (i = 0U; i < SOFT_I2C_PB_DELAY_COUNT; i++)
    {
        __NOP();
    }
}

static void SoftI2C_PB_Start(void)
{
    SOFT_I2C_PB_SDA_HIGH();
    SOFT_I2C_PB_SCL_HIGH();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SDA_LOW();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SCL_LOW();
    SoftI2C_PB_Delay();
}

static void SoftI2C_PB_Stop(void)
{
    SOFT_I2C_PB_SDA_LOW();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SCL_HIGH();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SDA_HIGH();
    SoftI2C_PB_Delay();
}

static void SoftI2C_PB_SendAck(void)
{
    SOFT_I2C_PB_SDA_LOW();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SCL_HIGH();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SCL_LOW();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SDA_HIGH();
}

static void SoftI2C_PB_SendNack(void)
{
    SOFT_I2C_PB_SDA_HIGH();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SCL_HIGH();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SCL_LOW();
    SoftI2C_PB_Delay();
}

static uint8_t SoftI2C_PB_WaitAck(void)
{
    uint16_t timeout = SOFT_I2C_PB_ACK_TIMEOUT;

    SOFT_I2C_PB_SDA_HIGH();
    SoftI2C_PB_Delay();
    SOFT_I2C_PB_SCL_HIGH();
    SoftI2C_PB_Delay();

    while (SOFT_I2C_PB_SDA_READ() != 0U)
    {
        if (timeout == 0U)
        {
            SOFT_I2C_PB_SCL_LOW();
            return 0U;
        }
        timeout--;
    }

    SOFT_I2C_PB_SCL_LOW();
    SoftI2C_PB_Delay();
    return 1U;
}

static uint8_t SoftI2C_PB_WriteByte(uint8_t data)
{
    uint8_t i;

    for (i = 0U; i < 8U; i++)
    {
        SOFT_I2C_PB_SCL_LOW();
        SoftI2C_PB_Delay();

        if ((data & 0x80U) != 0U)
        {
            SOFT_I2C_PB_SDA_HIGH();
        }
        else
        {
            SOFT_I2C_PB_SDA_LOW();
        }

        SoftI2C_PB_Delay();
        SOFT_I2C_PB_SCL_HIGH();
        SoftI2C_PB_Delay();
        data <<= 1;
    }

    SOFT_I2C_PB_SCL_LOW();
    SOFT_I2C_PB_SDA_HIGH();
    SoftI2C_PB_Delay();
    return SoftI2C_PB_WaitAck();
}

static uint8_t SoftI2C_PB_ReadByte(uint8_t ack)
{
    uint8_t i;
    uint8_t data = 0U;

    SOFT_I2C_PB_SDA_HIGH();
    for (i = 0U; i < 8U; i++)
    {
        SOFT_I2C_PB_SCL_LOW();
        SoftI2C_PB_Delay();
        SOFT_I2C_PB_SCL_HIGH();
        SoftI2C_PB_Delay();
        data <<= 1;
        if (SOFT_I2C_PB_SDA_READ() != 0U)
        {
            data |= 0x01U;
        }
    }

    SOFT_I2C_PB_SCL_LOW();
    if (ack != 0U)
    {
        SoftI2C_PB_SendAck();
    }
    else
    {
        SoftI2C_PB_SendNack();
    }

    return data;
}

static void SoftI2C_PB_RecoverBus(void)
{
    uint8_t i;

    SOFT_I2C_PB_SDA_HIGH();
    SOFT_I2C_PB_SCL_HIGH();
    SoftI2C_PB_Delay();

    if (SOFT_I2C_PB_SDA_READ() == 0U)
    {
        for (i = 0U; i < 9U; i++)
        {
            SOFT_I2C_PB_SCL_LOW();
            SoftI2C_PB_Delay();
            SOFT_I2C_PB_SCL_HIGH();
            SoftI2C_PB_Delay();
        }
    }

    SoftI2C_PB_Stop();
}

void SoftI2C_PB_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    PB05_AFx_GPIO();
    PB06_AFx_GPIO();
    PB05_DIGTAL_ENABLE();
    PB06_DIGTAL_ENABLE();
    PB05_PUR_DISABLE();
		PB06_PUR_DISABLE();

    GPIO_InitStructure.Pins = SOFT_I2C_PB_SDA_PIN | SOFT_I2C_PB_SCL_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);

    SOFT_I2C_PB_SDA_HIGH();
    SOFT_I2C_PB_SCL_HIGH();
    SoftI2C_PB_RecoverBus();
}

uint8_t SoftI2C_PB_Write(uint8_t dev_addr_7bit, const uint8_t *data, uint16_t len)
{
    uint16_t i;
    uint8_t ret = 1U;

    if ((data == 0) && (len != 0U))
    {
        return 0U;
    }

    s_softI2cPbBusy = 1U;
    SoftI2C_PB_Start();
    if (SoftI2C_PB_WriteByte((uint8_t)(dev_addr_7bit << 1)) == 0U)
    {
        ret = 0U;
    }
    else
    {
        for (i = 0U; i < len; i++)
        {
            if (SoftI2C_PB_WriteByte(data[i]) == 0U)
            {
                ret = 0U;
                break;
            }
        }
    }
    SoftI2C_PB_Stop();
    s_softI2cPbBusy = 0U;

    return ret;
}

uint8_t SoftI2C_PB_WriteRead(uint8_t dev_addr_7bit, const uint8_t *wdata, uint16_t wlen, uint8_t *rdata, uint16_t rlen)
{
    uint16_t i;
    uint8_t ret = 1U;

    if (((wdata == 0) && (wlen != 0U)) || ((rdata == 0) && (rlen != 0U)))
    {
        return 0U;
    }

    s_softI2cPbBusy = 1U;
    SoftI2C_PB_Start();
    if (SoftI2C_PB_WriteByte((uint8_t)(dev_addr_7bit << 1)) == 0U)
    {
        ret = 0U;
    }
    else
    {
        for (i = 0U; i < wlen; i++)
        {
            if (SoftI2C_PB_WriteByte(wdata[i]) == 0U)
            {
                ret = 0U;
                break;
            }
        }
    }

    if ((ret != 0U) && (rlen != 0U))
    {
        SoftI2C_PB_Start();
        if (SoftI2C_PB_WriteByte((uint8_t)((dev_addr_7bit << 1) | 0x01U)) == 0U)
        {
            ret = 0U;
        }
        else
        {
            for (i = 0U; i < rlen; i++)
            {
                rdata[i] = SoftI2C_PB_ReadByte((i < (uint16_t)(rlen - 1U)) ? 1U : 0U);
            }
        }
    }

    SoftI2C_PB_Stop();
    s_softI2cPbBusy = 0U;

    return ret;
}

uint8_t SoftI2C_PB_WriteReg(uint8_t dev_addr_7bit, uint8_t reg, uint8_t data)
{
    uint8_t buf[2];

    buf[0] = reg;
    buf[1] = data;
    return SoftI2C_PB_Write(dev_addr_7bit, buf, 2U);
}

uint8_t SoftI2C_PB_WriteReg16(uint8_t dev_addr_7bit, uint16_t reg, uint8_t data)
{
    uint8_t buf[3];

    buf[0] = (uint8_t)(reg >> 8);
    buf[1] = (uint8_t)(reg & 0xFFU);
    buf[2] = data;
    return SoftI2C_PB_Write(dev_addr_7bit, buf, 3U);
}
uint8_t SoftI2C_PB_ReadRegs(uint8_t dev_addr_7bit, uint8_t reg, uint8_t *data, uint16_t len)
{
    return SoftI2C_PB_WriteRead(dev_addr_7bit, &reg, 1U, data, len);
}

uint8_t SoftI2C_PB_ReadReg16(uint8_t dev_addr_7bit, uint16_t reg, uint8_t *data)
{
    return SoftI2C_PB_ReadRegs16(dev_addr_7bit, reg, data, 1U);
}

uint8_t SoftI2C_PB_ReadRegs16(uint8_t dev_addr_7bit, uint16_t reg, uint8_t *data, uint16_t len)
{
    uint8_t reg_buf[2];

    reg_buf[0] = (uint8_t)(reg >> 8);
    reg_buf[1] = (uint8_t)(reg & 0xFFU);
    return SoftI2C_PB_WriteRead(dev_addr_7bit, reg_buf, 2U, data, len);
}
