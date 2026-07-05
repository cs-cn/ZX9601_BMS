#include "all.h"

#if ENABLE_USER_NTC

// 温度切换阈值定义 - 加大迟滞区到3°C
#define TEMP_SWITCH_TO_HIGH 20 // 20°C以上切换到100uA
#define TEMP_SWITCH_TO_LOW 15  // 15°C以下切换到20uA
#define STABLE_DELAY_MS 50     // 电流稳定延时

STRUCT_NTC ntc[NTC_NUM];

#if NTC_3950
const uint16_t ntc_tableL[NTC_L_NUM] = {
    1785, 1683, 1588, 1500, 1417, 1339, 1265, 1196, 1131, 1071, // -20°C to -11°C
    1013, 960, 909, 861, 816, 774, 734, 697, 661, 628,          // -10°C to -1°C
    597, 567, 539, 512, 487, 464, 441, 420, 400, 381,           // 0°C to 9°C
    363, 346, 330, 314, 300, 286, 273, 261, 249, 238,           // 10°C to 19°C
    227, 217, 208, 199, 190, 182, 174, 167, 159, 153            // 20°C to 29°C
};

// 高温段NTC表格 (10°C to 99°C)
const uint16_t ntc_tableH[NTC_H_NUM] = {
    1814, 1729, 1648, 1572, 1500, 1431, 1366, 1304, 1245, 1190, // 10°C to 19°C
    1137, 1086, 1039, 993, 950, 909, 870, 833, 797, 764,        // 20°C to 29°C
    732, 701, 672, 644, 618, 593, 569, 546, 524, 503,           // 30°C to 39°C
    483, 464, 446, 428, 412, 396, 381, 366, 352, 339,           // 40°C to 49°C
    326, 314, 302, 291, 281, 270, 260, 251, 242, 233,           // 50°C to 59°C
    225, 217, 209, 202, 195, 188, 182, 176, 170, 164,           // 60°C to 69°C
    158, 153, 148, 143, 138, 134, 129, 125, 121, 117,           // 70°C to 79°C
    114, 110, 106, 103, 100, 97, 94, 91, 88, 85,                // 80°C to 89°C
    83, 80, 78, 76, 73, 71, 69, 67, 65, 63                      // 90°C to 99°C
};
#elif NTC_3380
// 低温段NTC表格 (-20°C to 29°C)
const uint16_t ntc_tableL[NTC_L_NUM] = {
    1298, 1235, 1176, 1120, 1067, 1017, 969, 924, 881, 840, // -20°C to -11°C
    802, 765, 730, 698, 666, 637, 608, 581, 556, 532,       // -10°C to -1°C
    509, 487, 466, 446, 427, 409, 392, 376, 360, 345,       // 0°C to 9°C
    331, 317, 305, 292, 280, 269, 259, 248, 239, 229,       // 10°C to 19°C
    220, 212, 204, 196, 188, 181, 174, 168, 162, 156        // 20°C to 29°C
};

// 高温段NTC表格 (10°C to 99°C)
const uint16_t ntc_tableH[NTC_H_NUM] = {
    1657, 1589, 1525, 1463, 1404, 1348, 1295, 1244, 1195, 1148, // 10°C to 19°C
    1104, 1061, 1020, 981, 944, 909, 874, 842, 810, 781,        // 20°C to 29°C
    752, 724, 698, 673, 649, 625, 603, 582, 561, 542,           // 30°C to 39°C
    523, 505, 487, 470, 454, 439, 424, 410, 396, 383,           // 40°C to 49°C
    370, 358, 347, 335, 324, 314, 304, 294, 285, 276,           // 50°C to 59°C
    267, 259, 251, 243, 236, 228, 221, 215, 208, 202,           // 60°C to 69°C
    196, 190, 185, 179, 174, 169, 164, 159, 155, 150,           // 70°C to 79°C
    146, 142, 138, 134, 130, 127, 123, 120, 117, 113,           // 80°C to 89°C
    110, 107, 104, 102, 99, 96, 94, 91, 89, 87                  // 90°C to 99°C
};
#endif
//注意变量范围 默认支持的变量范围是-120+120
int8_t lookup_temperature(uint8_t in)
{
    const uint16_t *table;
    uint8_t table_size;
    int8_t temp_offset;

    // 确定使用的查找表和参数
    if (ntc[in].ntc_cur == PDO_20UA)
    {
        table = ntc_tableL;
        table_size = NTC_L_NUM;
        temp_offset = -20;
    }
    else
    {
        table = ntc_tableH;
        table_size = NTC_H_NUM;
        temp_offset = 10;
    }

    uint16_t adc_value = ntc[in].adc_smooth;

    
    if (adc_value >= table[0]) 
        return temp_offset;  // 最低温
    
    if (adc_value <= table[table_size - 1])
        return temp_offset + table_size - 1;  // 最高温

    // 线性查找 - 对于小表足够高效
    for (uint8_t i = 0; i < table_size - 1; i++)
    {
        if (adc_value < table[i] && adc_value >= table[i + 1])
        {
            return temp_offset + i;
        }
    }

    return temp_offset;
}

void ntc_adc_det_ctrl(uint8_t ntc_num)
{
    int8_t new_temp = 0;
    uint8_t need_switch = 0;

    switch (ntc[ntc_num].state)
    {
    case 0: // 初始化
        if (ntc_num == 0)
        {
            hal_analog_pdo_set(ntc[ntc_num].ntc_cur, PDO_NTC0);
        }
        else
        {
            hal_analog_pdo_set(ntc[ntc_num].ntc_cur, PDO_NTC1);
        }
        ntc[ntc_num].state = 1;
        break;

    case 1: // 等待NTC0电流稳定
        if (systick_timeout(&ntc[ntc_num].timer, STABLE_DELAY_MS))
        {
            ntc[ntc_num].state = 2;
        }
        break;

    case 2: // 采样NTC0
        if (ntc_num == 0)
        {
            smooth_unit(adc_ctrl.value[ADC_AD1], &ntc[0].adc_smooth, 4);
        }
        else
        {
            smooth_unit(adc_ctrl.value[ADC_AD2], &ntc[1].adc_smooth, 4);
        }

        if (ntc[ntc_num].ntc_current_change)
        {
            if (systick_timeout(&ntc[ntc_num].timer, STABLE_DELAY_MS + 150))
            {
                ntc[ntc_num].ntc_current_change = 0;
                ntc[ntc_num].state = 3;
            }
        }
        else
        {
            if (systick_timeout(&ntc[ntc_num].timer, 10))
            {
                ntc[ntc_num].state = 3;
            }
        }
        break;
    case 3:

        if (sys_ctrt.timestamp <= 2000)
        {
            new_temp = 25;
        }
        else
        {
            new_temp = lookup_temperature(ntc_num);
        }

        ntc[ntc_num].temperature = new_temp;

        if (ntc[ntc_num].ntc_cur == PDO_100UA && ntc[ntc_num].temperature <= TEMP_SWITCH_TO_LOW)
        {
            need_switch = 1;
        }

        else if (ntc[ntc_num].ntc_cur == PDO_20UA && ntc[ntc_num].temperature >= TEMP_SWITCH_TO_HIGH)
        {
            need_switch = 1;
        }

        if (need_switch)
        {
            uint8_t new_cur = (ntc[ntc_num].ntc_cur == PDO_100UA) ? PDO_20UA : PDO_100UA;
            ntc[ntc_num].ntc_cur = new_cur;
            ntc[ntc_num].ntc_current_change = 1;
        }

        ntc[ntc_num].reading_completed = 1;
        ntc[ntc_num].state = 0;
        break;

    default: // 异常处理

        ntc[ntc_num].state = 0;
        break;
    }
}

#define NTC_MODE 0

void ntc_module(void)
{
#if NTC_MODE == 0
    static uint8_t ntc_chn = 0;
    switch (ntc_chn)
    {
    case 0:
        ntc_adc_det_ctrl(0);
        if (ntc[0].reading_completed)
        {
            ntc[0].reading_completed = 0;
            sys_ctrt.pcb_ntc_temp = ntc[0].temperature;//ntc[0].temperature; // yan 硬件ntc交换了位置 PA1
            ntc_chn = 1;
        }
        break;

    case 1:

        ntc_adc_det_ctrl(1);
        if (ntc[1].reading_completed)
        {
            ntc[1].reading_completed = 0;
            sys_ctrt.bat_ntc_temp = ntc[1].temperature;//ntc[1].temperature; // yan 硬件ntc交换了位置 PA2
            ntc_chn = 0;
        }
        break;

    default:
        break;
    }
#elif NTC_MODE == 1
    ntc_adc_det_ctrl(0);
    sys_ctrt.pcb_ntc_temp = 25; // ntc[0].temperature;

#elif NTC_MODE == 2
    ntc_adc_det_ctrl(1);
    sys_ctrt.pcb_ntc_temp = 25; // ntc[1].temperature;

#endif
}

/**
 * @brief 初始化NTC结构体数组
 *
 * 将ntc数组中的每个元素初始化为默认值:
 * - adc_smooth: 0
 * - reading_completed: 0
 * - state: 0 (初始化状态)
 * - timer: 0
 * - temperature: 25 (默认25°C)
 * - ntc_cur: PDO_20UA (默认使用20uA电流)
 */
void ntc_init(void)
{
    for (uint8_t i = 0; i < NTC_NUM; i++)
    {
        ntc[i].adc_smooth = 0;
        ntc[i].reading_completed = 0;
        ntc[i].state = 0;
        ntc[i].timer = 0;
        ntc[i].temperature = 25;    // 默认温度25°C
        ntc[i].ntc_cur = PDO_100UA; // 默认使用100uA电流测量
    }
    sys_ctrt.pcb_ntc_temp = 25;
    sys_ctrt.bat_ntc_temp = 25;
}

/**
 * 关闭NTC电流源
 */
void ntc_close_curr_source(void)
{
    hal_analog_pdo_set(PDO_DIS, PDO_NTC0);
    hal_analog_pdo_set(PDO_DIS, PDO_NTC1);
}
#endif
