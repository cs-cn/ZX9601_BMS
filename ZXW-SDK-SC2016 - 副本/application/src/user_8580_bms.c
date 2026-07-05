/* include ------------------------------------------------------------------*/
#include "all.h"
#include <stdint.h>
#if ENABLE_8580_BMS


/* private define -----------------------------------------------------------*/

/* private variables --------------------------------------------------------*/

/* public function prototype ------------------------------------------------*/
BMS_Data_t bms;

/* private function prototype -----------------------------------------------*/

/* CRC校验函数 需要加上地址寄存器*/
static bool bms_check_crc(uint8_t reg, uint8_t *data, uint8_t data_len)
{
    uint8_t pec_buf[15];

    uint8_t addr_w = (BMS_ADDR << 1) | 0;
    uint8_t addr_r = (BMS_ADDR << 1) | 1;

    pec_buf[0] = addr_w;
    pec_buf[1] = reg;
    pec_buf[2] = addr_r; 

    for (uint8_t i = 0; i < data_len; i++)
    {
        pec_buf[3 + i] = data[i];
    }

    uint8_t crc = crc8_calculate(pec_buf, 3 + data_len);

    return (crc == data[data_len]);  
}

/* 二级指令发送带上CRC，需要加上地址寄存器校验*/
static void bms_write_with_crc(uint8_t reg, uint8_t *data, uint8_t len)
{
    uint8_t buf[10];
    uint8_t pec_buf[10];

    memcpy(buf, data, len);

    uint8_t addr_w = (BMS_ADDR << 1);   // 7bit地址

    pec_buf[0] = addr_w;
    pec_buf[1] = reg;

    memcpy(&pec_buf[2], data, len);

    buf[len] = crc8_calculate(pec_buf, len + 2);

    iicm_write_byte(BMS_IIC_ID,BMS_ADDR,reg,buf,len + 1);   
}
/* RTC 时间戳转换为年月日时分秒 */
// static void rtc_timestamp_to_datetime(uint32_t ts, rtc_datetime_t *dt)
// {
//     uint32_t days = ts / 86400;
//     uint32_t rem  = ts % 86400;

//     dt->hour = rem / 3600;
//     rem %= 3600;
//     dt->min  = rem / 60;
//     dt->sec  = rem % 60;

//     dt->year = 1970;
//     dt->month = 1;
//     dt->day = days + 1; // 简化版本
// }


void BMS_Read_All(void)
{
    static uint8_t idx = 0; // 轮询寄存器索引
    static uint8_t data_buf[15] = {0};
    static uint8_t write_data_buf[8] = {0};

    // 每次最多读取 BMS_POLL_STEP 个寄存器
    for (uint8_t i = 0; i < BMS_POLL_STEP; i++)
    {
        switch (idx)
        {
        case 0: // RSOC
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_RSOC, data_buf, 3);//多读一个CRC来校验
            if (bms_check_crc(BMS_REG_RSOC, data_buf, 2))//校验通过才更新数据
            {
                bms.rsoc = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 1:// 电池总压
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_VOLTAGE, data_buf, 3);
            if (bms_check_crc(BMS_REG_VOLTAGE, data_buf, 2))
            {
                bms.voltage = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 2:// 电流
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_CURRENT, data_buf, 3);
            if (bms_check_crc(BMS_REG_CURRENT, data_buf, 2))
            {
                bms.current = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 3:// 温度
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_TEMPERATURE, data_buf, 3);
            if (bms_check_crc(BMS_REG_TEMPERATURE, data_buf, 2))
            {
                bms.Temperature = (data_buf[0] | (data_buf[1] << 8)) - 2731;//放大10倍让整数表示
            }
            break;

        case 4:// 电芯电压4
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_CELL_VOLTAGE_4, data_buf, 3);
            if (bms_check_crc(BMS_REG_CELL_VOLTAGE_4, data_buf, 2))
            {
                bms.cell_voltage4 = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 5:// 电芯电压3
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_CELL_VOLTAGE_3, data_buf, 3);
            if (bms_check_crc(BMS_REG_CELL_VOLTAGE_3, data_buf, 2))
            {
                bms.cell_voltage3 = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 6:// 电芯电压2
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_CELL_VOLTAGE_2, data_buf, 3);
            if (bms_check_crc(BMS_REG_CELL_VOLTAGE_2, data_buf, 2))
            {
                bms.cell_voltage2 = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 7:// 电芯电压1
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_CELL_VOLTAGE_1, data_buf, 3);
            if (bms_check_crc(BMS_REG_CELL_VOLTAGE_1, data_buf, 2))
            {
                bms.cell_voltage1 = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 8:// 循环次数
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_CYCLE_COUNT, data_buf, 3);
            if (bms_check_crc(BMS_REG_CYCLE_COUNT, data_buf, 2))
            {
                bms.cycle_count = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 9:// 满充容量
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_FULL_CHARGE_CAP, data_buf, 3);
            if (bms_check_crc(BMS_REG_FULL_CHARGE_CAP, data_buf, 2))
            {
                bms.full_charge_capacity = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 10:// 剩余容量
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_REMAINING_CAP, data_buf, 3);
            if (bms_check_crc(BMS_REG_REMAINING_CAP, data_buf, 2))
            {
                bms.remaining_capacity = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 11:// 生产日期
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_Product_DATE, data_buf, 3);
            if (bms_check_crc(BMS_REG_Product_DATE, data_buf, 2))
            {
                bms.product_time = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 12:// 生产编号
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_Product_ID, data_buf, 3);
            if (bms_check_crc(BMS_REG_Product_ID, data_buf, 2))
            {
                bms.product_id = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 13:// RSOH
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_RSOH, data_buf, 3);
            if (bms_check_crc(BMS_REG_RSOH, data_buf, 2))
            {
                bms.rsoh = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 14: // RTC 先写再读
            write_data_buf[0] = 0x02;   // 数据长度
            write_data_buf[1] = 0xB8;   // data
            write_data_buf[2] = 0x00; 
            bms_write_with_crc(BMS_REG_NEW_NATION, write_data_buf, 3);//二级指令把上面数据打包加上CRC发送
            break;
        case 15: // 时间戳（4 字节）
            iicm_read_byte(BMS_IIC_ID,BMS_ADDR, BMS_REG_NEW_NATION, data_buf, 8);
            if (bms_check_crc(BMS_REG_NEW_NATION, data_buf, 7))
            {
                bms.rtc_datetime = data_buf[3] | (data_buf[4] << 8) |(data_buf[5] << 16) | (data_buf[6] << 24);
            }
            break;
        case 16: // 电压异常数量
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_VOLT_ERR_COUNT, data_buf, 3);
            if (bms_check_crc(BMS_REG_VOLT_ERR_COUNT, data_buf, 2))
            {
                bms.error_v.num = data_buf[0] | (data_buf[1] << 8);
            }
            break;
        case 17: // 电压异常记录发送
            write_data_buf[0] = 0x02;   // 数据长度
            write_data_buf[1] = bms.error_v.index;   // index 0 表示第一条异常记录
            write_data_buf[2] = 0x00; 
            bms_write_with_crc(BMS_REG_VOLT_ERR_DATA, write_data_buf, 3);
            break;
        case 18:// 电压异常记录读取
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_VOLT_ERR_DATA, data_buf, 20);
            bms.error_v.timestamp = data_buf[1] | (data_buf[2] << 8) |(data_buf[3] << 16) | (data_buf[4] << 24);
            bms.error_v.info.voltage.cell1_mv = data_buf[5] | (data_buf[6] << 8);
            bms.error_v.info.voltage.cell2_mv = data_buf[7] | (data_buf[8] << 8);
            bms.error_v.info.voltage.cell3_mv = data_buf[9] | (data_buf[10] << 8);
            bms.error_v.info.voltage.cell4_mv = data_buf[11] | (data_buf[12] << 8);
            break;
        case 19: // 温度异常数量
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_TEMP_ERR_COUNT, data_buf, 3);
            if (bms_check_crc(BMS_REG_TEMP_ERR_COUNT, data_buf, 2))
            {
                bms.error_t.num = data_buf[0] | (data_buf[1] << 8);
            }
            break;
        case 20: // 温度异常记录发送
            write_data_buf[0] = 0x02;   // 数据长度
            write_data_buf[1] = bms.error_t.index;   // index 0 表示第一条异常记录
            write_data_buf[2] = 0x00; 
            bms_write_with_crc(BMS_REG_TEMP_ERR_DATA, write_data_buf, 3);
            break;
        case 21:// 温度异常记录读取
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_TEMP_ERR_DATA, data_buf, 20);
            bms.error_t.timestamp = data_buf[1] | (data_buf[2] << 8) |(data_buf[3] << 16) | (data_buf[4] << 24);
            bms.error_t.info.temperature.value = data_buf[5] | (data_buf[6] << 8);
            bms.error_t.info.temperature.type = data_buf[7] | (data_buf[8] << 8);
            break;

        case 22://  设计容量
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_DESIGN_CAP, data_buf, 3);
            if (bms_check_crc(BMS_REG_DESIGN_CAP, data_buf, 2))
            {
                bms.design_capacity = data_buf[0] | (data_buf[1] << 8);
            }
            break;
        
        case 23://  设计电压
            iicm_read_byte(BMS_IIC_ID, BMS_ADDR, BMS_REG_DESIGN_VOLTAGE, data_buf, 3);
            if (bms_check_crc(BMS_REG_DESIGN_VOLTAGE, data_buf, 2))
            {
                bms.design_voltage = data_buf[0] | (data_buf[1] << 8);
            }
            break;

        case 24:// 后续一些特定寄存器写入（一次）
            if (bms.set_rtc_flag)//修改RTC
            {
                bms.set_rtc_flag = 0;
                write_data_buf[0] = 0x06;   // 数据长度
                write_data_buf[1] = 0xB8;   // data
                write_data_buf[2] = 0x00;   //修改RTC时间寄存器
                write_data_buf[3] = 0x00; 
                write_data_buf[4] = 0x00; 
                write_data_buf[5] = 0x00; 
                bms_write_with_crc(BMS_REG_NEW_NATION, write_data_buf, 7);//二级指令把上面数据打包加上CRC发送
            }
            break;
            
        default:
            break;
        }

        idx++;
        if (idx >= BMS_REG_TOTAL)
            idx = 0; // 循环回到第一个寄存器
    }
}

void BMS_Print(void)
{
    static uint16_t timer_test2 = 0;

    if (!systick_timeout(&timer_test2, 1000))
        return;
    PRINT((LOG_APP | INFO), "RSOC: %d %%  ", bms.rsoc);
    PRINT((LOG_APP | INFO), "Voltage: %d mV  ", bms.voltage);
    PRINT((LOG_APP | INFO), "Current: %d mA  ", bms.current);
    PRINT((LOG_APP | INFO), "Temperature: %d  ", bms.Temperature);

    PRINT((LOG_APP | INFO), "Cell4: %d mV  ", bms.cell_voltage4);
    PRINT((LOG_APP | INFO), "Cell3: %d mV  ", bms.cell_voltage3);
    PRINT((LOG_APP | INFO), "Cell2: %d mV  ", bms.cell_voltage2);
    PRINT((LOG_APP | INFO), "Cell1: %d mV  ", bms.cell_voltage1);
    PRINT((LOG_POWER | INFO), "" NEWLINE);

    PRINT((LOG_APP | INFO), "cycle_count: %d  ", bms.cycle_count);
    PRINT((LOG_APP | INFO), "FullChargeCap: %d  ", bms.full_charge_capacity);
    PRINT((LOG_APP | INFO), "RemainingCap: %d  ", bms.remaining_capacity);
    PRINT((LOG_APP | INFO), "product_id: %d  ", bms.product_id);
    PRINT((LOG_APP | INFO), "RSOH: %d %%  ", bms.rsoh);
    PRINT((LOG_APP | INFO), "DesignCap: %d  ", bms.design_capacity);
    PRINT((LOG_APP | INFO), "DesignVoltage: %d mV  ", bms.design_voltage);
    PRINT((LOG_POWER | INFO), "" NEWLINE);

    PRINT((LOG_APP | INFO), "Product Date: %04d-%02d-%02d  ",
        ((bms.product_time >> 9) & 0x7F) + 1980,
        (bms.product_time >> 5) & 0x0F,
        bms.product_time & 0x1F);

    PRINT((LOG_APP | INFO), "RTC Time: %d" NEWLINE,bms.rtc_datetime);
    PRINT((LOG_POWER | INFO), "" NEWLINE);

    PRINT((LOG_APP | INFO), "Error V Time: %d %d %x ",
        bms.error_v.num,
        bms.error_v.index,
        bms.error_v.timestamp);
    PRINT((LOG_APP | INFO), "Cell1 MV: %d mV  ", bms.error_v.info.voltage.cell1_mv);
    PRINT((LOG_APP | INFO), "Cell2 MV: %d mV  ", bms.error_v.info.voltage.cell2_mv);
    PRINT((LOG_APP | INFO), "Cell3 MV: %d mV  ", bms.error_v.info.voltage.cell3_mv);
    PRINT((LOG_APP | INFO), "Cell4 MV: %d mV  ", bms.error_v.info.voltage.cell4_mv);
    PRINT((LOG_POWER | INFO), "" NEWLINE);

    PRINT((LOG_APP | INFO), "Error T Time: %d %d %x ",
        bms.error_t.num,
        bms.error_t.index,
        bms.error_t.timestamp);
    PRINT((LOG_APP | INFO), "Temperature Type: %d  ", bms.error_t.info.temperature.type);
    PRINT((LOG_APP | INFO), "Temperature Value: %d  ", bms.error_t.info.temperature.value);
    PRINT((LOG_POWER | INFO), "" NEWLINE);
}

void BMS_8580_TASK(void)
{
    static uint16_t bms_read_ts = 0;

    if (systick_timeout(&bms_read_ts, 20))
    {
        BMS_Read_All();
    }
    // BMS_Print();
}

// void BMS_TEST(void)//测试IIC读
// {
//     static uint16_t timer_test = 0;
//     uint16_t timer_buf = 0;

//     if (systick_timeout(&timer_test, 2000)) {
//         iicm_read_byte(BMS_IIC_ID,0x18BMS_ADDR,,(uint8_t*)&timer_buf,DATA_LEN);
//         PRINT((LOG_APP | INFO), "BMS_TEST: %04X " NEWLINE, timer_buf);
//     }
// }

#endif
