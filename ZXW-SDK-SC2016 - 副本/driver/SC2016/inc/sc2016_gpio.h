#ifndef __SC2016_GPIO_H__
#define __SC2016_GPIO_H__

#include "types.h"

#define DGPIO_NUM   (8)
#define AGPIO_NUM   (5)
#define GPIO_NUM    (DGPIO_NUM + AGPIO_NUM)
#define DGPIO_ALL   (0xFF)
#define AGPIO_ALL   (0x1F00)

typedef enum {
    GPIO0  = BIT(0),
    GPIO1  = BIT(1),
    GPIO2  = BIT(2),
    GPIO3  = BIT(3),
    GPIO4  = BIT(4),
    GPIO5  = BIT(5),
    GPIO6  = BIT(6),
    GPIO7  = BIT(7),
    AGPIO0 = BIT(8),
    AGPIO1 = BIT(9),
    AGPIO2 = BIT(10),
    AGPIO3 = BIT(11),
    AGPIO4 = BIT(12),
} GPIO_PIN;

/**
 * io口模式选择：
 *     GPIO_MODE_INPUT：  读取input高低电平
 *     GPIO_MODE_OUTPUT： 输出高低电平
 *     GPIO_MODE_ANA：    读取adc值
 */
typedef enum {
    GPIO_MODE_INPUT,
    GPIO_MODE_OUTPUT,
    // GPIO_MODE_ANA
} GPIO_MODE;

/**
 * io口驱动能力选择：
 *     GPIO_RES_PU：  拉高时，由上拉电阻驱动；拉低时，由mos管驱动
 *     GPIO_RES_PD：  拉高时，由mos管驱动；拉低时，由下拉电阻驱动
 *     GPIO_RES_NONE：拉高拉低时，都由mos管驱动
 */
typedef enum {
    GPIO_RES_PU,
    GPIO_RES_PD,
    GPIO_RES_NONE
} GPIO_RES;

/**
 * io口触发中断条件：
 *     GPIO_INT_RISIN：  上升沿触发
 *     GPIO_INT_FALLING：下降沿触发
 *     GPIO_INT_EDGE：   任意沿触发
 */
typedef enum {
    GPIO_INT_RISING,
    GPIO_INT_FALLING,
    GPIO_INT_EDGE,
} GPIO_INT;

/**
 * @brief 配置GPIO的工作模式
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param mode GPIO_MODE_INPUT:输入模式
 *             GPIO_MODE_OUTPUT:输出模式
 */
void hal_gpio_mode(uint32_t pin, GPIO_MODE mode);

/**
 * @brief 配置GPIO内部的上下电阻
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param res PU/PD/NONE 上拉/下拉/关闭上下拉
 */
void hal_gpio_res(uint32_t pin, GPIO_RES res);

/**
 * @brief 打开GPIO的中断使能
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param intr 需开启的中断类型，RISING/FALLING/EDGE
 */
void hal_gpio_enable_intr(uint32_t pin, GPIO_INT intr);

/**
 * @brief 关闭GPIO的中断使能
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 */
void hal_gpio_disable_intr(uint32_t pin);

/**
 * @brief 在输出模式下，配置GPIO的输出极性
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param status ENABLE-输出高，DISABLE-输出低
 */
void hal_gpio_output(uint32_t pin, STATE status);

/**
 * @brief 在输出模式下，toggle变化GPIO的输出极性
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 */
void hal_gpio_output_toggle(uint32_t pin);

/**
 * @brief 输出模式下，GPIO获取当前输出极性
 *
 * @param pin GPIO引脚编号  (仅单GPIO操作)
 * @return true 当前输出高
 * @return false 当前输出低
 */
bool hal_gpio_get_output(GPIO_PIN pin);

/**
 * @brief 输入模式下，GPIO获取当前输入极性
 *
 * @param pin GPIO引脚编号 (仅单GPIO操作)
 * @return true 当前输入高
 * @return false 当前输入低
 */
bool hal_gpio_get_input(GPIO_PIN pin);

/**
 * @brief 清除GPIO的中断标志
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 */
void hal_gpio_clr_intr_flag(uint32_t pin);

/**
 * @brief 配置GPIO的输入输出模式
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param mode 输入输出模式，0-INPUT，1-OUTPUT
 */
void hal_gpio_mode_raw(uint32_t pin, uint32_t mode);

/**
 * @brief 配置GPIO的输出高低电平
 *
 * @param pin GPIO引脚编号 (可多GPIO并行操作)
 * @param output 输出高低电平，0-LOW，1-HIGH
 */
void hal_gpio_output_raw(uint32_t pin, uint32_t output);

/**
 * @brief 注册gpio回调函数
 *
 * @param pin gpio GPIO引脚编号 (可多GPIO并行操作)
 * @param p_gpio_cb gpio信号捕获到后执行的回调函数
 */
void hal_gpio_register_callback(uint32_t pin, pFunc p_gpio_cb);

#endif
