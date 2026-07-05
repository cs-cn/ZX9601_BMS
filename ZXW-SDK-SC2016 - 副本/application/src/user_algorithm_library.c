#include "user_algorithm_library.h"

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
uint16_t binary_search_16bit_auto(int16_t const *const arr, uint16_t size, int16_t target)
{
    // 1. 快速边界检查和单元素处理
    if (size == 0 || (size == 1 && arr[0] != target))
        return 0xFFFFU; // Not found (empty or single mismatch)
    if (size == 1)
        return 0; // Found at index 0

    // 2. 自动识别排序顺序 (仅需检查前几个不等元素)
    uint8_t is_ascending = 1U; // Use uint_fast8_t for boolean flag (often 8-bit on M0)
    uint16_t i = 1U;
    for (; i < size; i++)
    {
        if (arr[i] > arr[i - 1U])
        {
            is_ascending = 1U;
            break;
        }
        if (arr[i] < arr[i - 1U])
        {
            is_ascending = 0U;
            break;
        }
        // If equal, continue checking
    }
    // If loop completes, all elements are equal, is_ascending remains 1 (logic works)

    // 3. 核心二分查找逻辑
    uint16_t low = 0U;
    uint16_t high = size - 1U;
    uint16_t mid;

    while (low <= high)
    {
        mid = low + ((high - low) >> 1); // Calculate mid-point, prevent overflow

        if (arr[mid] == target)
        {
            return mid; // Target found, return index
        }

        // Adjust search range based on order and comparison
        if (is_ascending != (arr[mid] < target))
        {
            // 如果 mid 是 0，high 将变成 0xFFFF，这是无效的
            // 所以我们需要在调整 high 之前检查 mid 是否为 0
            if (mid == 0)
            {
                break; // 无法再缩小范围，退出循环
            }
            high = mid - 1U;
        }
        else
        {
            low = mid + 1U;
        }
    }

    return 0xFFFFU; // Target not found
}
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
uint16_t fletcher16(const uint8_t *const data, uint16_t len)
{
    uint8_t sum1 = 0;
    uint8_t sum2 = 0;

    for (uint16_t i = 0; i < len; ++i)
    {
        sum1 += data[i];
        if (sum1 >= 255)
            sum1 -= 255;

        sum2 += sum1;
        if (sum2 >= 255)
            sum2 -= 255;
    }

    return (uint16_t)(sum2 << 8) | sum1;
}
#endif

#ifdef ENABLE_SENSOR_FILTER

// 初始化中值滤波器
static void median_init(MedianFilter_t *mf)
{
    mf->idx = 0;
    mf->count = 0;
    for (int i = 0; i < MEDIAN_WINDOW_SIZE; i++)
    {
        mf->buf[i] = 0;
    }
}

// 插入新值并返回中值（高效插入排序）
static int16_t median_update(MedianFilter_t *mf, int16_t new_val)
{
    // 存入环形缓冲区
    mf->buf[mf->idx] = new_val;
    mf->idx = (mf->idx + 1) % MEDIAN_WINDOW_SIZE;
    if (mf->count < MEDIAN_WINDOW_SIZE)
        mf->count++;

    // 对当前有效数据做插入排序（原地）
    int16_t temp_buf[MEDIAN_WINDOW_SIZE];
    int n = mf->count;
    for (int i = 0; i < n; i++)
    {
        temp_buf[i] = mf->buf[(mf->idx + i) % MEDIAN_WINDOW_SIZE];
    }

    // 插入排序（n 很小，效率高）
    for (int i = 1; i < n; i++)
    {
        int16_t key = temp_buf[i];
        int j = i - 1;
        while (j >= 0 && temp_buf[j] > key)
        {
            temp_buf[j + 1] = temp_buf[j];
            j--;
        }
        temp_buf[j + 1] = key;
    }

    return temp_buf[n / 2]; // 中位数
}

// ===== 全局状态 =====
static MedianFilter_t mf = {0};
static int32_t iir = 0;

// ===== 初始化（系统启动后调用）=====
/**
 * @brief 初始化传感器滤波器
 * @param initial_val 初始值，用于预填充缓冲区
 * @note 输入范围：-32768 至 32767（16位有符号整数）
 */
void sensor_filter_init(int16_t initial_val)
{
    median_init(&mf);

    // 预填充中值缓冲区（避免初始无效中值）
    for (int i = 0; i < MEDIAN_WINDOW_SIZE; i++)
    {
        median_update(&mf, initial_val);
    }

    iir = initial_val;
}

// ===== 两级滤波接口 =====
/**
 * @brief 对传感器原始数据进行两级滤波（中值滤波 + IIR平滑滤波）
 * @param raw_val 原始传感器数据
 * @return 滤波后的数据
 * @note 输入范围：-32768 至 32767（16位有符号整数）
 * @note 滤波算法：先通过中值滤波器去除尖峰噪声，再通过IIR滤波器进行平滑
 */
int16_t sensor_filter(int16_t raw_val)
{
    int16_t med = median_update(&mf, raw_val);
    iir += (med - iir) >> IIR_SHIFT;
    return (int16_t)iir;
}
#endif

#ifdef ENABLE_U16_U8_CONVERSION

inline uint16_t u8_to_u16(uint8_t high, uint8_t low)
{
    return ((uint16_t)high << 8U) | (uint16_t)low;
}

inline u16_bytes_t u16_to_u8(uint16_t val)
{
    u16_bytes_t r;
    r.high = (uint8_t)(val >> 8U);
    r.low  = (uint8_t)(val & 0xFFU);
    return r;
}
#endif



