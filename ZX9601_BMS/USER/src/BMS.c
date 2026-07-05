/**
 * @file main.c
 * @author WHXY
 * @brief
 * @version 0.1
 * @date 2024-08-07
 *
 * @copyright Copyright (c) 2021
 *
 */
/*******************************************************************************
*
* 代码许可和免责信息
* 武汉芯源半导体有限公司授予您使用所有编程代码示例的非专属的版权许可，您可以由此
* 生成根据您的特定需要而定制的相似功能。根据不能被排除的任何法定保证，武汉芯源半
* 导体有限公司及其程序开发商和供应商对程序或技术支持（如果有）不提供任何明示或暗
* 含的保证或条件，包括但不限于暗含的有关适销性、适用于某种特定用途和非侵权的保证
* 或条件。
* 无论何种情形，武汉芯源半导体有限公司及其程序开发商或供应商均不对下列各项负责，
* 即使被告知其发生的可能性时，也是如此：数据的丢失或损坏；直接的、特别的、附带的
* 或间接的损害，或任何后果性经济损害；或利润、业务、收入、商誉或预期可节省金额的
* 损失。
* 某些司法辖区不允许对直接的、附带的或后果性的损害有任何的排除或限制，因此某些或
* 全部上述排除或限制可能并不适用于您。
*
*******************************************************************************/
#include "..\inc\main.h"
#include "..\inc\BMS.h"

// ==================== 常量配置区     ===============
const uint16_t C_cap_design=5000;
    
// product_date[8] = {世纪前缀, 年, 月, 日, 星期, 小时, 分钟, 秒}
// BCD格式: 2026年4月16日 星期4 12:30:00
const uint8_t  product_date[8]={0x20,0x26,0x04,0x21,0x02,0x12,0x00,0x00};
const uint8_t  product_brand[16]={"ZXWTEK"};
const uint8_t  product_ID[16]={"NEW_3C_1BAT_DEMO"};
const uint8_t  product_factory[16]={"ZXW_LAB"};
const uint8_t  bat_manufacturer[16]={"unknow"};
const uint8_t  product_SN[16]={"1234567890123456"};



#define SendLen_max  20           //发送数据最大长度，超出回0xFF
// ====================================================


uint8_t u8Senddata[SendLen_max] = {0};
uint8_t u8Recdata[16]= {0};
uint8_t u8Recdata_out[16]= {0};
uint8_t u8RecvCnt_out;

uint8_t u8RecvCnt = 0, u8SendCnt = 0, u8RecvOverFlower = 0;
uint8_t u8ReadPtr = 0;
uint8_t u8SendLen;



#define CMD_workst          0x01

#define CMD_temp_c          0x10
#define CMD_bat_v           0x11
#define CMD_bat_i           0x12
#define CMD_bat_avgi        0x13
#define CMD_bat_percent     0x14
#define CMD_health_percent  0x15
#define CMD_used_loop       0x16
#define CMD_full_v          0x17
#define CMD_err_num         0x18
                
#define CMD_cap_design      0x20
#define CMD_cap_full        0x21
#define CMD_cap_now         0x22

#define CMD_product_date    0x30
#define CMD_RTC             0x31
                
#define CMD_product_brand      0x40
#define CMD_product_ID         0x41
#define CMD_product_factory    0x42
#define CMD_bat_manufacturer   0x43
#define CMD_product_SN         0x44

#define CMD_get_err_log        0xA0
#define CMD_set_info           0xC0
#define CMD_cap_info           0xF0
#define CMD_cap_info_write     0xF1
#define CAP_INFO_WRITE_OK      0x00
#define CAP_INFO_WRITE_LEN_ERR 0x01
#define CAP_INFO_WRITE_CS_ERR  0x02
#define CAP_INFO_WRITE_FL_ERR  0x03
void sub_return_workst(void);
                
void sub_return_temp_c(void);
void sub_return_bat_v(void); 
void sub_return_bat_i(void);
void sub_return_bat_avgi(void);
void sub_return_bat_percent(void);
void sub_return_health_percent(void);
void sub_return_used_loop(void);
void sub_return_full_v(void);
void sub_return_err_num(void);
                
void sub_return_cap_design(void);
void sub_return_cap_full(void);
void sub_return_cap_now(void);

void sub_return_product_date(void);
void sub_return_RTC(void);
                
void sub_return_product_brand(void);
void sub_return_product_ID(void);
void sub_return_product_factory(void);
void sub_return_bat_manufacturer(void);
void sub_return_product_SN(void);

void sub_get_err_log(void);
void sub_set_info(void);

void sub_return_null(void);
void sub_return_cap_info (void);
static void sub_send_cap_info_packet(uint8_t subCmd, uint16_t percent, uint16_t cycleCount, uint8_t status);




void sub_bms_comm(void)
{
    if(u8RecvCnt_out)
    {
        #if __DEBUG_LOG_comm
        uint8_t i;
        printf("i2c_W:");
        for(i=0;i<u8RecvCnt_out;i++)
        {
            printf("%X ", u8Recdata_out[i]);
        }
        #endif
        
        switch(u8Recdata_out[0])
        {
            case CMD_workst:            sub_return_workst(); break;
                    
            case CMD_temp_c:            sub_return_temp_c(); break;
            case CMD_bat_v:             sub_return_bat_v(); break;
            case CMD_bat_i:             sub_return_bat_i(); break;
            case CMD_bat_avgi:          sub_return_bat_avgi(); break;
            case CMD_bat_percent:       sub_return_bat_percent(); break;
            case CMD_health_percent:    sub_return_health_percent(); break;
            case CMD_used_loop:         sub_return_used_loop(); break;
            case CMD_full_v:            sub_return_full_v(); break;
            case CMD_err_num:           sub_return_err_num(); break;
            
            case CMD_cap_design:        sub_return_cap_design(); break;
            case CMD_cap_full:          sub_return_cap_full(); break;
            case CMD_cap_now:           sub_return_cap_now(); break;
            
            case CMD_product_date:      sub_return_product_date(); break;
            case CMD_RTC:               sub_return_RTC(); break;
                    
            case CMD_product_brand:     sub_return_product_brand(); break;
            case CMD_product_ID:        sub_return_product_ID(); break;
            case CMD_product_factory:   sub_return_product_factory(); break;
            case CMD_bat_manufacturer:  sub_return_bat_manufacturer(); break;
            case CMD_product_SN:        sub_return_product_SN(); break;
			case CMD_cap_info:           sub_return_cap_info(); break;  //临时代替，后续完善返回设计容量、满充容量、当前容量等信息			
						case CMD_get_err_log:       sub_get_err_log(); break;
            case CMD_set_info:        	sub_set_info(); break;
							
            default:                    sub_return_null(); break;
        }
        
        Cnt_time_to_sleep=C_OT_sleep;               //重置休眠时间
        u8RecvCnt_out=0;
    }
}


uint8_t cal_recv_checksum(uint8_t len)
{
    uint8_t i;
    uint8_t cs = 0;
    for (i = 0; i < (len - 1); i++)
    {
        cs += u8Recdata_out[i];
    }
    return cs;
}

uint8_t cal_send_checksum(uint8_t len)
{
    uint8_t i;
    uint8_t cs=0;
    for(i=0;i<(len-1);i++)
    {
        cs+=u8Senddata[i];
    }
    return cs;
}



void sub_return_workst(void)
{
    u8SendLen=3;
    u8Senddata[0] = CMD_workst;
    u8Senddata[1] = gBMS_ST;
    u8Senddata[2] = cal_send_checksum(u8SendLen);
    #if __DEBUG_LOG_comm
        printf("workst=%x \n", gBMS_ST);
    #endif  
}
                
void sub_return_temp_c(void)
{
    u8SendLen=4;
    u8Senddata[0] = CMD_temp_c;
    u8Senddata[1] = NTC_T;
    u8Senddata[2] = NTC_T>>8;
    u8Senddata[3] = cal_send_checksum(u8SendLen);

    #if __DEBUG_LOG_comm
        printf("NTC_T=%.1f C \n", ((float)NTC_T/100-273.15));
    #endif
}
void sub_return_bat_v(void)
{
    u8SendLen=4;
    u8Senddata[0] = CMD_bat_v;
    u8Senddata[1] = BAT_V;
    u8Senddata[2] = BAT_V>>8;
    u8Senddata[3] = cal_send_checksum(u8SendLen);
    
    #if __DEBUG_LOG_comm
    printf("BAT_V=%d mv\n", BAT_V);
    #endif
}
void sub_return_bat_i(void)
{
    u8SendLen=4;
    u8Senddata[0] = CMD_bat_i;
    u8Senddata[1] = BAT_I;
    u8Senddata[2] = BAT_I>>8;
    u8Senddata[3] = cal_send_checksum(u8SendLen);
    
    #if __DEBUG_LOG_comm
    printf("BAT_I=%d mv\n", BAT_I);
    #endif 
}
void sub_return_bat_avgi(void)
{
    u8SendLen=4;
    u8Senddata[0] = CMD_bat_i;
    u8Senddata[1] = BAT_I;
    u8Senddata[2] = BAT_I>>8;
    u8Senddata[3] = cal_send_checksum(u8SendLen);
    
    #if __DEBUG_LOG_comm
    printf("BAT_I=%d mv\n", BAT_I);
    #endif 
}
void sub_return_bat_percent(void)
{
    u8SendLen=4;
    u8Senddata[0] = CMD_bat_percent;
    u8Senddata[1] = (uint8_t)(gLatestPercent & 0xFFU);
    u8Senddata[2] = (uint8_t)((gLatestPercent >> 8) & 0xFFU);
    u8Senddata[3] = cal_send_checksum(u8SendLen);
}
void sub_return_health_percent(void)
{
    
}
void sub_return_used_loop(void)
{
    u8SendLen=4;
    u8Senddata[0] = CMD_used_loop;
    u8Senddata[1] = (uint8_t)(gLatestCycleCount & 0xFFU);
    u8Senddata[2] = (uint8_t)((gLatestCycleCount >> 8) & 0xFFU);
    u8Senddata[3] = cal_send_checksum(u8SendLen);
}
void sub_return_full_v(void)
{
    
}

void sub_return_err_num(void)
{
    u8SendLen=4;
    u8Senddata[0] = CMD_err_num;
    u8Senddata[1] = ERR_num;
    u8Senddata[2] = ERR_num>>8;
    u8Senddata[3] = cal_send_checksum(u8SendLen);
}

void sub_return_cap_design(void)
{
    u8SendLen=4;
    u8Senddata[0] = CMD_bat_i;
    u8Senddata[1] = C_cap_design%256;
    u8Senddata[2] = C_cap_design>>8;
    u8Senddata[3] = cal_send_checksum(u8SendLen);
    
    #if __DEBUG_LOG_comm
    printf("cap_design=%d mah\n", C_cap_design);
    #endif 
}
void sub_return_cap_full(void)
{
    
}
void sub_return_cap_now(void)
{
    
}

void sub_return_product_date(void)
{
    uint8_t i;
    //RTC_DateTypeDef RTC_Data;
    //RTC_TimeTypeDef RTC_time;
    
    //RTC_GetDate(&RTC_Data);
    //RTC_GetTime(&RTC_time);
    
    u8SendLen=10;
    u8Senddata[0] = CMD_RTC;
    /*
    u8Senddata[1] = product_date[0];
    u8Senddata[2] = product_date[1];
    u8Senddata[3] = product_date[2];
    u8Senddata[4] = product_date[3];
    u8Senddata[5] = product_date[4];
    u8Senddata[6] = product_date[5];
    u8Senddata[7] = product_date[6];
    u8Senddata[8] = product_date[7];
    u8Senddata[9] = cal_send_checksum(u8SendLen);
    */
    for(i=1;i<(u8SendLen-1);i++)
    {
        u8Senddata[i]=  product_date[i-1];
    }
    u8Senddata[i] = cal_send_checksum(u8SendLen);
    #if __DEBUG_LOG_comm
    printf("product_Date: 20%02x/%02x/%02x(week%x).Time is %02x:%02x:%02x\r\n", product_date[1], product_date[2], product_date[3], product_date[4], product_date[5],product_date[6], product_date[7]);
    #endif
}
                
void sub_return_RTC(void)
{
    RTC_DateTypeDef RTC_Data;
    RTC_TimeTypeDef RTC_time;
		#if 1
    if (u8RecvCnt_out == 9)  // 上位机发送校准命令：CMD(1) + 年月日星期时分秒(7) + 校验和(1) = 9字节
    {
        uint8_t calc_cs = cal_recv_checksum(u8RecvCnt_out);
        if (calc_cs != u8Recdata_out[8])
        {
            #if __DEBUG_LOG_comm
            printf("[RTC SET] Checksum error! recv=0x%02x, calc=0x%02x\r\n",
                   u8Recdata_out[8], calc_cs);
            #endif
            u8SendLen = 2;
            return;
        }

				
				RTC_Data.Year   = u8Recdata_out[1];
        RTC_Data.Month  = u8Recdata_out[2];
        RTC_Data.Day    = u8Recdata_out[3];
        RTC_Data.Week   = u8Recdata_out[4];
				RTC_SetDate(&RTC_Data);
        
				RTC_time.H24=0x01;
				RTC_time.AMPM=0x01;
        RTC_time.Hour   = u8Recdata_out[5];
        RTC_time.Minute = u8Recdata_out[6];
        RTC_time.Second = u8Recdata_out[7];
				RTC_SetTime(&RTC_time);



        #if __DEBUG_LOG_comm
        printf("[RTC SET] Date: 20%02x/%02x/%02x(week%02x) %02x:%02x:%02x\r\n",
               RTC_Data.Year, RTC_Data.Month, RTC_Data.Day, RTC_Data.Week,
               RTC_time.Hour, RTC_time.Minute, RTC_time.Second);
        #endif
    }
	#endif
    RTC_GetDate(&RTC_Data);

    RTC_GetTime(&RTC_time);

    u8SendLen = 10;
    u8Senddata[0] = CMD_RTC;
    u8Senddata[1] = 0x20;
    u8Senddata[2] = RTC_Data.Year;
    u8Senddata[3] = RTC_Data.Month;
    u8Senddata[4] = RTC_Data.Day;
    u8Senddata[5] = RTC_Data.Week;
    u8Senddata[6] = RTC_time.Hour;
    u8Senddata[7] = RTC_time.Minute;
    u8Senddata[8] = RTC_time.Second;
    u8Senddata[9] = cal_send_checksum(u8SendLen);
    #if __DEBUG_LOG_comm
    printf(".Date is 20%02x/%02x/%02x(week%x).Time is %02x:%02x:%02x\r\n", RTC_Data.Year, RTC_Data.Month, RTC_Data.Day, RTC_Data.Week, RTC_time.Hour,RTC_time.Minute, RTC_time.Second);
    #endif
}
                
void sub_return_product_brand(void)
{
    uint8_t i;

    u8SendLen=18;
    u8Senddata[0] = CMD_product_brand;
    
    for(i=1;i<(u8SendLen-1);i++)
    {
        u8Senddata[i]=  product_brand[i-1];
    }
    u8Senddata[i] = cal_send_checksum(u8SendLen);
    #if __DEBUG_LOG_comm
    printf("product_brand: %.*s",16, product_brand);
    #endif
}
void sub_return_product_ID(void)
{
    uint8_t i;

    u8SendLen=18;
    u8Senddata[0] = CMD_product_ID;
    
    for(i=1;i<(u8SendLen-1);i++)
    {
        u8Senddata[i]=  product_ID[i-1];
    }
    u8Senddata[i] = cal_send_checksum(u8SendLen); 
    #if __DEBUG_LOG_comm
    printf("product_ID: %.*s",16, product_ID);
    #endif
}
void sub_return_product_factory(void)
{
    uint8_t i;

    u8SendLen=18;
    u8Senddata[0] = CMD_product_factory;
    
    for(i=1;i<(u8SendLen-1);i++)
    {
        u8Senddata[i]=  product_factory[i-1];
    }
    u8Senddata[i] = cal_send_checksum(u8SendLen);  
    #if __DEBUG_LOG_comm
    printf("product_factory: %.*s",16, product_factory);
    #endif
}
void sub_return_bat_manufacturer(void)
{
    uint8_t i;

    u8SendLen=18;
    u8Senddata[0] = CMD_bat_manufacturer;
    
    for(i=1;i<(u8SendLen-1);i++)
    {
        u8Senddata[i]=  bat_manufacturer[i-1];
    }
    u8Senddata[i] = cal_send_checksum(u8SendLen); 
    #if __DEBUG_LOG_comm
    printf("bat_manufacturer: %.*s",16, bat_manufacturer);
    #endif
}

void sub_return_product_SN(void)
{
    uint8_t i;

    u8SendLen=18;
    u8Senddata[0] = CMD_product_SN;
    
    for(i=1;i<(u8SendLen-1);i++)
    {
        u8Senddata[i]=  product_SN[i-1];
    }
    u8Senddata[i] = cal_send_checksum(u8SendLen); 
    #if __DEBUG_LOG_comm
    printf("product_SN: %.*s",16, product_SN);
    #endif
}


void sub_get_err_log(void)
{
    uint8_t i;
    uint16_t reqIndex;
    uint32_t addr;

    u8SendLen=18;
    u8Senddata[0] = CMD_get_err_log;
		//u8Senddata[1] = u8Recdata_out[1];
		//u8Senddata[2] = u8Recdata_out[2];
		//u8Senddata[3] = BAT_V>>8;
		//u8Senddata[4] = BAT_V;
	  //u8Senddata[5] = BAT_I>>8;
    //u8Senddata[6] = BAT_I;
		//u8Senddata[7] = NTC_T>>8;
		//u8Senddata[8] = NTC_T;
	
		//u8Senddata[9] = u8Recdata_out[1];		//状态

    reqIndex = (uint16_t)(((uint16_t)u8Recdata_out[2] << 8) | u8Recdata_out[1]);

    /* 上位机请求的是“第几笔有效错误日志”：
       第 1 笔对应最早写入的有效日志，第 ERR_num 笔对应最新日志；
       超出当前有效日志数量时，返回 0xFF 填充的空日志。 */
    if ((reqIndex > 0U) && (reqIndex <= ERR_num))
    {
        addr = 0x8000U + (((uint32_t)reqIndex - 1U) * 16U);

        for(i=0;i<16;i++)
        {
            u8Senddata[1+i] =  *((volatile uint8_t *)(addr+i));
        }
    }
    else
    {
        for(i=0;i<16;i++)
        {
            u8Senddata[1+i] = 0xff;
        }
    }
    

    u8Senddata[17] = cal_send_checksum(u8SendLen); 
    #if __DEBUG_LOG_comm
    printf("product_SN: %.*s",16, product_SN);
    #endif
}
uint32_t days, remaining_sec;

#define IsLeapYear(y) (((y)%4==0 && (y)%100!=0) || ((y)%400==0))

// ======================== BCD转Unix时间戳函数 ================================
// 将BCD格式日期时间转换为Unix时间戳
static uint32_t BCD_To_Unix(RTC_DateTypeDef *RTC_Date, RTC_TimeTypeDef *RTC_Time)
{
    #if __DEBUG_LOG_comm
    printf("[BCD2U] RAW: Y=%02X M=%02X D=%02X H=%02X:%02X:%02X\r\n",
           RTC_Date->Year, RTC_Date->Month, RTC_Date->Day,
           RTC_Time->Hour, RTC_Time->Minute, RTC_Time->Second);
    #endif

    // BCD转十进制
    uint16_t year = 2000 + ((RTC_Date->Year >> 4) * 10 + (RTC_Date->Year & 0x0F));
    uint8_t month = ((RTC_Date->Month >> 4) * 10 + (RTC_Date->Month & 0x0F));
    uint8_t day = ((RTC_Date->Day >> 4) * 10 + (RTC_Date->Day & 0x0F));
    uint8_t hour = ((RTC_Time->Hour >> 4) * 10 + (RTC_Time->Hour & 0x0F));
    uint8_t minute = ((RTC_Time->Minute >> 4) * 10 + (RTC_Time->Minute & 0x0F));
    uint8_t second = ((RTC_Time->Second >> 4) * 10 + (RTC_Time->Second & 0x0F));

    #if __DEBUG_LOG_comm
    printf("[BCD2U] DEC: Y=%d M=%d D=%d H=%d:%d:%d\r\n",
           year, month, day, hour, minute, second);
    #endif

    // 计算总天数
    uint32_t total_days = 0;
    for (uint16_t y = 1970; y < year; y++)
    {
        total_days += IsLeapYear(y) ? 366 : 365;
    }

    static const uint8_t days_of_month[2][12] = {
        {31,28,31,30,31,30,31,31,30,31,30,31},
        {31,29,31,30,31,30,31,31,30,31,30,31}
    };
    uint8_t leap = IsLeapYear(year);
    for (uint8_t m = 1; m < month; m++)
    {
        total_days += days_of_month[leap][m - 1];
    }
    total_days += day - 1;

    #if __DEBUG_LOG_comm
    printf("[BCD2U] days=%lu leap=%d\r\n", total_days, leap);
    #endif

    // 时区修正：减去8小时(UTC)
    if (hour < 8) hour += 24;
    hour -= 8;

    uint32_t result = total_days * 86400UL + hour * 3600UL + minute * 60UL + second;
    #if __DEBUG_LOG_comm
    printf("[BCD2U] result=%lu (0x%08lX)\r\n", result, result);
    #endif
    return result;
}
// ======================== Unix时间戳转BCD函数 ==================================
// 将Unix时间戳(小端序4字节)转换为BCD格式的日期时间
static void Unix_To_BCD(uint32_t unix_ts, uint8_t *pBCD)
{
    
    uint16_t year = 1970;
    uint8_t month = 1, day = 1, hour, minute, second;
    uint8_t days_per_month;

    static const uint8_t days_of_month[2][12] = {
        {31,28,31,30,31,30,31,31,30,31,30,31},  // 非闰年
        {31,29,31,30,31,30,31,31,30,31,30,31}   // 闰年
    };

    uint32_t total_days = unix_ts / 86400UL;
    uint32_t remaining_sec = unix_ts % 86400UL;

    uint32_t days = total_days;

    hour   = remaining_sec / 3600;
    minute = (remaining_sec % 3600) / 60;
    second = remaining_sec % 60;

    // 时区修正：北京时区 UTC+8
    hour = (hour + 8) % 24;

    while (1) {
        uint16_t days_in_year = IsLeapYear(year) ? 366 : 365;
        if (days >= days_in_year) {
            days -= days_in_year;
            year++;
        } else {
            break;
        }
    }

    for (month = 1; month <= 12; month++) {
        days_per_month = days_of_month[IsLeapYear(year)][month - 1];
        if (days >= days_per_month) {
            days -= days_per_month;
        } else {
            break;
        }
    }
    day = days + 1;

    // 计算星期：RTC驱动格式 0=星期日, 1=星期一, ..., 6=星期六
    // 1970-01-01 是星期四(4)，weekday = (total_days + 4) % 7
    uint8_t weekday = (total_days + 4) % 7;

    pBCD[0] = 0x20;                                          // 世纪 = 20xx
    pBCD[1] = ((year % 100) / 10) << 4 | (year % 100) % 10; // 年
    pBCD[2] = (month / 10) << 4 | month % 10;               // 月
    pBCD[3] = (day / 10) << 4 | day % 10;                   // 日
    pBCD[4] = weekday;                                        // 星期
    pBCD[5] = (hour / 10) << 4 | hour % 10;                 // 时
    pBCD[6] = (minute / 10) << 4 | minute % 10;             // 分
    pBCD[7] = (second / 10) << 4 | second % 10;             // 秒
}
#undef IsLeapYear
uint32_t unix;
void sub_set_info(void)
{
    RTC_DateTypeDef RTC_Data;
    RTC_TimeTypeDef RTC_time;
    uint32_t unix_ts;
    uint8_t bcd[8];

    RTC_GetDate(&RTC_Data);
    RTC_GetTime(&RTC_time);
    #if __DEBUG_LOG_comm
    printf("[DEBUG] Before set: Y=%02x M=%02x D=%02x W=%02x H=%02x\r\n",
           RTC_Data.Year, RTC_Data.Month, RTC_Data.Day, RTC_Data.Week, RTC_time.Hour);
    #endif

    // 上位机发送格式: CMD(1) + 0x31(1) + Unix时间戳(4字节小端序) + 校验和(1) = 7字节
    if (u8RecvCnt_out == 7 && u8Recdata_out[1] == 0x31)
    {
        uint8_t calc_cs = cal_recv_checksum(u8RecvCnt_out);
        if (calc_cs != u8Recdata_out[6])
        {
            #if __DEBUG_LOG_comm
            printf("[RTC SET] Checksum error!\r\n");
            #endif
            u8SendLen = 2;
            return;
        }

        // 解析Unix时间戳(小端序: 低位在前)
        unix_ts = ((uint32_t)u8Recdata_out[5] << 24) |
                  ((uint32_t)u8Recdata_out[4] << 16) |
                  ((uint32_t)u8Recdata_out[3] << 8)  |
                  ((uint32_t)u8Recdata_out[2]);

        // Unix时间戳转BCD
        Unix_To_BCD(unix_ts, bcd);

        // 设置RTC日期
        RTC_Data.Year   = bcd[1];
        RTC_Data.Month  = bcd[2];
        RTC_Data.Day    = bcd[3];
        RTC_Data.Week   = bcd[4];
        RTC_SetDate(&RTC_Data);

        // 设置RTC时间
        RTC_time.H24    = 0x01;
        RTC_time.AMPM   = 0x01;
        RTC_time.Hour   = bcd[5];
        RTC_time.Minute = bcd[6];
        RTC_time.Second = bcd[7];
        RTC_SetTime(&RTC_time);

        #if __DEBUG_LOG_comm
        printf("[RTC SET] Unix=%lu, Date: 20%02x/%02x/%02x %02x:%02x:%02x\r\n",
               unix_ts, bcd[1], bcd[2], bcd[3], bcd[5], bcd[6], bcd[7]);
        #endif
    }

    RTC_GetDate(&RTC_Data);
    RTC_GetTime(&RTC_time);

    //回传Unix时间戳(小端序)
//    unix =BCD_To_Unix(&RTC_Data, &RTC_time);
//    u8SendLen = 7;
//    u8Senddata[0] = CMD_set_info;
//    u8Senddata[1] = 0x31;
//    u8Senddata[2] = (uint8_t)(unix & 0xFF);
//    u8Senddata[3] = (uint8_t)((unix >> 8) & 0xFF);
//    u8Senddata[4] = (uint8_t)((unix >> 16) & 0xFF);
//    u8Senddata[5] = (uint8_t)((unix >> 24) & 0xFF);
//    u8Senddata[6] = cal_send_checksum(u8SendLen);
    #if __DEBUG_LOG_comm
    printf("[RTC] FINAL unix=0x%08lX, Send: %02X %02X %02X %02X %02X %02X %02X\r\n",
           unix, u8Senddata[0], u8Senddata[1], u8Senddata[2],
           u8Senddata[3], u8Senddata[4], u8Senddata[5], u8Senddata[6]);
    #endif
		//回传BCD码
    u8SendLen = 11;
    u8Senddata[0] = CMD_set_info;
    u8Senddata[1] = 0x31;
    u8Senddata[2] = 0x20;
    u8Senddata[3] = RTC_Data.Year;
    u8Senddata[4] = RTC_Data.Month;
    u8Senddata[5] = RTC_Data.Day;
    u8Senddata[6] = RTC_Data.Week;
    u8Senddata[7] = RTC_time.Hour;
    u8Senddata[8] = RTC_time.Minute;
    u8Senddata[9] = RTC_time.Second;
    u8Senddata[10] = cal_send_checksum(u8SendLen);
}
	
	
	




void sub_return_null(void)
{
    u8SendLen=2;
}


static void sub_send_cap_info_packet(uint8_t subCmd, uint16_t percent, uint16_t cycleCount, uint8_t status)
{
    u8SendLen = 8;
    u8Senddata[0] = CMD_cap_info;
    u8Senddata[1] = subCmd;
    u8Senddata[2] = (uint8_t)(percent & 0xFFU);
    u8Senddata[3] = (uint8_t)((percent >> 8) & 0xFFU);
    u8Senddata[4] = (uint8_t)(cycleCount & 0xFFU);
    u8Senddata[5] = (uint8_t)((cycleCount >> 8) & 0xFFU);
    u8Senddata[6] = status;
    u8Senddata[7] = cal_send_checksum(u8SendLen);
}

void sub_return_cap_info (void)
{
    uint8_t calcCs;
    uint16_t percent;
    uint16_t cycleCount;
    uint8_t flashStatus;

    if (u8RecvCnt_out == 1U) {
        sub_send_cap_info_packet(0x00U, gLatestPercent, gLatestCycleCount, CAP_INFO_WRITE_OK);
        return;
    }

    if (u8Recdata_out[1] != CMD_cap_info_write) {
        sub_send_cap_info_packet(CMD_cap_info_write, gLatestPercent, gLatestCycleCount, CAP_INFO_WRITE_LEN_ERR);
        return;
    }

    if (u8RecvCnt_out != 7U) {
        sub_send_cap_info_packet(CMD_cap_info_write, gLatestPercent, gLatestCycleCount, CAP_INFO_WRITE_LEN_ERR);
        return;
    }

    calcCs = cal_recv_checksum(u8RecvCnt_out);
    if (calcCs != u8Recdata_out[6]) {
        sub_send_cap_info_packet(CMD_cap_info_write, gLatestPercent, gLatestCycleCount, CAP_INFO_WRITE_CS_ERR);
        return;
    }

    percent = (uint16_t)(((uint16_t)u8Recdata_out[3] << 8) | u8Recdata_out[2]);
    cycleCount = (uint16_t)(((uint16_t)u8Recdata_out[5] << 8) | u8Recdata_out[4]);

    flashStatus = sub_write_cap_info_record(percent, cycleCount);
    if (flashStatus != FLASH_FLAG_OK) {
        sub_send_cap_info_packet(CMD_cap_info_write, gLatestPercent, gLatestCycleCount, CAP_INFO_WRITE_FL_ERR);
        return;
    }

    sub_send_cap_info_packet(CMD_cap_info_write, gLatestPercent, gLatestCycleCount, CAP_INFO_WRITE_OK);
    return;
//    u8Senddata[0] = CMD_cap_info;
//    u8Senddata[1] = 0;
//    u8Senddata[2] = 0;
//    u8Senddata[3] = 0;   //设计容量、满充容量、当前容量等信息，后续完善
//    u8Senddata[4] = 0;
//    u8Senddata[5] = 0;
//    u8Senddata[6] = 0;
//    u8Senddata[7] = cal_send_checksum(u8SendLen);
    
    #if __DEBUG_LOG_comm
    printf("cap_design=%d mah\n", C_cap_design);
    #endif 
}







void I2C1_IRQHandlerCallback(void)
{
    static uint8_t u8Cnt = 0;
    uint8_t i;
    uint8_t u8State;
    u8State = CW_I2C1->STAT;
    GPIO_TogglePin(CW_GPIOB,GPIO_PIN_0);
    switch (u8State)
    {
        // 从机收到写入的请求
        case 0x60:   //接收到SLA+W，ACK已回应
        case 0x68:   //主机丢失仲裁后被SLA+W寻址，ACK已回应
        case 0x70:   //接收到SLA（广播地址）+W，ACK已回应
        case 0x78:   //主机丢失仲裁后被SLA（广播地址）+W寻址，ACK已回应
            
        u8RecvCnt=0;
        u8ReadPtr=0;
            break;
        case 0x80:   //从机已接收到1字节数据，ACK已回复
        case 0x90:   //从机已接收到1字节广播数据，ACK已回复
            u8Recdata[u8RecvCnt++] = CW_I2C1->DR;
            if (u8RecvCnt == sizeof(u8Recdata)/sizeof(u8Recdata[0]))
            {
                u8RecvCnt = 0;
                u8RecvOverFlower = 1;
            }            
            break;                
        case 0x88:   //从机已接收到1字节数据，NACK已回应
        case 0x98:   //从机已接收到1字节广播数据，NACK已回应
            u8Recdata[u8RecvCnt] = CW_I2C1->DR;
            CW_I2C1->CR_f.STO = 1;
            CW_I2C1->CR_f.SI = 0;
            return;
        case 0xA0:  //重复START信号或者STOP信号已收到
            {
                GPIO_TogglePin(CW_GPIOB,GPIO_PIN_1);
                u8RecvCnt_out=u8RecvCnt;
                for(i=0;i<u8RecvCnt_out;i++)
                {
                    u8Recdata_out[i] =u8Recdata[i];
                }
                sub_bms_comm();                         //BMS通讯
                GPIO_TogglePin(CW_GPIOB,GPIO_PIN_1);
            }
            break;
            
        // 从机收到读出的请求
        case 0xA8:   //接收到SLA+R,ACK已回应
        case 0xB0:   //主机丢失仲裁后被转从机并被SLA+R寻址，ACK已回应
            u8Cnt = 0;
            CW_I2C1->DR = u8Senddata[u8Cnt++];
            break;            
        case 0xB8:   //从机已发送1字节数据，ACK已收到
            /*
            CW_I2C1->DR = u8Senddata[u8Cnt++];            
            if (u8Cnt == u8SendLen)
            {
                // 发送最后一个字节后 AA设置为0
                CW_I2C1->CR_f.AA  = 0;
            }
            */
            if (u8Cnt < u8SendLen)
                CW_I2C1->DR = u8Senddata[u8Cnt++];
            else
                CW_I2C1->DR = 0xff;                 //超出字节回FF
            break;
        case 0xC8:    //从机最后一个数据字节已被发送(发送前自身AA被设置为0)，并已接收到ACK
            CW_I2C1->CR_f.AA  = 1;    // 响应下一次的SLA+R
            break;
        case 0xC0:    //已发送数据字节，已接收 NACK
        default:
            break;
    }
    CW_I2C1->CR_f.SI = 0;
}
