/* 
    Relase note : V0.2.0    BY:HJY 20260228
    V0.1.0 初版
    V0.2.0 更新剩余时间计算方式

    库仑计解析 

    Ex：配合EXCEL表进行使用

    ** 使用方式 **
    1.修改函数接口 填入在 soc_coulomb_task 内填入 soc_in_data 结构体所需要的数据 
    2.将 soc_coulomb_task 放入1S执行一次的任务中
    3.开启 COULUMB_MODE == 1 的老化打印
    4.老化数据并且填入EXCEL表中
    5.根据EXCEL表中的需要填入的数据 更新user_capacity.h中的参数 (注：可直接搜索 <<需要根据EXCEL表填的相关数据内容>>)
    6.soc_out_data的数据供应用使用

    ** 以下是个人对库仑计的理解解析 **

    ** 第一章 **
    函数按照以下四个模式（mode）进行处理：

    #### ModeA: 充放电电量补偿表
    - **目的**: 根据电压查表估算SOC
    - **充电模式**: 使用电压补偿算法，根据充电曲线表（`tb_cbt_v`/`tb_cbt_l`）进行线性插值
    - **放电模式**: 使用电压补偿算法，根据放电曲线表（`tb_bt_v`/`tb_bt_l`）进行线性插值
    - **关键算法**: 线性插值计算 `bat_per`

    #### ModeB: 充电末段电量估算（电流）
    - **目的**: 在充电末段（电压>4070）时，根据电流估算剩余充电时间
    - **算法**: `cbat_end_per = 10000 - ((bat_cur - C_chai_full) / 5 * 10)`
    - **触发条件**: 当 `bat_per >= 7500` 且 `cbat_end_per >= 8000` 时，进入充电末段计时

    #### ModeC: 库仑计累加值调节
    - **目的**: 根据当前SOC估算误差调整库仑计积分权重
    - **关键变量**: `Sys_data.k` 和 `Sys_data.j`
    - **调节逻辑**: 根据k值的大小范围，对 `cout_power` 进行不同的缩放

    #### ModeD: 库仑计积分
    - **目的**: 实际更新电池电量
    - **充电**: `Memory_data.cullen_bat` 累加，当达到 `C_Cullen_cha` 时电量增加1%
    - **放电**: `Memory_data.cullen_bat` 累加，当达到 `C_Cullen_cha` 时电量减少1%


    ** 第二章 **
    ## Sys_data.k 和 Sys_data.j 变量详细解析

    ### Sys_data.k - 相对比例系数

    #### 定义：
    `Sys_data.k` 表示**当前电量与估算电量的相对比值**，放大100倍。

    #### 计算公式：
    - **充电模式**:
    ```
    k = (10000 - Memory_data.bat_level) * 100 / (10000 - Table_data.tab_per)
    ```
    含义：剩余需要充电的电量（10000 - 当前电量）与电压查表估算的剩余电量（10000 - 估算电量）的比值

    - **放电模式**:
    ```
    k = Memory_data.bat_level * 100 / Table_data.tab_per
    ```
    含义：当前剩余电量与电压查表估算的电量的比值

    #### 物理意义：
    - `k = 100`: 当前电量与电压估算电量完全一致
    - `k > 100`: 当前电量比电压估算电量更高（充电时：剩余需要充电的电量比估算的少）
    - `k < 100`: 当前电量比电压估算电量更低（充电时：剩余需要充电的电量比估算的多）

    #### 在代码中的作用：
    `k` 值用于调节库仑计的积分速度：
    - `k >= 350`: 误差极大，大幅加速积分（乘以3-10倍）
    - `250 <= k < 350`: 误差很大，较大加速积分
    - `175 <= k < 250`: 误差较大，中等加速积分
    - `125 <= k < 175`: 误差中等，轻微加速积分（乘以1.5倍）
    - `100 <= k < 125`: 误差较小，仅在特定条件下调整
    - `80 <= k < 100`: 误差很小，仅在特定条件下减速
    - `57 <= k < 80`: 误差很小，减速积分（乘以0.66倍）
    - `40 < k < 57`: 误差非常小，大幅减速（乘以0.5倍）
    - `k <= 40`: 误差极小，极大幅减速（乘以0.25倍）

    ### Sys_data.j - 绝对差值系数

    #### 定义：
    `Sys_data.j` 表示**当前电量与估算电量的绝对差值**。

    #### 计算公式：
    ```
    if (Memory_data.bat_level >= Table_data.tab_per)
        j = Memory_data.bat_level - Table_data.tab_per;
    else
        j = Table_data.tab_per - Memory_data.bat_level;
    ```

    #### 物理意义：
    - `j` 的单位是0.01%（因为电量范围是0-10000，代表0-100%）
    - `j = 1000` 表示10%的电量差异
    - `j = 100` 表示1%的电量差异

    #### 在代码中的作用：
    `j` 值作为辅助判断条件，与 `k` 值配合使用：
    - 当 `100 <= k < 125` 且 `j >= 1000` 且 `bat_ending < 700` 时，进行轻微加速
    - 当 `80 <= k < 100` 且 `j >= 1000` 且 `bat_ending < 700` 时，进行减速    
*/

#ifndef USER_CAPACITY_H
#define USER_CAPACITY_H

#include <stdint.h>
#include <stdbool.h>

/* 
*   调试代码分级控制 
*   COULUMB_MODE == 3 全部
                 == 2 流程
                 == 1 老化
                 == 0 关闭
*/
#if (COULUMB_MODE == 3)
    #define process_test    1
    #define data_printf     1
#elif (COULUMB_MODE == 2)
    #define process_test    1
    #define data_printf     0   
#elif (COULUMB_MODE == 1)
    #define process_test    0
    #define data_printf     1
#elif (COULUMB_MODE == 0)
    #define process_test    0
    #define data_printf     0
#endif

#if(process_test == 1)
    #define process_printf(level, fmt, ...)                                           \
        do {                                                                 \
            if ((level & (LOG_ENABLE_MODULE | LOG_ENABLE_LEVEL)) == level) { \
                log_printf(fmt, ##__VA_ARGS__);                              \
            }                                                                \
        } while (0)
#else
    #define process_printf(level, fmt, ...)
#endif

#if(data_printf == 1)
    #define coulumb_printf(level, fmt, ...)                                           \
        do {                                                                 \
            if ((level & (LOG_ENABLE_MODULE | LOG_ENABLE_LEVEL)) == level) { \
                log_printf(fmt, ##__VA_ARGS__);                              \
            }                                                                \
        } while (0)
#else
    #define coulumb_printf(level, fmt, ...)
#endif    

/* 功能开关 */
#define DISCHARGE_MODE_IGNORE_SMALL_CUR         0   //电量计忽视系统自耗电功能 1->开启忽视 0->关闭忽视
#define DISCHARGE_MODE_NO_IGNORE_SMALL_CUR      20  //忽视的自耗电功耗数值
#define FULL_CHARGE_FIX_DATA                    1   //充满后固定充满数字的功能 1->开启 0->关闭
#define BAT_CYCLE_COUNT_DERATING_MODE           0   //循环降额模式  1->开启 0->关闭 NOTICE：如果开启 要去关注 bat_cycle_derating 这个函数

typedef struct
{
    //输入数据
    uint8_t dcdc_eoc_flag;  //dcdc硬件判饱标志
    uint16_t cell_vol;      //电芯单节电压 单位mV
    int16_t amp;            //电流,充电为正,放电为负 单位mA
    uint8_t dcdc_power_low; //电池欠压
}SOC_IN_DAT;

typedef struct
{
    uint16_t  soc;                  //输出电量
    uint16_t  hour;                 //剩余时间：小时
    uint16_t  min;                  //分钟时间：分钟
    uint8_t   down_credit_rating;   //降额档位
    uint16_t  position_cycle;       //循环次数
    uint16_t  health_percnt;        //电池健康百分比
}SOC_OUT_DAT;

typedef struct 
{
    uint16_t cnt_per1_cycle;
    uint16_t cnt_per200_cycle;
    uint16_t cnt_position_cycle;
    uint16_t output_cycle;
}DEMOTION_POWER_STRUCT;

typedef struct
{
    int32_t k_threshold;      // k误差下限
    int32_t mul_num;          // 倍率分子
    int32_t mul_den;          // 倍率分母
    int32_t addition;         // 固定补偿

    uint8_t require_charge_end;
    uint8_t require_j_condition;
} PowerRule;


typedef struct 
{
    uint16_t bat_cur;       // 电池电流
    uint16_t bat_vol;       // 电池电压
    uint32_t cout_power;    // 系统总功率
    uint32_t cout_power_for_Adjust; // 系统总功率->调节过后的内容
    uint16_t temp_btv;      // 电压补偿后参数
}OPERA_PAR;

typedef struct 
{
    uint16_t bat_per;       // 电池运算的百分比
    uint16_t tab_per;       // 电池电压查表百分比
    uint16_t cbat_end_per;  // 电池电流恒压充电估算百分比
    uint16_t bat_ending;    // 电池最后电量估算
}TABLE_PAR;

typedef struct 
{
    uint16_t dir;               // 系统充放电状态 0:放电 1:充电
    uint16_t k;                 // 比例系数（相对误差）
    uint16_t j;                 // 比例系数（绝对误差）
    uint16_t loop_a;            // 循环变量A
    uint16_t loop_b;            // 循环变量B
    uint8_t  charge_end_time;   // 充电结尾电流table标志
}SYS_PAR;

typedef struct
{
    uint16_t dir_bk;        // 系统充放电状态记录   
    uint32_t cullen_bat;    // 库伦积分总数
    uint16_t bat_level;     // 算法内置电量
    uint16_t discharge_cullen_bat;      //放电库伦积分
    uint16_t charge_cullen_bat;         //充电库伦积分
    uint8_t  down_credit_rating_BK;     //降额记录
}MEMORY_PAR;

// **** 需要根据EXCEL表填的相关数据内容 **** //

// 电池PACK相关参数 与充放电剩余时间相关
// #define CELL_SERIES              4      //电池组串数
#define BAT_RATED_ENERGY_WH      71     //电池总WH 按照电池规格书的来
#define BAT_USABLE_ENERGY_WH     66     //实际上能放电的总WH,两种方式 1->预估一下，一般在92%-95%的总WH来算 公式:BAT_USABLE_ENERGY_WH = BAT_RATED_ENERGY_WH *  2->用EXCEL表来得出   PS(个人建议):既然都是手撕的，剩余时间搞这么准确太麻烦，我自己也直接用第一种直接计算

// 库伦总量
#define C_Cullen_cha    7337      //默认充电电量1%积分值
#define C_Cullen_out    6226      //默认放电电量1%积分值

//放电TABLE表
#define DISCHARGE_TABLE_STAND_PER1      2841
#define DISCHARGE_TABLE_STAND_PER2      2916
#define DISCHARGE_TABLE_STAND_PER3      2976
#define DISCHARGE_TABLE_STAND_PER4      3027
#define DISCHARGE_TABLE_STAND_PER5      3068
#define DISCHARGE_TABLE_STAND_PER17     3359
#define DISCHARGE_TABLE_STAND_PER25     3470
#define DISCHARGE_TABLE_STAND_PER52     3773
#define DISCHARGE_TABLE_STAND_PER68     3950
#define DISCHARGE_TABLE_STAND_PER92     4079
#define DISCHARGE_TABLE_STAND_PER100    4194

//充电TABLE表 - 大功率模式
#define CHARGE_TABLE_STAND_PER1         3121
#define CHARGE_TABLE_STAND_PER2         3234
#define CHARGE_TABLE_STAND_PER16        3527
#define CHARGE_TABLE_STAND_PER32        3696
#define CHARGE_TABLE_STAND_PER50        3884
#define CHARGE_TABLE_STAND_PER80        4142
#define CHARGE_TABLE_STAND_PER100       4218

//充电TABLE表 - 低功率模式 (5V)
#define CHARGE_TABLE_5V_PER1            3124
#define CHARGE_TABLE_5V_PER2            3181
#define CHARGE_TABLE_5V_PER16           3446
#define CHARGE_TABLE_5V_PER32           3569
#define CHARGE_TABLE_5V_PER50           3716
#define CHARGE_TABLE_5V_PER80           3934
#define CHARGE_TABLE_5V_PER100          4218

//老化循环降额次数
#define cycle_mode_0    100     //100次循环
#define cycle_mode_1    200     //200次循环
#define cycle_mode_2    300     //300次循环

// **** 以下参数 建议看得懂的才去修改 **** // 

// 系统系数参数
#define C_adj_div_cha   109          //充电电压补偿系数
#define C_adj_div_out   109          //放电电压补偿系数

#define C_chai_full     650         //充饱电流(ADC值)

#define C_Cullen_div    1024        //数据压缩比例        (压缩后  1W =156.25)
#define C_Cullen_1W     224         //1W的默认数值

// 充电模式阈值
#define LOW_POWER_CHARGE_THRESHOLD     1150  // 低功率充电阈值（ADC值）
#define CHARGE_END_VOLTAGE_THRESHOLD   4070  // 充电末段电压阈值（mV）
#define CHARGE_END_SOC_THRESHOLD       7500  // 充电末段SOC阈值（0.01%）
#define CHARGE_END_CURRENT_THRESHOLD   8000  // 充电末段电流估算阈值（0.01%）

// K值误差阈值
#define K_ERROR_EXTREME_THRESHOLD      350   // K值极大误差阈值
#define K_ERROR_VERY_HIGH_THRESHOLD    250   // K值很高误差阈值
#define K_ERROR_HIGH_THRESHOLD         175   // K值高误差阈值
#define K_ERROR_MEDIUM_THRESHOLD       125   // K值中等误差阈值
#define K_ERROR_SMALL_THRESHOLD        100   // K值小误差阈值
#define K_ERROR_VERY_SMALL_THRESHOLD   80    // K值很小误差阈值
#define K_ERROR_TINY_THRESHOLD         57    // K值微小误差阈值
#define K_ERROR_MINIMAL_THRESHOLD      40    // K值极小误差阈值

// J值辅助判断阈值
#define J_ERROR_LARGE_THRESHOLD        600  // J值大误差阈值（10%）
#define BAT_ENDING_LOW_THRESHOLD       700   // bat_ending低值阈值

// 功率调整系数
#define POWER_MULTIPLY_EXTREME         10    // 极大误差功率乘数
#define POWER_MULTIPLY_VERY_HIGH       5     // 很高误差功率乘数
#define POWER_MULTIPLY_HIGH            4     // 高误差功率乘数
#define POWER_MULTIPLY_MEDIUM          3     // 中等误差功率乘数
#define POWER_MULTIPLY_SMALL           2     // 小误差功率乘数
#define POWER_ADDITION_BASE            (C_Cullen_1W * 3)  // 基础功率加数
#define POWER_MINIMUM_THRESHOLD        (C_Cullen_1W * 8)  // 最小功率阈值

// SOC显示相关阈值
#define SOC_DISPLAY_FULL_THRESHOLD     9500  // 放电时显示100%的SOC阈值（0.01%）
#define SOC_FULL_VALUE                 10000 // 满电SOC值（0.01%）
#define SOC_EMPTY_VALUE                0     // 空电SOC值（0.01%）

#define C_Normal_VBat_Level1         3100            //3.10V*2 0    
#define C_Normal_VBat_Level2         3200            //3.20V*2 1
#define C_Normal_VBat_Level3         3200            //3.20V*2 5
#define C_Normal_VBat_Level4         3250            //3.25V*2 10
#define C_Normal_VBat_Level5         3300            //3.30V*2 15
#define C_Normal_VBat_Level6         3350            //3.35V*2 20
#define C_Normal_VBat_Level7         3400            //3.40V*2 25
#define C_Normal_VBat_Level8         3450            //3.45V*2 30
#define C_Normal_VBat_Level9         3500            //3.50V*2 35
#define C_Normal_VBat_Level10        3550            //3.55V*2 40
#define C_Normal_VBat_Level11        3600            //3.60V*2 45
#define C_Normal_VBat_Level12        3650            //3.65V*2 50
#define C_Normal_VBat_Level13        3700            //3.70V*2 55
#define C_Normal_VBat_Level14        3750            //3.75V*2 60
#define C_Normal_VBat_Level15        3800            //3.80V*2 65
#define C_Normal_VBat_Level16        3850            //3.85V*2 70
#define C_Normal_VBat_Level17        3900            //3.90V*2 75
#define C_Normal_VBat_Level18        3950            //3.95V*2 80
#define C_Normal_VBat_Level19        4000            //4.0V*2  85 
#define C_Normal_VBat_Level20        4100            //4.1V*2  90
#define C_Normal_VBat_Level21        4200            //4.2V*2  95
#define C_Normal_VBat_Level22        4200            //4.2V*4  100

#define VOLTAGE_TABLE_SIZE         22
#define VOLTAGE_EMPTY         (VoltageTable[0][VOLTAGE_TABLE_SIZE-1])
#define VOLTAGE_FULL          (VoltageTable[0][0])

#define ABS(x) ((x) > 0 ? (x) : -(x))

void soc_coulomb_task(void);


extern SOC_IN_DAT              soc_in_data;
extern SOC_OUT_DAT             soc_out_data;
extern DEMOTION_POWER_STRUCT   demotion_power;

#endif // BATTERY_H
