#ifndef __USER_ALGORITHM_LIBRARY_H__
#define __USER_ALGORITHM_LIBRARY_H__

#include "public.h"


// 算法开关宏定义
//#define ENABLE_BINARY_SEARCH_16BIT_AUTO    // 启用二分查找算法
//#define ENABLE_FLETCHER16                // 启用Fletcher-16校验和算法
//#define ENABLE_SENSOR_FILTER             // 启用传感器滤波算法
#define ENABLE_U16_U8_CONVERSION          // 启用16位与8位数据转换功能

// 设置某一位
#define U_BIT_SET(REG, BIT)       ((REG) |= (1U << (BIT)))

// 清除某一位
#define U_BIT_CLR(REG, BIT)       ((REG) &= ~(1U << (BIT)))

// 翻转某一位
#define U_BIT_TGL(REG, BIT)       ((REG) ^= (1U << (BIT)))

// 读取某一位（返回 0 或 非0）
#define U_BIT_READ(REG, BIT)      (((REG) >> (BIT)) & 1U)

// 判断某一位是否置位（返回 true/false）
#define U_IS_BIT_SET(REG, BIT)    (((REG) & (1U << (BIT))) != 0U)


/* 取最大/最小值 */
#define U_MAX(a, b)               (((a) > (b)) ? (a) : (b))
#define U_MIN(a, b)               (((a) < (b)) ? (a) : (b))

/* 限制值在范围内 */
#define U_CLAMP(val, min, max)    (((val) < (min)) ? (min) : ((val) > (max)) ? (max) : (val))

/* 取绝对值（避免函数调用开销）*/
#define U_ABS(x)                  (((x) < 0) ? -(x) : (x))


#define STATE_TRANSITION(current_state, new_state) \
    do { \
        PRINT((LOG_APP | INFO), "State: %s -> %s" NEWLINE, #current_state, #new_state); \
        (current_state) = (new_state); \
    } while(0)

#ifdef ENABLE_BINARY_SEARCH_16BIT_AUTO
/**
 * @brief 在一个16位有符号整型数组中执行二分查找，自动识别升序/降序。
 *        假设数组长度和索引不超过 65535。
 * @param arr 指向已排序的 int16_t 数组的指针。
 * @param size 数组中元素的数量 (uint16_t, 最大 65535)。
 * @param target 要查找的 int16_t 目标值。
 * @return 如果找到目标值，返回其在数组中的 uint16_t 索引；
 *         如果未找到，返回 0xFFFF (作为 -1 的 uint16_t 表示)。
 */
uint16_t binary_search_16bit_auto(int16_t const *const arr, uint16_t size, int16_t target);
#endif

#ifdef ENABLE_FLETCHER16
/**
 * @brief 计算数据块的 Fletcher-16 校验和
 * 
 * Fletcher-16 是一种校验和算法，用于验证数据完整性。
 * 它比简单的校验和更可靠，因为它考虑了数据顺序。
 * 
 * 算法原理：
 * 1. 使用两个累加器 sum1 和 sum2（8位变量）
 * 2. sum1 是所有数据字节的模255和
 * 3. sum2 是 sum1 在每个步骤中的值的模255累积和
 * 4. 最终结果是 (sum2 << 8) | sum1
 * 
 * @param data 指向要计算校验和的数据的指针
 * @param len  数据长度（以字节为单位）
 * @return     16位 Fletcher 校验和
 */
uint16_t fletcher16(const uint8_t *const data, uint16_t len);
#endif

#ifdef ENABLE_SENSOR_FILTER
// ===== 配置 =====
#define MEDIAN_WINDOW_SIZE 5   // 必须为奇数，建议 3/5/7
#define IIR_SHIFT  3           // IIR 平滑强度，数值越大平滑效果越强

// ===== 中值滤波器结构 =====
typedef struct {
    int16_t buf[MEDIAN_WINDOW_SIZE];
    uint8_t idx;
    uint8_t count;
} MedianFilter_t;

// ===== 初始化（系统启动后调用）=====
/**
 * @brief 初始化传感器滤波器
 * @param initial_val 初始值，用于预填充缓冲区
 * @note 输入范围：-32768 至 32767（16位有符号整数）
 */
void sensor_filter_init(int16_t initial_val);

// ===== 两级滤波接口 =====
/**
 * @brief 对传感器原始数据进行两级滤波（中值滤波 + IIR平滑滤波）
 * @param raw_val 原始传感器数据
 * @return 滤波后的数据
 * @note 输入范围：-32768 至 32767（16位有符号整数）
 * @note 滤波算法：先通过中值滤波器去除尖峰噪声，再通过IIR滤波器进行平滑
 */
int16_t sensor_filter(int16_t raw_val);
#endif

#ifdef ENABLE_U16_U8_CONVERSION
// 拆分8位 合并16位
typedef struct {
    uint8_t high;  // MSB
    uint8_t low;   // LSB
} u16_bytes_t;

/**
 * @brief 将两个8位数据合并成16位数据
 * @param high 高8位
 * @param low 低8位
 * @return 合并后的16位数据
 */
inline uint16_t u8_to_u16(uint8_t high, uint8_t low);

/**
 * @brief 将16位数据拆分成两个8位数据
 * @param val 16位数据
 * @return 包含高低8位的结构体
 */
inline u16_bytes_t u16_to_u8(uint16_t val);
#endif

#endif // __USER_ALGORITHM_LIBRARY_H__
