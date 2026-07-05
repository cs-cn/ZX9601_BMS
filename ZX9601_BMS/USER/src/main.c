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
#include <stdio.h>
#include <math.h>

uint8_t  systick_1ms;
uint16_t Cnt_time_to_sleep;
uint8_t  gWakeUp_by_RTC;
uint8_t  gWakeUp_by_I2C;
uint8_t  gWakeUp_by_VC1;
uint8_t  gWakeUp_by_VC2;
uint8_t  gWakeUp_by_LVD;
uint8_t  gBMS_ST;               //bit0=1:   过压                                  
                                //bit1=1:   欠压（软件）
                                //bit2=1:   欠压（硬件LVD）
                                //bit3=1:   过流（放电）
                                //bit4=1:   过流（充电）
                                //bit7=1:   BMS lock

uint16_t cal_vref;
uint16_t BAT_V;
uint16_t BAT_I;
uint16_t NTC_T;
uint16_t ERR_num;
uint16_t gLatestPercent;      /* F0 容量信息读写使用的最新电量 */
uint16_t gLatestCycleCount;   /* F0 容量信息读写使用的最新循环次数 */
uint8_t  gUvChargeOdAllow;      /* 欠压充电状态机给出的 OD 允许标志 */

uint16_t cnt_auto_restart;
static uint16_t sBatIRaw = 0U;      /* Unfiltered current sample for fast over-current checks. */
static uint8_t sAdcFilterInit = 0U; /* Seed EMA outputs with the first completed conversion set. */

#define BAT_I_FILTER_SHIFT         2U
#define BAT_V_FILTER_SHIFT         3U
#define NTC_T_FILTER_SHIFT         3U

//const uint8_t flash_bank_1[512*64] __attribute__((at(0x00008000)))={0x01,0x00,0xF2,0x0E,0x00,0x00,0x07,0x8f,0x03,0x26,0x01,0x27,0x02,0x09,0x12,0x34,
//																																		0x02,0x00,0xF1,0x0E,0x00,0x00,0x09,0x8f,0x03,0x26,0x01,0x27,0x02,0x10,0x22,0x06,
//																																		0x03,0x00,0xF2,0x0E,0x00,0x00,0x09,0x8f,0x03,0x26,0x01,0x27,0x02,0x11,0x32,0x16,
//																																		0x04,0x00,0xF3,0x0E,0x00,0x00,0x09,0x8f,0x03,0x26,0x01,0x27,0x02,0x12,0x42,0x02,
//																																		0x05,0x00,0xF4,0x0E,0x00,0x00,0x09,0x8f,0x03,0x26,0x01,0x27,0x02,0x13,0x52,0x06,
//																																		0x06,0x00,0xF5,0x0E,0x00,0x00,0x09,0x8f,0x03,0x26,0x01,0x27,0x02,0x14,0x02,0x04,
//																																		0x07,0x00,0xF6,0x0E,0x00,0x00,0x09,0x8f,0x03,0x26,0x01,0x27,0x02,0x15,0x11,0x06,
//																																		0x08,0x00,0xF7,0x0E,0x00,0x00,0x09,0x8f,0x03,0x26,0x01,0x27,0x02,0x16,0x44,0x07,
//																																		0x09,0x00,0xF8,0x0E,0x00,0x00,0x09,0x8f,0x03,0x26,0x01,0x27,0x02,0x17,0x12,0x22,
//																																		0x10,0x00,0xF9,0x0E,0x00,0x00,0x09,0x8f,0x03,0x26,0x01,0x27,0x02,0x18,0x00,0x16};
// 错误日志相关变量
#define ERR_LOG_CAPACITY          2048U
#define ERR_LOG_BASE_ADDR         0x8000U
#define ERR_LOG_RECORD_SIZE       16U
#define ERR_LOG_COMMIT_OFFSET     0U
#define ERR_LOG_OV_BIT            0x01U
#define ERR_LOG_OT_BIT            0x20U
#define ERR_LOG_OVER_TEMP_0P01K   34315U
#define CAP_INFO_BASE_ADDR        0x7E00U
#define CAP_INFO_PAGE_SIZE        512U
#define CAP_INFO_RECORD_SIZE      8U
#define CAP_INFO_COMMIT_OFFSET    0U
#define CAP_INFO_MAGIC            0xA5U
#define CAP_INFO_VERSION          0x01U
#define CAP_INFO_SLOT_COUNT       (CAP_INFO_PAGE_SIZE / CAP_INFO_RECORD_SIZE)
/* 临时低压充电门限：
   BAT_I 越小越表示在充电；低于进入点判定为明确充电，
   高于零点判定为退出充电，中间灰区走打嗝检测。 */
#define UV_CHG_BAT_V_MIN_MV       1900U
#define UV_CHG_BAT_V_MAX_MV       2700U
#define UV_CHG_BAT_I_ON_MV        50U
#define UV_CHG_OD_ON_MS           2000U
#define UV_CHG_OD_OFF_MS          10U
/* 低压充电固定判据：
   仅在当前已进入欠压态，且 BAT_V 位于 1.7~2.7V 时生效；
   BAT_I <= 50 视为充电，OD 打开 2s，再关闭 200ms 后重新检测。 */

typedef enum
{
    UV_CHG_OFF = 0,             /* 欠压下未确认充电，OD 不旁路 */
    UV_CHG_ON,                  /* 欠压下已确认在充电，OD 持续旁路打开 */
    UV_CHG_HICCUP               /* 欠压灰区，OD 按窗口打嗝检测 */
} UvChargeState_t;

// 函数声明
void sub_write_err_log(void);
static void sub_reset_uv_charge_ctrl(void);
static void sub_update_uv_charge_ctrl(void);
static void sub_uv_charge_tick_1ms(void);
void sub_restore_cap_info_state(void);
static void sub_restore_err_log_state(void);
uint8_t sub_write_cap_info_record(uint16_t percent, uint16_t cycleCount);
static uint8_t sub_is_cap_info_blank(uint32_t addr);
static uint8_t sub_is_cap_info_valid(uint32_t addr, uint16_t *percent, uint16_t *cycleCount);
static uint8_t sub_write_cap_info_slot(uint32_t addr, const uint8_t *record);
static uint8_t sub_is_err_log_blank(uint32_t addr);
static uint8_t sub_is_err_log_valid(uint32_t addr);
static uint8_t sub_write_err_log_record(uint32_t addr, uint8_t *errLog);
static uint16_t sErrLogIndex = 0U;  // 错误日志索引，存储在Flash 0xFC00
static UvChargeState_t sUvChargeState = UV_CHG_OFF; /* 当前欠压充电控制状态 */
static uint16_t sUvChargeTimerMs = 0U;              /* 灰区打嗝开/关窗剩余计时，单位 ms */
//static uint8_t sUvChargeHighCount = 0U;             /* 保留变量，当前低压固定判据逻辑未使用 */
static uint8_t sPrevUvChargeOdAllow = 0U;           /* 上一次 OD 允许状态，用于控制日志打印 */

// ADC 值 → NTC 电阻   单位：1 欧姆

float adc_to_ntc_res(uint16_t adc_val)
{
    if (adc_val >= ADC_MAX) return 1e9;   // 开路
    if (adc_val == 0) return 0.0f;        // 短路
    return R_PULL * adc_val / (ADC_MAX - adc_val);
}

// NTC 电阻 → 温度      单位：0.01 开尔文
uint16_t ntc_calc_temp(float R)
{
    if (R <= R_SHORT) R=2000;
    float invT = 1.0f / T0 + (1.0f / B) * logf(R / R0);
    return (100.0f / invT);
}

static uint16_t ema_filter_u16(uint16_t prev, uint16_t raw, uint8_t shift)
{
    int32_t delta = (int32_t)raw - (int32_t)prev;
    return (uint16_t)((int32_t)prev + (delta >> shift));
}

static uint8_t bcd_to_dec_u8(uint8_t bcd)
{
    return (uint8_t)(((bcd >> 4) * 10U) + (bcd & 0x0FU));
}

static uint32_t rtc_to_unix_seconds(const RTC_DateTypeDef *date, const RTC_TimeTypeDef *time)
{
    static const uint8_t days_of_month[2][12] = {
        {31U,28U,31U,30U,31U,30U,31U,31U,30U,31U,30U,31U},
        {31U,29U,31U,30U,31U,30U,31U,31U,30U,31U,30U,31U}
    };
    uint16_t year = (uint16_t)(2000U + bcd_to_dec_u8(date->Year));
    uint8_t month = bcd_to_dec_u8(date->Month);
    uint8_t day = bcd_to_dec_u8(date->Day);
    uint8_t hour = bcd_to_dec_u8(time->Hour);
    uint8_t minute = bcd_to_dec_u8(time->Minute);
    uint8_t second = bcd_to_dec_u8(time->Second);
    uint32_t total_days = 0U;
    uint16_t y;
    uint8_t m;
    uint8_t leap;

    for (y = 1970U; y < year; y++) {
        total_days += (((y % 4U) == 0U) && (((y % 100U) != 0U) || ((y % 400U) == 0U))) ? 366U : 365U;
    }

    leap = (uint8_t)((((year % 4U) == 0U) && (((year % 100U) != 0U) || ((year % 400U) == 0U))) ? 1U : 0U);
    for (m = 1U; m < month; m++) {
        total_days += days_of_month[leap][m - 1U];
    }
    total_days += (uint32_t)(day - 1U);

    return (total_days * 86400UL)
         + ((uint32_t)hour * 3600UL)
         + ((uint32_t)minute * 60UL)
         + (uint32_t)second;
}

// ADC → 温度           单位：0.01 开尔文
static uint8_t sub_is_err_log_blank(uint32_t addr)
{
    uint8_t i;

    for (i = 0U; i < ERR_LOG_RECORD_SIZE; i++) {
        if (*((volatile uint8_t *)(addr + i)) != 0xFFU) {
            return 0U;
        }
    }

    return 1U;
}

static uint8_t sub_is_cap_info_blank(uint32_t addr)
{
    uint8_t i;

    for (i = 0U; i < CAP_INFO_RECORD_SIZE; i++) {
        if (*((volatile uint8_t *)(addr + i)) != 0xFFU) {
            return 0U;
        }
    }

    return 1U;
}

static uint8_t sub_is_cap_info_valid(uint32_t addr, uint16_t *percent, uint16_t *cycleCount)
{
    uint8_t record[CAP_INFO_RECORD_SIZE];
    uint8_t checksum = 0U;
    uint8_t i;

    for (i = 0U; i < CAP_INFO_RECORD_SIZE; i++) {
        record[i] = *((volatile uint8_t *)(addr + i));
    }

    if ((record[CAP_INFO_COMMIT_OFFSET] != CAP_INFO_MAGIC) || (record[1] != CAP_INFO_VERSION)) {
        return 0U;
    }

    for (i = 0U; i < (CAP_INFO_RECORD_SIZE - 1U); i++) {
        checksum = (uint8_t)(checksum + record[i]);
    }

    if (checksum != record[CAP_INFO_RECORD_SIZE - 1U]) {
        return 0U;
    }

    if (percent != (uint16_t *)0) {
        *percent = (uint16_t)(((uint16_t)record[3] << 8) | record[2]);
    }
    if (cycleCount != (uint16_t *)0) {
        *cycleCount = (uint16_t)(((uint16_t)record[5] << 8) | record[4]);
    }

    return 1U;
}

void sub_restore_cap_info_state(void)
{
    uint8_t slot;
    uint16_t percent = 0U;
    uint16_t cycleCount = 0U;
    uint16_t latestPercent = 0U;
    uint16_t latestCycleCount = 0U;
    uint8_t found = 0U;

    for (slot = 0U; slot < CAP_INFO_SLOT_COUNT; slot++) {
        uint32_t addr = CAP_INFO_BASE_ADDR + ((uint32_t)slot * CAP_INFO_RECORD_SIZE);

        if (sub_is_cap_info_valid(addr, &percent, &cycleCount) != 0U) {
            latestPercent = percent;
            latestCycleCount = cycleCount;
            found = 1U;
        }
    }

    if (found != 0U) {
        gLatestPercent = latestPercent;
        gLatestCycleCount = latestCycleCount;
    } else {
        gLatestPercent = 0U;
        gLatestCycleCount = 0U;
    }
}

static uint8_t sub_write_cap_info_slot(uint32_t addr, const uint8_t *record)
{
    uint8_t status;

    /* 先写 byte[1..7]，最后再写提交标志，避免掉电时留下“看起来已提交”的半条记录。 */
    status = FLASH_WriteBytes(addr + 1U, (uint8_t *)&record[1], CAP_INFO_RECORD_SIZE - 1U);
    if (status != FLASH_FLAG_OK) {
        return status;
    }

    status = FLASH_WriteBytes(addr + CAP_INFO_COMMIT_OFFSET, (uint8_t *)&record[CAP_INFO_COMMIT_OFFSET], 1U);
    return status;
}

uint8_t sub_write_cap_info_record(uint16_t percent, uint16_t cycleCount)
{
    uint8_t slot;
    uint32_t addr = CAP_INFO_BASE_ADDR;
    uint8_t record[CAP_INFO_RECORD_SIZE];
    uint8_t checksum = 0U;
    uint8_t i;
    uint8_t status;
    uint8_t foundBlank = 0U;

    record[0] = CAP_INFO_MAGIC;
    record[1] = CAP_INFO_VERSION;
    record[2] = (uint8_t)(percent & 0xFFU);
    record[3] = (uint8_t)((percent >> 8) & 0xFFU);
    record[4] = (uint8_t)(cycleCount & 0xFFU);
    record[5] = (uint8_t)((cycleCount >> 8) & 0xFFU);
    record[6] = 0xFFU;
    for (i = 0U; i < (CAP_INFO_RECORD_SIZE - 1U); i++) {
        checksum = (uint8_t)(checksum + record[i]);
    }
    record[7] = checksum;

    FLASH_UnlockAllPages();

    for (slot = 0U; slot < CAP_INFO_SLOT_COUNT; slot++) {
        addr = CAP_INFO_BASE_ADDR + ((uint32_t)slot * CAP_INFO_RECORD_SIZE);
        if (sub_is_cap_info_blank(addr) != 0U) {
            foundBlank = 1U;
            break;
        }
    }

    if (foundBlank == 0U) {
        status = FLASH_ErasePage((uint16_t)(CAP_INFO_BASE_ADDR / CAP_INFO_PAGE_SIZE));
        if (status != FLASH_FLAG_OK) {
            FLASH_LockAllPages();
            return status;
        }
        addr = CAP_INFO_BASE_ADDR;
    }

    status = sub_write_cap_info_slot(addr, record);
    FLASH_LockAllPages();

    if (status == FLASH_FLAG_OK) {
        gLatestPercent = percent;
        gLatestCycleCount = cycleCount;
    }

    return status;
}

static uint8_t sub_is_err_log_valid(uint32_t addr)
{
    uint8_t record[ERR_LOG_RECORD_SIZE];
    uint8_t checksum = 0U;
    uint8_t i;
    uint16_t logNumber;

    for (i = 0U; i < ERR_LOG_RECORD_SIZE; i++) {
        record[i] = *((volatile uint8_t *)(addr + i));
    }

    if (record[ERR_LOG_COMMIT_OFFSET] != 0xA0U) {
        return 0U;
    }

    logNumber = (uint16_t)(((uint16_t)record[2] << 8) | record[1]);
    if ((logNumber == 0U) || (logNumber > ERR_LOG_CAPACITY)) {
        return 0U;
    }

    for (i = 0U; i < (ERR_LOG_RECORD_SIZE - 1U); i++) {
        checksum = (uint8_t)(checksum + record[i]);
    }

    return (uint8_t)((checksum == record[ERR_LOG_RECORD_SIZE - 1U]) ? 1U : 0U);
}

static void sub_restore_err_log_state(void)
{
    uint16_t index;

    sErrLogIndex = ERR_LOG_CAPACITY;
    ERR_num = ERR_LOG_CAPACITY;

    for (index = 0U; index < ERR_LOG_CAPACITY; index++) {
        uint32_t addr = ERR_LOG_BASE_ADDR + ((uint32_t)index * ERR_LOG_RECORD_SIZE);

        if (sub_is_err_log_valid(addr) != 0U) {
            continue;
        }

        sErrLogIndex = index;
        ERR_num = index;

        if (sub_is_err_log_blank(addr) == 0U) {
            #if __DEBUG_LOG
            printf("Err log slot %u incomplete or corrupt\r\n", (unsigned)index);
            #endif
        }
        return;
    }
}

static uint8_t sub_write_err_log_record(uint32_t addr, uint8_t *errLog)
{
    uint8_t status;

    /* 第一步：先写 byte[1..15]，故意跳过 byte[0]。
       如果此时掉电，byte[0] 仍然保持 0xFF，这条记录不会被视为已提交。 */
    status = FLASH_WriteBytes(addr + 1U, &errLog[1], ERR_LOG_RECORD_SIZE - 1U);
    if (status != FLASH_FLAG_OK) {
        return status;
    }

    /* 第二步：最后写入 byte[0] = 0xA0，作为提交标志。
       上电恢复时，只有头标志正确且校验和通过的记录，才会被当作完整日志。 */
    status = FLASH_WriteBytes(addr + ERR_LOG_COMMIT_OFFSET, &errLog[ERR_LOG_COMMIT_OFFSET], 1U);
    return status;
}

uint16_t adc_to_temp(uint16_t adc_val)
{
    float R = adc_to_ntc_res(adc_val);
    return ntc_calc_temp(R);
}

static void sub_reset_uv_charge_ctrl(void)
{
    sUvChargeState = UV_CHG_OFF;
    sUvChargeTimerMs = 0U;
    //sUvChargeHighCount = 0U;
    gUvChargeOdAllow = 0U;
}

static void sub_uv_charge_tick_1ms(void)
{
    if (sUvChargeTimerMs == 0U) {
        return;
    }

    sUvChargeTimerMs--;
    if (sUvChargeTimerMs != 0U) {
        return;
    }

    if (sUvChargeState == UV_CHG_ON) {
        gUvChargeOdAllow = 0U;
        sUvChargeState = UV_CHG_HICCUP;
        sUvChargeTimerMs = UV_CHG_OD_OFF_MS;
    } else if (sUvChargeState == UV_CHG_HICCUP) {
        sUvChargeState = UV_CHG_OFF;
    }
}

static void sub_update_uv_charge_ctrl(void)
{
    uint8_t uvActive = (uint8_t)((gBMS_ST & 0x06U) ? 1U : 0U);
    uint8_t forceOff = (uint8_t)((gBMS_ST & 0x88U) ? 1U : 0U);
    uint8_t inWindow = (uint8_t)((BAT_V >= UV_CHG_BAT_V_MIN_MV) && (BAT_V <= UV_CHG_BAT_V_MAX_MV));

    if ((uvActive == 0U) || (forceOff != 0U) || (inWindow == 0U)) {
        sub_reset_uv_charge_ctrl();
        return;
    }

    switch (sUvChargeState)
    {
    case UV_CHG_OFF:
        if (BAT_I <= UV_CHG_BAT_I_ON_MV) {
            sUvChargeState = UV_CHG_ON;
            gUvChargeOdAllow = 1U;
            sUvChargeTimerMs = UV_CHG_OD_ON_MS;
        } else {
            sUvChargeState = UV_CHG_HICCUP;
            gUvChargeOdAllow = 0U;
            sUvChargeTimerMs = UV_CHG_OD_OFF_MS;
        }
        break;

    case UV_CHG_ON:
        gUvChargeOdAllow = 1U;
        break;

    case UV_CHG_HICCUP:
        gUvChargeOdAllow = 0U;
        break;

    default:
        sub_reset_uv_charge_ctrl();
        break;
    }

    /* 仅在旁路开关变化时打印，方便现场观察打嗝和常开切换。 */
    if (sPrevUvChargeOdAllow != gUvChargeOdAllow) {
        #if __DEBUG_LOG
        printf("UV OD=%u state=%u BAT_V=%u BAT_I=%u ST=%02x\r\n",
               (unsigned)gUvChargeOdAllow,
               (unsigned)sUvChargeState,
               (unsigned)BAT_V,
               (unsigned)BAT_I,
               (unsigned)gBMS_ST);
        printf("UV gate=%u timer=%u thr=%u\r\n",
               (unsigned)inWindow,
               (unsigned)sUvChargeTimerMs,
               (unsigned)UV_CHG_BAT_I_ON_MV);
        #endif
        sPrevUvChargeOdAllow = gUvChargeOdAllow;
    }
}



uint8_t check_adc_EOS(void)
{
    uint8_t i;
    uint16_t batVRaw;
    uint16_t ntcTRaw;
    uint16_t batIRaw;
    uint16_t batVPrev;
    uint16_t ntcTPrev;
    uint16_t batIPrev;
    i = CW_ADC->ISR; 
    CW_ADC->ICR = 0x00;
    if( i & ADC_ISR_EOS_Msk )
    {
        batVPrev = BAT_V;
        ntcTPrev = NTC_T;
        batIPrev = BAT_I;
        cal_vref=*((uint16_t*) 0x001007D2);                                     //读取vref校准值
        BAT_V=(cal_vref*4096/ADC_GetConversionValue(2));                        //读取VDD电压，通过读取vref计算
        NTC_T=adc_to_temp(ADC_GetConversionValue(1));                           //计算温度=开尔文     
        BAT_I=(cal_vref*ADC_GetConversionValue(0)/ADC_GetConversionValue(2));   //读取电流ADC
        batVRaw = BAT_V;
        ntcTRaw = NTC_T;
        batIRaw = BAT_I;
        sBatIRaw = batIRaw;

        if(sAdcFilterInit == 0U)
        {
            sAdcFilterInit = 1U;
        }
        else
        {
            BAT_V = ema_filter_u16(batVPrev, batVRaw, BAT_V_FILTER_SHIFT);
            NTC_T = ema_filter_u16(ntcTPrev, ntcTRaw, NTC_T_FILTER_SHIFT);
            BAT_I = ema_filter_u16(batIPrev, batIRaw, BAT_I_FILTER_SHIFT);
        }

        return 1;
    }
    else
    {
        return 0;
    }
}


void sub_bms_ctl(void)
{
    //bit0=1:   过压  
    //bit1=1:   欠压（软件）
    //bit2=1:   欠压（硬件LVD）
    //bit3=1:   过流（放电）
    //bit4=1:   过流（充电）
    //bit7=1:   BMS lock
    uint8_t VC1_GetFlag;
    uint8_t VC2_GetFlag;
    uint8_t ST_buf;
    static uint8_t cnt;
    ST_buf=gBMS_ST;
		if(cnt<10)
		{
			cnt++;
		}
		else
		{			
			
			if(BAT_V>=4500)
			{
					gBMS_ST|=0x01;          //过压OC
					gBMS_ST&=~0x02;
			}
			else if(BAT_V<=2600)
			{
					gBMS_ST|=0x02;          //欠压OD
					gBMS_ST&=~0x01;     
			}
			else
			{
					gBMS_ST&=~0x03;         //正常
			}
		}
			if(LVD_GetFlagStatus(LVD_SR_FLTV_Msk))  //获取LVD状态
			{
					if((gBMS_ST&0x04)==0)
					{
							//printf("SET FLAG LVD !!! \n");
							gBMS_ST|=0x04;         //清除状态
					}
			}
			else
			{
					if(gBMS_ST&0x04)
					{
							//printf("CLR FLAG LVD !!! \n");
							gBMS_ST&=~0x04;         //清除状态
					}
			}
			
			VC2_GetFlag=VC2_GetFlagStatus(VCx_SR_FLTV_Msk);
			{
					uint16_t BAT_I = sBatIRaw;
			if( (VC2_GetFlag) || (BAT_I>=400) )  							//比较器VC2触发，或者ADC超过阈值
			{
					gBMS_ST|=0x08;          //过流（放电）
			}
			else
			{
					if(gBMS_ST&0x08)
					{
							gBMS_ST&=~0x08;
							//VC2_ITConfig(VC_IT_HIGH | VC_IT_RISE, ENABLE);
							//VC2_EnableIrq(VC_INT_PRIORITY);
							//VC2_ClearIrq();
					}
			}
			
			}
			VC1_GetFlag=VC1_GetFlagStatus(VCx_SR_FLTV_Msk);
		//    if((gBMS_ST&0x10)==0)
		//    {
		//        if(VC1_GetFlag)
		//        {
		//            printf("OCC VC1 pending: BAT_I=%d mv\n", BAT_I);
		//        }
		//        else if(BAT_I<=190)
		//        {
		//            printf("OCC BAT_I pending: BAT_I=%d mv\n", BAT_I);
		//        }
		//    }
			if( (VC1_GetFlag) /*|| (BAT_I<=180)*/) 							//比较器VC1触发，或者ADC超过阈值
			{
					 gBMS_ST|=0x10;          //过流（充电）
			}
			else
			{
					if(gBMS_ST&0x10)
					{
							gBMS_ST&=~0x10;
							
							//VC1_ITConfig(VC_IT_HIGH | VC_IT_RISE, ENABLE);
							//VC1_EnableIrq(VC_INT_PRIORITY);
							//VC1_ClearIrq();
					}
			}
			cnt=0;
    

    sub_update_uv_charge_ctrl();
    sub_set_OC_OD(gBMS_ST);     //配置OC OD状态
    
    if(ST_buf!=gBMS_ST)
    {
        printf("BMS_ST CHANGE !!! %x -> %x, BAT_I=%d, VC1=%x, VC2=%x\n",
               ST_buf,
               gBMS_ST,
               BAT_I,
               VC1_GetFlag,
               VC2_GetFlag);

    }

    /* 错误日志：每10分钟记录一次 */
    sub_write_err_log();
}



void sub_mos_restart(void)
{
        printf("MOS restart !!! \n");
        gBMS_ST=0x00;
        SET_OC_PIN_H();
        SET_OD_PIN_H();
      //printf("MOS OPEN !!! \n");
        while(check_adc_EOS()==0)               //等待序列转换完成
           ;
        //while(check_adc_EOS()==0)               //等待序列转换完成
        //   ;
        #if __DEBUG_LOG
        printf("BOOT BAT_V=%u BAT_I=%u ST=%02x\r\n",
               (unsigned)BAT_V,
               (unsigned)BAT_I,
               (unsigned)gBMS_ST);
        #endif
        REGBITS_CLR(CW_VC2->SR, VCx_SR_INTF_Msk);
        REGBITS_CLR(CW_VC1->SR, VCx_SR_INTF_Msk);
        gWakeUp_by_VC1=0;
        gWakeUp_by_VC2=0;
        //sUvChargeHighCount = 0U;
        sUvChargeState = UV_CHG_OFF;
        sUvChargeTimerMs = 0U;
        sPrevUvChargeOdAllow = 0U;
        sub_bms_ctl();     
}




void sub_auto_restart(void)
{
    if(gBMS_ST!=0x08)
        cnt_auto_restart=0;
    
    if(cnt_auto_restart>=3000)
    {
        cnt_auto_restart=0;
        sub_mos_restart();
        printf("MOS restart !!! \n"); 
    }
}




void sub_test_flash(void)
{
    uint16_t i;
    uint8_t tmp8;
    uint32_t addr;
    
    printf("read bank0 !!! \n");
    for( i=0; i<512; i++ )
    {
        addr=0x8000+i;
        tmp8 =  *((volatile uint8_t *)(addr));

        printf("ad %x=%x;", addr,tmp8);
    }
    IWDT_Refresh();
    
    printf("read bank1 !!! \n");
    for( i=0; i<512; i++ )
    {
        addr=0x8200+i;
        tmp8 =  *((volatile uint8_t *)(addr));
        printf("ad %x=%x;", addr,tmp8);
    }
    IWDT_Refresh();
    
    printf("read bank63 !!! \n");
    for( i=0; i<512; i++ )
    {
        addr=0xFC00+i;
        tmp8 =  *((volatile uint8_t *)(addr));
        printf("ad %x=%x;", addr,tmp8);
    }
    IWDT_Refresh();
    
    printf("read bank64 !!! \n");
    for( i=0; i<512; i++ )
    {
        addr=0xFE00+i;
        tmp8 =  *((volatile uint8_t *)(addr));
        printf("ad %x=%x;", addr,tmp8);
    }
    IWDT_Refresh();
}




int32_t main(void)
{
#if __DEBUG_LOG   
    RTC_DateTypeDef RTC_Data;
    RTC_TimeTypeDef RTC_time;
#endif  
    gBMS_ST=0x0E;
    sub_mcu_config();
    printf("MCU int OK !!! \n");
    SysTickDelay(500);
    Cnt_time_to_sleep=C_OT_sleep;                     //通讯唤醒延迟休眠
/*    
    RTC_Data.Year=0x26;
    RTC_Data.Month=0x01;
    RTC_Data.Day=0x27;
    RTC_Data.Week=0x02;
    RTC_SetDate(&RTC_Data);
    
    RTC_time.H24=0x01;
    RTC_time.AMPM=0x01;
    RTC_time.Hour=0x21;
    RTC_time.Minute=0x19;
    RTC_time.Second=0x00;   
    RTC_SetTime(&RTC_time);         //修改RTC时间
    
    */
    #if 0
    sub_test_flash();
    #endif
    /* 从FLASH读取错误日志索引（0xFC00: index(2B) + magic(2B)）
     * 采用追加方式：读取magic==0xA55A则取索引，否则从0开始 */
    sub_restore_cap_info_state();
    sub_restore_err_log_state();

        // 根据Flash中已有的错误日志索引恢复ERR_num

    sub_mos_restart();					//上电自动打开MOS
    #if __DEBUG_LOG  
        printf("MIAN !!! \n");
        printf("Err log index: %d\n", sErrLogIndex);
        printf("ERR_num: %u\n", (unsigned)ERR_num);
    #endif

    while (1)
    {
        //GPIO_TogglePin(CW_GPIOB,GPIO_PIN_0);
        //sub_bms_comm();                         //BMS通讯
        check_adc_EOS();                        //检测ADC
        sub_bms_ctl();                          //BMS保护功能
        
        
        #if 0 
        if(gWakeUp_by_VC1)
            printf("MCU WAKEUP BY VC1 !!! \n");
        if(gWakeUp_by_VC2)
            printf("MCU WAKEUP BY VC2 !!! \n");
        if(gWakeUp_by_LVD)
            printf("MCU WAKEUP BY LVD !!! \n");
        if(gWakeUp_by_I2C)
            printf("MCU WAKEUP BY I2C !!! \n");
        if(gWakeUp_by_RTC)
            printf("MCU WAKEUP BY RTC !!! \n");

            gWakeUp_by_VC1=0;
            gWakeUp_by_VC2=0;
            gWakeUp_by_LVD=0;
            gWakeUp_by_I2C=0;
            gWakeUp_by_RTC=0;
        #endif

        if(Cnt_time_to_sleep)
        {
            if(systick_1ms)
            {
                systick_1ms=0;
								
                Cnt_time_to_sleep--;
                sub_uv_charge_tick_1ms();
                cnt_auto_restart+=1;
                sub_auto_restart();
            } 
        }
        else
        {
            #if __DEBUG_LOG  
            printf("MCU SLEEP !!! \n");
            printf("gBMS_ST=%x\n",gBMS_ST);
            #endif
            
            gWakeUp_by_VC1=0;
            gWakeUp_by_VC2=0;
            gWakeUp_by_LVD=0;
            sub_mcu_sleep();       //休眠
            IWDT_Refresh();
            
            if(gWakeUp_by_RTC)    //RTC唤醒后，检测一次ADC，快速休眠
            {
                #if __DEBUG_LOG  
                printf("MCU WAKEUP BY RTC !!! \n");
                #endif

                while(check_adc_EOS()==0)               //等待序列转换完成
                    ;
                sub_bms_ctl();                          //BMS保护功能
                #if __DEBUG_LOG
                printf("BAT_V=%d mv\n", BAT_V);
                printf("NTC_T=%.1f C \n", ((float)NTC_T/100-273.15));
                printf("BAT_I=%d mv\n", BAT_I);
                
                RTC_GetDate(&RTC_Data);
                RTC_GetTime(&RTC_time);
                printf("Date: 20%02x/%02x/%02x(week%x) %02x:%02x:%02x\r\n", RTC_Data.Year, RTC_Data.Month, RTC_Data.Day, RTC_Data.Week, RTC_time.Hour,RTC_time.Minute, RTC_time.Second);
                #endif
                
                cnt_auto_restart+=1000;
                sub_auto_restart();
            }
            
            if(gWakeUp_by_I2C)
            {
                #if __DEBUG_LOG  
                printf("MCU WAKEUP BY I2C !!! \n");
                #endif
                Cnt_time_to_sleep=C_OT_sleep;                     //通讯唤醒延迟休眠
            }
            
            
        }
        IWDT_Refresh();
    }
}

/* 0xFC00: sErrLogIndex(2B LE) + magic(0xA55A, 2B)  追加写入 */
#if 0
static void sub_save_err_log_meta(void)
{
    uint8_t metaBuf[4];
    metaBuf[0] = (uint8_t)(sErrLogIndex & 0xFFU);
    metaBuf[1] = (uint8_t)((sErrLogIndex >> 8) & 0xFFU);
    metaBuf[2] = 0x5AU;   // magic 低字节
    metaBuf[3] = 0xA5U;   // magic 高字节

    FLASH_ErasePage((uint16_t)(ERR_LOG_META_ADDR / 512U));
    FLASH_WriteBytes(ERR_LOG_META_ADDR, metaBuf, 4);
}
uint32_t gDebugElapsed;  /* 仿真调试用 */
uint32_t a;  /* 仿真调试用 */
#endif
void sub_write_err_log(void)
{
    /* 从第一次异常开始计时；累计满 1 小时后再把这一窗口的峰值落盘。 */
    static uint32_t sWindowStartTs = 0U;
    static uint8_t  sHadFaultInHour = 0U;
    static uint8_t  sFaultOr = 0U;
    static uint16_t sMaxV = 0U;
    static uint8_t  sMaxV_T1 = 0U;
    static uint8_t  sMaxV_T2 = 0U;
    static uint8_t  sMaxV_T3 = 0U;
    static uint8_t  sMaxV_T4 = 0U;
    //static uint8_t  sMaxV_s = 0U;
    static uint16_t sMaxT = 0U;
    static uint8_t  sMaxT_T1 = 0U;
    static uint8_t  sMaxT_T2 = 0U;
    static uint8_t  sMaxT_T3 = 0U;
    static uint8_t  sMaxT_T4 = 0U;
    //static uint8_t  sMaxT_s = 0U;
//    static uint8_t  sY = 0U;
//    static uint8_t  sMo = 0U;
//    static uint8_t  sD = 0U;
//    static uint8_t  sH = 0U;

    RTC_DateTypeDef RTC_Data;
    RTC_TimeTypeDef RTC_time;
    uint32_t currentTs;
    uint8_t overVoltageNow;
    uint8_t overTempNow;

    RTC_GetDate(&RTC_Data);
    RTC_GetTime(&RTC_time);

    currentTs = rtc_to_unix_seconds(&RTC_Data, &RTC_time);
    overVoltageNow = (gBMS_ST & ERR_LOG_OV_BIT) ? 1U : 0U;
    overTempNow = (NTC_T >= ERR_LOG_OVER_TEMP_0P01K) ? 1U : 0U;

    /* 窗口满 1 小时后，把这一小时内聚合出的峰值按既有 16B 格式写入 Flash。 */
    if ((sWindowStartTs != 0U) && ((currentTs - sWindowStartTs) >= 3600UL)) {
        if ((sHadFaultInHour != 0U) && (sErrLogIndex < ERR_LOG_CAPACITY)) {
            uint8_t errLog[ERR_LOG_RECORD_SIZE] = {0};
            uint32_t addr;
            uint8_t cs = 0U;
            uint8_t i;
            uint8_t flashStatus;

            errLog[0]  = 0xA0;
            errLog[1]  = (uint8_t)(((uint16_t)ERR_num + 1U) & 0xFFU);
            errLog[2]  = (uint8_t)((((uint16_t)ERR_num + 1U) >> 8) & 0xFFU);
            errLog[3]  = (uint8_t)((sMaxV >> 8) & 0xFFU);
            errLog[4]  = (uint8_t)(sMaxV & 0xFFU);
            errLog[5]  = sMaxV_T1;
            errLog[6]  = sMaxV_T2;
            errLog[7]  = sMaxV_T3;
            errLog[8]  = sMaxV_T4;
            errLog[9]  = (uint8_t)((sMaxT >> 8) & 0xFFU);
            errLog[10] = (uint8_t)(sMaxT & 0xFFU);
            errLog[11] = sMaxT_T1;
            errLog[12] = sMaxT_T2;
            errLog[13] = sMaxT_T3;
            errLog[14] = sMaxT_T4;

            for (i = 0U; i < 15U; i++) {
                cs += errLog[i];
            }
            errLog[15] = cs;

            addr = ERR_LOG_BASE_ADDR + ((uint32_t)sErrLogIndex * ERR_LOG_RECORD_SIZE);

            FLASH_UnlockAllPages();
            flashStatus = sub_write_err_log_record(addr, errLog);
            FLASH_LockAllPages();

            if (flashStatus == FLASH_FLAG_OK) {
                ERR_num++;
                sErrLogIndex++;
            #if __DEBUG_LOG
            } else {
                printf("Err log write failed: 0x%02X\r\n", flashStatus);
            #endif
            }
        }

        sWindowStartTs = 0U;
        sHadFaultInHour = 0U;
        sFaultOr = 0U;
        sMaxV = 0U;
        sMaxV_T1 = 0U;
        sMaxV_T2 = 0U;
        sMaxV_T3 = 0U;
        sMaxV_T4 = 0U;
       // sMaxV_s = 0U;
        sMaxT = 0U;
        sMaxT_T1 = 0U;
        sMaxT_T2 = 0U;
        sMaxT_T3 = 0U;
        sMaxT_T4 = 0U;
       //sMaxT_s = 0U;
    }

    /* 第一次检测到异常时，锁定窗口起始时间和对应的日期/小时。 */
    if ((sWindowStartTs == 0U) && ((overVoltageNow != 0U) || (overTempNow != 0U))) {
        sWindowStartTs = currentTs;
        //sY = RTC_Data.Year;
        //sMo = RTC_Data.Month;
        //sD = RTC_Data.Day;
        //sH = RTC_time.Hour;
    }

    /* 过充只记录本小时内的最高电压值和发生时间。 */
    if (overVoltageNow != 0U) {
        sHadFaultInHour = 1U;
        sFaultOr |= ERR_LOG_OV_BIT;

        if (BAT_V >= sMaxV) {
            sMaxV = BAT_V;
            sMaxV_T1 = (uint8_t)(currentTs & 0xFF);        // 最低字节 0x78
            sMaxV_T2 = (uint8_t)((currentTs >> 8) & 0xFF); // 次低字节 0x56
            sMaxV_T3 = (uint8_t)((currentTs >> 16) & 0xFF);// 次高字节 0x34
            sMaxV_T4 = (uint8_t)((currentTs >> 24) & 0xFF);// 最高字节 0x12
            //sMaxV_s = RTC_time.Second;
        }
    }

    /* 高温只记录本小时内的最高温度值和发生时间。 */
    if (overTempNow != 0U) {
        sHadFaultInHour = 1U;
        sFaultOr |= ERR_LOG_OT_BIT;

        if (NTC_T >= sMaxT) {
            sMaxT = NTC_T;
            sMaxT_T1 = (uint8_t)(currentTs & 0xFF);        // 最低字节 0x78
            sMaxT_T2 = (uint8_t)((currentTs >> 8) & 0xFF); // 次低字节 0x56
            sMaxT_T3 = (uint8_t)((currentTs >> 16) & 0xFF);// 次高字节 0x34
            sMaxT_T4 = (uint8_t)((currentTs >> 24) & 0xFF);// 最高字节 0x12
            //sMaxT_s = RTC_time.Second;
        }
    }
}

