#include "all.h"

#if ENABLE_USER_CAPACITY

// **** 对外接口 **** //
SOC_IN_DAT              soc_in_data;
SOC_OUT_DAT             soc_out_data;

// **** 对内接口 **** //
static DEMOTION_POWER_STRUCT   demotion_power;
static MEMORY_PAR Memory_data;
static OPERA_PAR Opera_data;
static TABLE_PAR Table_data;
static SYS_PAR   Sys_data;

//    8.7~6V,除最高与最低外单节电芯0.005V一档
const uint16_t VoltageTable[2][VOLTAGE_TABLE_SIZE] = {
        {C_Normal_VBat_Level22,
        C_Normal_VBat_Level21,
        C_Normal_VBat_Level20,
        C_Normal_VBat_Level19,
        C_Normal_VBat_Level18,
        C_Normal_VBat_Level17,
        C_Normal_VBat_Level16,
        C_Normal_VBat_Level15,
        C_Normal_VBat_Level14,
        C_Normal_VBat_Level13,
        C_Normal_VBat_Level12,
        C_Normal_VBat_Level11,
        C_Normal_VBat_Level10,
        C_Normal_VBat_Level9,
        C_Normal_VBat_Level8,
        C_Normal_VBat_Level7,
        C_Normal_VBat_Level6,
        C_Normal_VBat_Level5,
        C_Normal_VBat_Level4,
        C_Normal_VBat_Level3,
        C_Normal_VBat_Level2,
        C_Normal_VBat_Level1},

    {100,100,100,100,100,75,70,65,60,55,50,45,40,35,30,25,20,15,10,5,1,0,}
}; 

//放电曲线
const  uint8_t      tb_bt_l[11]={1,2,3,4,5,17,25,52,68,92,100};
       uint16_t     tb_bt_v[11]={DISCHARGE_TABLE_STAND_PER1,
                                DISCHARGE_TABLE_STAND_PER2,    
                                DISCHARGE_TABLE_STAND_PER3,
                                DISCHARGE_TABLE_STAND_PER4,
                                DISCHARGE_TABLE_STAND_PER5,    
                                DISCHARGE_TABLE_STAND_PER17,
                                DISCHARGE_TABLE_STAND_PER25,
                                DISCHARGE_TABLE_STAND_PER52,
                                DISCHARGE_TABLE_STAND_PER68,
                                DISCHARGE_TABLE_STAND_PER92,
                                DISCHARGE_TABLE_STAND_PER100};
//充电曲线
const  uint8_t      tb_cbt_l[11]={1,2,16,32,50,80,100,100,100,100,100};
       uint16_t     tb_cbt_v[11]={CHARGE_TABLE_STAND_PER1,
                                CHARGE_TABLE_STAND_PER2,
                                CHARGE_TABLE_STAND_PER16,
                                CHARGE_TABLE_STAND_PER32,
                                CHARGE_TABLE_STAND_PER50,
                                CHARGE_TABLE_STAND_PER80,
                                CHARGE_TABLE_STAND_PER100,
                                CHARGE_TABLE_STAND_PER100,
                                CHARGE_TABLE_STAND_PER100,
                                CHARGE_TABLE_STAND_PER100,
                                CHARGE_TABLE_STAND_PER100};

const  uint8_t      tb_cbt_l_5V[11]={1,2,16,32,50,80,100,100,100,100,100};
       uint16_t     tb_cbt_v_5V[11]={CHARGE_TABLE_5V_PER1,
                                    CHARGE_TABLE_5V_PER2,
                                    CHARGE_TABLE_5V_PER16,
                                    CHARGE_TABLE_5V_PER32,
                                    CHARGE_TABLE_5V_PER50,
                                    CHARGE_TABLE_5V_PER80,
                                    CHARGE_TABLE_5V_PER100,
                                    CHARGE_TABLE_5V_PER100,
                                    CHARGE_TABLE_5V_PER100,
                                    CHARGE_TABLE_5V_PER100,
                                    CHARGE_TABLE_5V_PER100};

// **** 需要关注的函数 **** //
static int16_t coulomb_cur_task(void);      //电流赋值操作通过这个函数完成

// **** 无需关注的函数 **** //
static void soc_task_proc(void);
static void soc_time_proc(void);
static uint16_t Conver_VoltageToSoC(uint16_t inputVoltage);
static uint16_t charge_end_time_lock(uint8_t c_bit,uint16_t hour,uint16_t min,uint16_t cur);
static void down_credit_rating(void);
inline void smooth_unit(uint16_t var_real, uint16_t* var_smooth, uint8_t base);

static void Coulumb_Data_Init(void);
static void Charge_Discharge_Energy_Compensation(void);
static void End_Of_Charge_Energy_Estimation(void);
static void Coulomb_Count(void);
static void Total_Coulomb_Count_Adjust(void);
static uint32_t Adjust_Cout_Power(uint32_t current_power,uint32_t k_error,uint32_t j_error,uint8_t charge_end_time,uint32_t bat_ending);
static uint32_t soc_lookup(uint16_t v,const uint16_t *v_table,const uint8_t *l_table);
static void bat_cycle_derating(void);

/*
 * 电量计任务 1S调用一次
*/
void soc_coulomb_task(void)
{
    static uint8_t soc_power_on = 0;
    static uint8_t power_on_loop = 0;
    
    int16_t soc_cur;
    
    //电压赋值 单节电池电压 计算公式为 总电池电压/4
    soc_in_data.cell_vol = *adcval.battery_voltage / sys_bat.Number;

    //上电初始化电量检测
    if(soc_power_on == 0)
    {
        //上电检测电量
        Memory_data.bat_level = Conver_VoltageToSoC(soc_in_data.cell_vol);
        
        Memory_data.bat_level *= 100;

        process_printf((LOG_POWER | INFO), "power on soc is:D %d "NEWLINE,Memory_data.bat_level);
        
        if(power_on_loop >= 2)
        {
            soc_power_on = 1;
        }

        Memory_data.discharge_cullen_bat = C_Cullen_out;
        Memory_data.charge_cullen_bat    = C_Cullen_cha;
        
        power_on_loop++;
    }
    
    //电量初始化完成后,进行电流正负计算
    if(soc_power_on == 1)
    {
        //电流计算 充电为正 放电为负 !!!需要自己适配
        soc_cur = coulomb_cur_task();
        
        if(sys_ctrt.port_role & 0xF0)       //充电模式
        {
            soc_in_data.amp = soc_cur;
        }
        else                               //放电模式
        {
            soc_in_data.amp = 0 - soc_cur;
        }
        
        //充满标志位赋值
        soc_in_data.dcdc_eoc_flag = iicm[0].read.eoc_flag;
        
        //低电标志位
        if(sys_bat.cut_off)
            soc_in_data.dcdc_power_low = 1;
        else
            soc_in_data.dcdc_power_low = 0;
        
        // **** 到此要完成 soc_in_data 的所有数据填写 **** //
        process_printf((LOG_POWER | INFO), "soc mode0 soc amp is: %d "NEWLINE,soc_in_data.amp);
        
        soc_task_proc();
        soc_time_proc();
        
        process_printf((LOG_POWER | INFO), "soc end is: %d "NEWLINE,soc_out_data.soc);
    }
}

/*
 * 电流合成
*/
static int16_t coulomb_cur_task(void)
{
    int16_t re_data;

    if(get_port_steady_role(0) == PORT_SINK)
    {
        re_data = iicm[0].read.battery_current - *adcval.battery_current;
        if(re_data < 0)
            re_data = 10;
    }
    else if(get_port_steady_role(1) == PORT_SINK)
    {
        re_data = *adcval.battery_current - iicm[0].read.battery_current;
        if(re_data < 0)
            re_data = 10;
    }
    else 
    {
        re_data = *adcval.battery_current + iicm[0].read.battery_current;
    }

    return re_data;
}

static void soc_task_proc(void)
{
    //循环降额内容
    bat_cycle_derating();

    //电量计数据初始化
    Coulumb_Data_Init();

    //充放电电量补偿表 -> modeA
    Charge_Discharge_Energy_Compensation();
    
    //充电末段电量估算（电流） -> modeB
    End_Of_Charge_Energy_Estimation();

    //库仑计累加值，调节 -> modeC
    Total_Coulomb_Count_Adjust();
    
    //库仑计 -> modeD
    Coulomb_Count();
    
    /* 降额计算 */
    down_credit_rating();
    
    soc_out_data.position_cycle = demotion_power.cnt_position_cycle;
    
    #if (FULL_CHARGE_FIX_DATA)
    if(Sys_data.dir == 0) //放电的时候 9500以上 显示100
    {
        if(Memory_data.bat_level >= SOC_DISPLAY_FULL_THRESHOLD)//这个改成9950就行
        {
            soc_out_data.soc = SOC_FULL_VALUE;
        }
        else
        {
            soc_out_data.soc = Memory_data.bat_level;
        }
    }
    else
    {
        soc_out_data.soc = Memory_data.bat_level;
    }
    #endif
    
    process_printf((LOG_POWER | INFO), "soc soc_out_data is: %d "NEWLINE,soc_out_data.soc);

    
    coulumb_printf((LOG_POWER | INFO),"DI:%d %d %d %d %d %d A:%d %d %d %d %d B:%d %d C:%d %d"NEWLINE,
               Memory_data.bat_level,
               Table_data.tab_per,
               Opera_data.bat_vol,
               Opera_data.bat_cur,
               Sys_data.dir,
               soc_out_data.soc,
               Table_data.cbat_end_per,    //A
               Opera_data.temp_btv,
               Sys_data.k,
               Sys_data.j,
               Memory_data.cullen_bat,
               soc_out_data.hour,           //B
               soc_out_data.min,
               Sys_data.loop_a,
               Opera_data.cout_power_for_Adjust);
}

void soc_time_proc(void)
{
    static uint32_t power_avg = 0;
    static uint32_t time_filtered = 0;

    uint32_t pack_mv;
    uint32_t current_ma;
    uint32_t power_mw;
    uint32_t remain_wh;
    uint32_t remain_min;
    uint32_t capacity_wh;

    uint16_t soc = soc_out_data.soc;   // 0~10000
    uint8_t sys_mode;

    /* 方向判断 */
    if(soc_in_data.amp < 0)
    {
        sys_mode = 0;
        current_ma = -soc_in_data.amp;
    }
    else
    {
        sys_mode = 1;
        current_ma = soc_in_data.amp;
    }

    /* 电压 */
    pack_mv = soc_in_data.cell_vol * sys_bat.Number;

    /* 功率 mW */
    power_mw = pack_mv * current_ma / 1000;

    process_printf((LOG_POWER | INFO), "soc time is power_mw: %d "NEWLINE,power_mw);

    /* IIR */
    power_avg = (power_avg * 7 + power_mw) / 8;

    process_printf((LOG_POWER | INFO), "soc time power_avg is: %d "NEWLINE,power_avg);

    if(power_avg < 50)  // 5W
    {
        soc_out_data.hour = 0;
        soc_out_data.min  = 0;
        return;
    }

    /* 容量 */
    capacity_wh = BAT_USABLE_ENERGY_WH;
    process_printf((LOG_POWER | INFO), "soc time capacity_wh is: %d "NEWLINE,capacity_wh);

    if(sys_mode == 0)
    {
        remain_wh = capacity_wh * soc / 10000;
    }
    else
    {
        if(Sys_data.charge_end_time)  // 接近满压
        {
            if(current_ma < 200)  // 电流已经明显衰减
            {
                /* 进入CV尾段 */
                remain_min = remain_min * 2;
            }
            else
            {
                /* CV初段 */
                remain_min = remain_min * 3 / 2;
            }
        }
            remain_wh = capacity_wh * (10000 - soc) / 10000;
    }

    process_printf((LOG_POWER | INFO), "soc time remain_wh is: %d "NEWLINE,remain_wh);

    remain_min = remain_wh * 60 * 1000 / power_avg;

    process_printf((LOG_POWER | INFO), "soc time remain_min is: %d "NEWLINE,remain_min);

    time_filtered = (time_filtered * 3 + remain_min) / 4;

    process_printf((LOG_POWER | INFO), "soc time time_filtered is: %d "NEWLINE,time_filtered);

    soc_out_data.hour = time_filtered / 60;
    soc_out_data.min  = time_filtered % 60;
}

uint16_t Conver_VoltageToSoC(uint16_t inputVoltage)
{
    uint16_t socval = 0;
    uint8_t i = 1;

    if(inputVoltage >= VOLTAGE_FULL) //输入电压>=表中最大值电压,电量值为100
    {
        socval = 99;
    }
    else if (inputVoltage <= VOLTAGE_EMPTY) //输入电压<=表中最大值电压,电量值为0
    {
        socval = 0;
    }        
    else 
    {        
        while ((i < VOLTAGE_TABLE_SIZE) && (socval == 0))  
        {
            if (VoltageTable[0][i] <= inputVoltage) 
            {
                socval = VoltageTable[1][i] + (inputVoltage - VoltageTable[0][i])    //将二维数组的电压与容量对应
                    * (VoltageTable[1][i - 1] - VoltageTable[1][i])
                    / (VoltageTable[0][i - 1] - VoltageTable[0][i]);
                
            }
            i++;
        }
    }
    return socval;
    
}

inline void smooth_unit(uint16_t var_real, uint16_t* var_smooth, uint8_t base) 
{
    int16_t diff = var_real - *var_smooth;
    
    if (diff == 0) return;
    
    uint16_t abs_diff = (diff > 0) ? diff : -diff;
    uint16_t step = abs_diff >> base;
    step |= 1; // 确保至少为1
    
    if (diff > 0) {
        // 向上调整
        uint16_t max_step = UINT16_MAX - *var_smooth;
        if (step > max_step) step = max_step;
        *var_smooth += step;
    } else {
        // 向下调整
        if (step > *var_smooth) step = *var_smooth;
        *var_smooth -= step;
    }
}

static void down_credit_rating (void)
{
    float mid_val = 0;

    if(demotion_power.cnt_per1_cycle >= 100)
    {
        demotion_power.cnt_per200_cycle++;
        demotion_power.cnt_per1_cycle = 0;
    }

    if(demotion_power.cnt_per200_cycle >= 200)
    {
        demotion_power.cnt_position_cycle++;
        demotion_power.cnt_per200_cycle = 0;
    }

    /* */
    if(demotion_power.cnt_position_cycle        < cycle_mode_0)     {soc_out_data.down_credit_rating = 0;}
    else if(demotion_power.cnt_position_cycle   < cycle_mode_1)     {soc_out_data.down_credit_rating = 1;}
    else if(demotion_power.cnt_position_cycle   < cycle_mode_2)     {soc_out_data.down_credit_rating = 2;}
    else                                                            {soc_out_data.down_credit_rating = 3;}


    mid_val = (1.0199 - 0x0002 * ((float)demotion_power.cnt_position_cycle));

    mid_val *= 100;

    if(mid_val >= 100)
        mid_val = 100;
    else if(mid_val <= 50)
        mid_val = 50;

    soc_out_data.health_percnt = mid_val;
}

static void Coulumb_Data_Init(void)
{
    //系统电压赋值
    Opera_data.bat_vol = soc_in_data.cell_vol;
    
    //系统电量赋值
    // Memory_data.bat_level = soc_out_data.soc;
    
    //系统电流赋值
    if(soc_in_data.amp <= 0) //系统在放电模式
    {
        Sys_data.dir = 0;
        Opera_data.bat_cur = 0 - soc_in_data.amp;
    }
    else
    {
        Sys_data.dir = 1;         //系统在充电模式
        Opera_data.bat_cur = soc_in_data.amp;
    }
    
    #if (DISCHARGE_MODE_IGNORE_SMALL_CUR)
    //非常小的系统自耗电 不计入电量计
    if(Opera_data.bat_cur < 20)
    {
        Opera_data.bat_cur = 0;
    }
    #endif
    
    //充放电方向改变 本次库伦基本从头开始
    if(Memory_data.dir_bk != Sys_data.dir)
    {
        process_printf((LOG_POWER | INFO), "TA: %d "NEWLINE,Sys_data.dir,Memory_data.dir_bk);
        Memory_data.dir_bk = Sys_data.dir;
        Memory_data.cullen_bat = 0;
    }
    
    process_printf((LOG_POWER | INFO), "soc mode0 Sys_data.dir is: %d "NEWLINE,Sys_data.dir);
    process_printf((LOG_POWER | INFO), "soc mode0 Opera_data.bat_cur is: %d "NEWLINE,Opera_data.bat_cur);
   
    //系统功率计算
    Opera_data.cout_power = Opera_data.bat_cur * Opera_data.bat_vol;
    Opera_data.cout_power /= C_Cullen_div;
    
    process_printf((LOG_POWER | INFO), "soc mode0 Opera_data.cout_power is: %d "NEWLINE,Opera_data.cout_power);
}

static void Charge_Discharge_Energy_Compensation(void)
{
    int32_t temp_btv;
    const uint16_t *v_table = NULL;
    const uint8_t  *l_table = NULL;

    /* 充电模式 */
    if (Sys_data.dir == 1)
    {
        temp_btv = Opera_data.bat_vol - (Opera_data.cout_power / C_adj_div_cha);

        process_printf((LOG_POWER | INFO),"soc modeA charge temp_btv: %d\n",temp_btv);

        /* 选择查表 */
        if (Opera_data.bat_cur < LOW_POWER_CHARGE_THRESHOLD)
        {
            v_table = tb_cbt_v_5V;
            l_table = tb_cbt_l_5V;
        }
        else
        {
            v_table = tb_cbt_v;
            l_table = tb_cbt_l;
        }
    }
    /* 放电模式 */
    else
    {
        Sys_data.charge_end_time = 0;

        temp_btv = Opera_data.bat_vol + (Opera_data.cout_power / C_adj_div_out);

        process_printf((LOG_POWER | INFO),"soc modeA discharge temp_btv: %d\n",temp_btv);

        v_table = tb_bt_v;
        l_table = tb_bt_l;
    }

    Opera_data.temp_btv = temp_btv;

    /* 统一查表计算 */
    Table_data.bat_per = soc_lookup(temp_btv, v_table, l_table);

    process_printf((LOG_POWER | INFO),"soc modeA result bat_per: %d\n",Table_data.bat_per);
}

static void End_Of_Charge_Energy_Estimation(void)
{
    if(Sys_data.dir == 1)
    {
        if(Opera_data.bat_vol > CHARGE_END_VOLTAGE_THRESHOLD)
        {
            if(Opera_data.bat_cur > C_chai_full)
                Sys_data.loop_a = (Opera_data.bat_cur - C_chai_full) / 5 * 10;
            else
                Sys_data.loop_a = 0;
            
            process_printf((LOG_POWER | INFO), "soc charge modeB Sys_data.loop_a is: %d "NEWLINE,Sys_data.loop_a);
            
            Table_data.cbat_end_per = 10000 - Sys_data.loop_a;
            
            process_printf((LOG_POWER | INFO), "soc charge modeB Table_data.cbat_end_per is: %d "NEWLINE,Table_data.cbat_end_per);
            
            if((Table_data.bat_per >= CHARGE_END_SOC_THRESHOLD) && (Table_data.cbat_end_per >= CHARGE_END_CURRENT_THRESHOLD))
            {
                Sys_data.charge_end_time = 1;
                Table_data.bat_per = Table_data.cbat_end_per;
            }
        }
        
        //充包判断(根据外部充包标志判断)
        if(soc_in_data.dcdc_eoc_flag == 1)  //充满电是100
            Table_data.bat_per = 10000;
//        else if(Table_data.bat_per >= 10000)       //没充满电重新处理
//        {
//            Table_data.bat_per = 9999;
//        }
    }
    Table_data.tab_per = Table_data.bat_per;      //电量估算结果
    process_printf((LOG_POWER | INFO), "soc modeB tab per is: %d "NEWLINE,Table_data.tab_per);
}

static void Coulomb_Count(void)
{
    if(Sys_data.dir == 1)
    {
        Memory_data.cullen_bat += Opera_data.cout_power;
        process_printf((LOG_POWER | INFO), "soc charge modeD Memory_data.cullen_bat is: %d "NEWLINE,Memory_data.cullen_bat);
        while(Memory_data.cullen_bat >= Memory_data.discharge_cullen_bat)
        {
            Memory_data.cullen_bat -= Memory_data.discharge_cullen_bat;
            if(Memory_data.bat_level < SOC_FULL_VALUE)
            {
                demotion_power.cnt_per1_cycle++;
                Memory_data.bat_level++;
            }
            else 
                Memory_data.bat_level = SOC_FULL_VALUE;
        }
    }
    else
    {
        Memory_data.cullen_bat += Opera_data.cout_power;
        process_printf((LOG_POWER | INFO), "soc discharge modeD Memory_data.cullen_bat is: %d "NEWLINE,Memory_data.cullen_bat);

        while(Memory_data.cullen_bat >= C_Cullen_out)
        {
            Memory_data.cullen_bat -= C_Cullen_out;
            if(Memory_data.bat_level >100)
            {
                demotion_power.cnt_per1_cycle++;
                Memory_data.bat_level--;
            }
            else
                Memory_data.bat_level = 100;
        }
        
        //低电电量为0
        if(soc_in_data.dcdc_power_low)
        {
            Memory_data.bat_level = 0;
        }
    }
}

static void Total_Coulomb_Count_Adjust(void)
{
    uint8_t dir = Sys_data.dir;   // 1: 充电, 0: 放电

    if (dir == 1 && Table_data.tab_per >= 10000)
    {
        Opera_data.cout_power += (Memory_data.discharge_cullen_bat * 100) / 30;   // 每15S +1%
        return;
    }
    else if (dir == 0 && Table_data.tab_per == 0)
    {
        Opera_data.cout_power += (Memory_data.discharge_cullen_bat * 100) / 10;   // 每5S -1%
        return;
    }

    // ========== 常规处理 ==========
    if (dir == 1)   // -------- 充电逻辑 --------
    {
        // 末段恒压补偿（防止电流减小导致增长过慢）
        if (Table_data.tab_per > 7500)
            Opera_data.cout_power += C_Cullen_1W;
        if (Table_data.tab_per > 8500)
            Opera_data.cout_power += C_Cullen_1W;
        if (Table_data.tab_per > 9200)
            Opera_data.cout_power += POWER_ADDITION_BASE;

        // 最小功率限制
        if (Opera_data.cout_power < POWER_MINIMUM_THRESHOLD)
            Opera_data.cout_power = POWER_MINIMUM_THRESHOLD;

        // 计算 k（相对比值，放大100倍）
        Table_data.bat_ending = 10000 - Memory_data.bat_level;
        Sys_data.k = (Table_data.bat_ending * 100) /
                    (10000 - Table_data.tab_per);
    }
    else   // -------- 放电逻辑 --------
    {
        Table_data.bat_ending = Memory_data.bat_level;
        Sys_data.k = (Table_data.bat_ending * 100) /
                    Table_data.tab_per;
    }

    process_printf((LOG_POWER | INFO),"soc modeC Sys_data.k is: %d " NEWLINE,Sys_data.k);

    // ========== 计算 j（绝对差值） ==========
    Sys_data.j = ABS(Memory_data.bat_level - Table_data.tab_per);

    process_printf((LOG_POWER | INFO),"soc modeC Sys_data.j is: %d " NEWLINE,Sys_data.j);

    // ========== 最终修正 ==========
    Opera_data.cout_power = Adjust_Cout_Power(
        Opera_data.cout_power,
        Sys_data.k,
        Sys_data.j,
        Sys_data.charge_end_time,
        Table_data.bat_ending); 
}

static uint32_t Adjust_Cout_Power(
    uint32_t current_power,
    uint32_t k_error,
    uint32_t j_error,
    uint8_t charge_end_time,
    uint32_t bat_ending)
{
    uint8_t multiplier_num = 1;
    uint8_t multiplier_den = 1;
    uint32_t addition = 0;

    /* 根据k误差选择倍率 */
    if(k_error >= K_ERROR_EXTREME_THRESHOLD)
    {
        multiplier_num = (charge_end_time == 1) ? 10 : 3;
        addition = POWER_ADDITION_BASE;
    }
    else if(k_error >= K_ERROR_VERY_HIGH_THRESHOLD)
    {
        multiplier_num = (charge_end_time == 1) ? 5 : 3;
        addition = POWER_ADDITION_BASE;
    }
    else if(k_error >= K_ERROR_HIGH_THRESHOLD)
    {
        if(charge_end_time == 1)
        {
            multiplier_num = 4;
            addition = POWER_ADDITION_BASE;
        }
        else
        {
            multiplier_num = 2;
            addition = 500;
        }
    }
    else if(k_error >= K_ERROR_MEDIUM_THRESHOLD)
    {
        multiplier_num = 3;
        multiplier_den = 2;   // 1.5倍
    }
    else if(k_error >= K_ERROR_SMALL_THRESHOLD)
    {
        if((j_error >= J_ERROR_LARGE_THRESHOLD) &&
           (bat_ending < BAT_ENDING_LOW_THRESHOLD))
        {
            multiplier_num = 3;
            multiplier_den = 2;
        }
    }
    else if(k_error >= K_ERROR_VERY_SMALL_THRESHOLD)
    {
        if((j_error >= J_ERROR_LARGE_THRESHOLD) &&
           (bat_ending < BAT_ENDING_LOW_THRESHOLD))
        {
            multiplier_num = 2;
            multiplier_den = 3;  // 0.66
        }
    }
    else if(k_error >= K_ERROR_TINY_THRESHOLD)
    {
        multiplier_num = 2;
        multiplier_den = 3;
    }
    else if(k_error > K_ERROR_MINIMAL_THRESHOLD)
    {
        multiplier_den = 2;     // 0.5
    }
    else
    {
        multiplier_den = 4;     // 0.25
    }

    /* 防止溢出，使用64位中间变量 */
    uint32_t temp = (uint32_t)current_power * multiplier_num;
    temp = temp / multiplier_den;
    temp += addition;

    Opera_data.cout_power_for_Adjust = temp;

    process_printf((LOG_POWER | INFO), "soc modeC cout_power is: %d "NEWLINE,temp);

    return (uint32_t)temp;
}

#define CLOUMB_TABLE_SIZE  11
#define CLOUMB_TABLE_LAST  (CLOUMB_TABLE_SIZE - 1)

/* M0 优化版：线性查找 + 纯32位运算 */
static uint32_t soc_lookup(uint16_t v,const uint16_t *v_table,const uint8_t *l_table)
{
    if (v < v_table[0])
        return 0;

    if (v >= v_table[CLOUMB_TABLE_LAST])
        return 10000;

    for (int i = 0; i < CLOUMB_TABLE_LAST; i++)
    {
        uint16_t v0 = v_table[i];
        uint16_t v1 = v_table[i + 1];

        if (v < v1)
        {
            uint16_t dv = v - v0;
            uint16_t range_v = v1 - v0;
            uint16_t range_l = l_table[i + 1] - l_table[i];

            /* 关键优化：
               先乘后除，保持 32 位
               你的电压范围一般几千，不会溢出 */
            uint32_t percent = (dv * range_l) / range_v + l_table[i];

            return percent * 100;
        }
    }

    return 10000;
}

void bat_cycle_derating(void)
{
    #if BAT_CYCLE_COUNT_DERATING_MODE
    /* **** 1.降额后的每一档都要重新老化
    *  **** 2.根据循环降额的变量 改变 tb_bt_v tb_cbt_v tb_cbt_v_5V TABLE表的参数
    *  **** 3.根据循环降额的变量 改变 Memory_data.discharge_cullen_bat & C_Cullen_out               
    */
    if(soc_out_data.down_credit_rating == Memory_data.down_credit_rating_BK)
        return;
    else
        Memory_data.down_credit_rating_BK = soc_out_data.down_credit_rating;


    switch (Memory_data.down_credit_rating_BK)
    {
    case 1:
        tb_bt_v[0] = 3000; /* 根据降额后的老化 修改 TABLE表 */ 

        Memory_data.discharge_cullen_bat = 5000;    /* 根据降额后的老化 修改 总库伦 */ 
        Memory_data.charge_cullen_bat    = 4000;    /* 根据降额后的老化 修改 总库伦 */ 
        break;
    case 2:
    case 3:
    break;

    default:
        break;
    }
    #endif
}

#endif
