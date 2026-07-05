#ifndef __PUBLIC_H__
#define __PUBLIC_H__

#include "device.h"


/**
 * @brief 系统滴答定时器初始化
 *
 * 配置并启动系统滴答定时器，用于提供系统基础时间基准
 *
 * @param count     1ms计数次数，时间计算公式: time = 8M / count
 * @param irq       系统滴答(CORET)中断号
 * @param priority  中断优先级
 */
void systick_init(uint32_t count, IRQn_Type irq, uint8_t priority);

/**
 * @brief 检查超时状态
 *
 * 判断指定的时间是否已经超时
 *
 * @param p   时间计数器指针，用于记录起始时间
 * @param ms  超时时间(毫秒)
 * @return true  已超时
 * @return false 未超时
 */
bool systick_timeout(uint16_t* p, uint16_t ms);

/**
 * @brief 保持状态指定时间
 *
 * 在指定时间内保持某个状态不变
 *
 * @param state  要保持的状态值
 * @param pc     状态计数器指针，用于记录状态持续时间
 * @param ms     状态保持时间(毫秒)
 * @return true  状态保持时间未到
 * @return false 状态保持时间已到
 */
bool systick_state_keep(uint8_t state, uint16_t* pc, uint16_t ms);

/**
 * @brief 检测IO引脚下降沿
 *
 * 检测两个IO引脚是否同时出现下降沿
 *
 * @param state  状态机状态指针
 * @param timer  计时器指针
 * @param io1    第一个IO引脚编号
 * @param io2    第二个IO引脚编号
 * @return true  检测到下降沿
 * @return false 未检测到下降沿
 */
bool sys_edge_is_falling(uint8_t* state, uint16_t* timer, uint8_t io1, uint8_t io2);

/**
 * @brief 检测IO引脚上升沿
 *
 * 检测两个IO引脚是否同时出现上升沿
 *
 * @param state  状态机状态指针
 * @param timer  计时器指针
 * @param io     第一个IO引脚编号
 * @param io2    第二个IO引脚编号
 * @return true  检测到上升沿
 * @return false 未检测到上升沿
 */
bool sys_edge_is_rising(uint8_t* state, uint16_t* timer, uint8_t io, uint8_t io2);

/**
 * @brief 平滑滤波处理
 *
 * 对输入的数值进行平滑滤波处理，减少数据抖动
 *
 * @param var_real    实际采样值
 * @param var_smooth  平滑后输出值指针
 * @param base        平滑系数(0-255)，值越大平滑效果越强
 */
void sys_unit_smooth_filter(uint16_t var_real, uint16_t* var_smooth, uint8_t base);

/**
 * @brief 打印内存数据
 *
 * 将指定地址开始的一段内存数据以十六进制格式打印出来
 *
 * @param start_addr 内存起始地址
 * @param data       数据指针
 * @param len        数据长度
 */
void print_memory(uint32_t start_addr, uint8_t* data, uint16_t len);

/**
 * @brief 字节序反转
 *
 * 将字节数组中的字节顺序进行反转
 *
 * @param array   待处理的字节数组指针
 * @param length  数组长度
 */
void reverse_bytes(uint8_t* array, uint32_t length);

#endif

