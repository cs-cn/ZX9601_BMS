#ifndef __USER_DEBUG_H__
#define __USER_DEBUG_H__

#include "public.h"

/**
 * @brief 打印端口相关信息
 * @param None
 * @retval None
 */
void port_print(void);

/**
 * @brief 打印系统数据
 * @param None
 * @retval None
 */
void print_sys_data(void);

/**
 * @brief 调试打印函数，定期调用打印函数输出调试信息
 * @param None
 * @retval None
 */
void debug_print(void);

#endif /* __USER_DEBUG_H__ */
