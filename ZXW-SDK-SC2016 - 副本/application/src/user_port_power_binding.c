#include "user_port_power_binding.h"

#define POWER_NUM_MAX 2

// 电源信息数组，支持最多POWER_NUM_MAX个电源
static power_supply_info_t power_supplies[POWER_NUM_MAX];

// 端口绑定信息数组，每个端口可以绑定到一个电源
static port_binding_info_t port_bindings[PORT_NUM];

/**
 * @brief 初始化端口电源绑定管理系统
 */
void port_power_binding_init(void)
{
    // 初始化所有电源信息
    for (int i = 0; i < POWER_NUM_MAX; i++)
    {
        power_supplies[i].ip_num = i;
        power_supplies[i].is_shared = false;
        power_supplies[i].shared_count = 0;
    }

    // 初始化所有端口绑定信息
    for (int i = 0; i < PORT_NUM; i++)
    {
        port_bindings[i].port_id = i;
        port_bindings[i].bound_power_ip = 0xFF; // 0xFF 表示未绑定
        port_bindings[i].is_bound = false;
    }
}

/**
 * @brief 将指定端口绑定到指定电源
 * @param port_id 端口ID
 * @param power_ip 电源IP号
 * @return 绑定是否成功
 */
bool bind_port_to_power(uint8_t port_id, uint8_t power_ip)
{
    // 参数检查
    if (port_id >= PORT_NUM || power_ip >= POWER_NUM_MAX)
    {
        return false;
    }

    // 如果端口已经绑定到其他电源，先解除原绑定
    if (port_bindings[port_id].is_bound)
    {
        unbind_port_from_power(port_id);
    }

    // 更新端口绑定信息
    port_bindings[port_id].bound_power_ip = power_ip;
    port_bindings[port_id].is_bound = true;

    // 更新电源信息
    power_supplies[power_ip].shared_count++;
    power_supplies[power_ip].is_shared = (power_supplies[power_ip].shared_count > 1);

    return true;
}

/**
 * @brief 解除指定端口的电源绑定
 * @param port_id 端口ID
 * @return 解绑是否成功
 */
bool unbind_port_from_power(uint8_t port_id)
{
    // 参数检查
    if (port_id >= PORT_NUM)
    {
        return false;
    }

    // 检查端口是否有绑定电源
    if (!port_bindings[port_id].is_bound)
    {
        return false;
    }

    uint8_t bound_power_ip = port_bindings[port_id].bound_power_ip;

    // 更新端口绑定信息
    port_bindings[port_id].bound_power_ip = 0xFF;
    port_bindings[port_id].is_bound = false;

    // 更新电源信息
    if (power_supplies[bound_power_ip].shared_count > 0)
    {
        power_supplies[bound_power_ip].shared_count--;
        power_supplies[bound_power_ip].is_shared = (power_supplies[bound_power_ip].shared_count > 1);
    }

    return true;
}

/**
 * @brief 获取指定端口绑定的电源IP号
 * @param port_id 端口ID
 * @return 电源IP号，如果未绑定则返回0xFF
 */
uint8_t get_port_bound_power_ip(uint8_t port_id)
{
    if (port_id >= PORT_NUM)
    {
        return 0xFF;
    }

    return port_bindings[port_id].bound_power_ip;
}

/**
 * @brief 检查指定电源是否被共享（多个端口使用）
 * @param power_ip 电源IP号
 * @return 是否被共享
 */
bool is_power_supply_shared(uint8_t power_ip)
{
    if (power_ip >= POWER_NUM_MAX)
    {
        return false;
    }

    return power_supplies[power_ip].is_shared;
}

/**
 * @brief 获取绑定到指定电源的端口数量
 * @param power_ip 电源IP号
 * @return 绑定的端口数量
 */
uint8_t get_power_shared_count(uint8_t power_ip)
{
    if (power_ip >= POWER_NUM_MAX)
    {
        return 0;
    }

    return power_supplies[power_ip].shared_count;
}

/**
 * @brief 获取指定端口的绑定状态
 * @param port_id 端口ID
 * @return 是否已绑定电源
 */
bool is_port_bound_to_power(uint8_t port_id)
{
    if (port_id >= PORT_NUM)
    {
        return false;
    }

    return port_bindings[port_id].is_bound;
}

/**
 * @brief 定时打印端口绑定的电源以及电源上的共享状态
 */
void port_power_binding_print_timed(void)
{
    for (uint8_t port_id = 0; port_id < PORT_NUM; port_id++)
    {
        if (settings_in_ram.hardware.port_type[port_id])
        {
            PRINT((LOG_PORT | INFO), "Port %d: bound=%d, power_ip=%d" NEWLINE,
                  port_id,
                  is_port_bound_to_power(port_id),
                  get_port_bound_power_ip(port_id));
        }
    }

    // 打印所有电源的共享状态
    for (uint8_t power_id = 0; power_id < POWER_NUM_MAX; power_id++)
    {
        PRINT((LOG_PORT | INFO), "Power %d: shared=%d, count=%d" NEWLINE,
              power_id,
              is_power_supply_shared(power_id),
              get_power_shared_count(power_id));
    }
}

void port_power_manager(void)
{
    uint8_t port_role;

    // 遍历所有端口
    for (uint8_t id = 0; id < PORT_NUM; id++)
    {
        port_role = get_port_role(id);

        // 如果端口角色为SOURCE或SINK，则绑定到电源0；否则解绑
        if ((port_role == PORT_SOURCE) || (port_role == PORT_SINK))
        {
            #if 0
            bind_port_to_power(id, 0);
            #else
            // if(id==0)
            // {
            //     bind_port_to_power(id, 0);
            // }
            // else
            // {
                bind_port_to_power(id, 1);
            // }
            #endif
        }
        else
        {
           if(get_port_steady_role(id)==PORT_NONE)
           {
                unbind_port_from_power(id);
           }
        }
    }
}
