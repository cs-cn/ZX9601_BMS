#ifndef _USER_PORT_POWER_ALLOCATION_H_
#define _USER_PORT_POWER_ALLOCATION_H_

#include "all.h"




void update_power_budget_input(uint8_t id, uint8_t power);
void update_power_budget_output(uint8_t id, uint8_t power);
void set_power_limit_charge_and_discharge_bugget(uint8_t id);
void port_power_power_budget_management(void);
void soc_update_power_budget(void);

/**
 * @brief 功率分配函数 - 根据工作状态（充电或放电）和温度确定输出功率
 * @param work_mode 工作模式 (MODE_CHARGING表示充电, MODE_DISCHARGING表示放电)
 * @param temperature 温度值 (摄氏度)
 * @return 计算得出的功率值 (瓦特)
 */
uint8_t power_allocation_function(uint8_t work_mode, int8_t temperature);

#endif /* _USER_PORT_POWER_ALLOCATION_H_ */
