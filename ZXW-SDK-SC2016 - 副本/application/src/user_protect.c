#include "all.h"

#if ENABLE_SOFT_PROJECT

// 初使化硬件保护寄存器。
void protect_hardware_init(void)
{
#if ENABLE_HARDWARE_OVP
    hal_protect_vbus_ovp_th_sel(0, settings_in_rom.protect[0].hardware_ovp_para);
    hal_protect_vbus_ovp(0, 0, settings_in_rom.protect[0].hardware_ovp_en);
    hal_protect_vbus_ovp_th_sel(1, settings_in_rom.protect[1].hardware_ovp_para);
    hal_protect_vbus_ovp(1, 1, settings_in_rom.protect[1].hardware_ovp_en);
#endif
#if ENABLE_HARDWARE_SCP
    hal_protect_vbus_scp_th_sel(0, settings_in_rom.protect[0].hardware_scp_para);
    hal_protect_vbus_scp_th_sel(1, settings_in_rom.protect[1].hardware_scp_para);
#endif
}

#define INPUT_MIN_VOLTAGE_VALUE 4000

#define INPUT_UVP2_5000_VALUE 4300
#define INPUT_UVP2_5000_RE_VALUE 4500

#define INPUT_UVP2_9000_VALUE 7600
#define INPUT_UVP2_9000_RE_VALUE 7900

#define INPUT_UVP2_12000_VALUE 10700
#define INPUT_UVP2_12000_RE_VALUE 11000

#define INPUT_UVP2_15000_VALUE 13700
#define INPUT_UVP2_15000_RE_VALUE 14000

#define INPUT_UVP2_20000_VALUE 18700
#define INPUT_UVP2_20000_RE_VALUE 19000

#define INPUT_MAX_VOLTAGE_VALUE 22000

#define INPUT_OVP2_5000_VALUE 6300
#define INPUT_OVP2_5000_RE_VALUE 5500

#define INPUT_OVP2_9000_VALUE 10500
#define INPUT_OVP2_9000_RE_VALUE 9700

#define INPUT_OVP2_12000_VALUE 13500
#define INPUT_OVP2_12000_RE_VALUE 12700

#define INPUT_OVP2_15000_VALUE 16500
#define INPUT_OVP2_15000_RE_VALUE 15700

#define INPUT_OVP2_20000_VALUE 21500
#define INPUT_OVP2_20000_RE_VALUE 20700

#define INPUT_MAX_CURRENT_VALUE 5000

#define OUTPUT_MIN_VOLTAGE_VALUE 3000

#define OUTPUT_UVP2_5000_VALUE 4300
#define OUTPUT_UVP2_9000_VALUE 7500
#define OUTPUT_UVP2_12000_VALUE 10500
#define OUTPUT_UVP2_15000_VALUE 13500
#define OUTPUT_UVP2_20000_VALUE 18500

#define OUTPUT_MAX_VOLTAGE_VALUE 22000

#define OUTPUT_OVP2_5000_VALUE 6300
#define OUTPUT_OVP2_9000_VALUE 10500

#define OUTPUT_OVP2_12000_VALUE 13500
#define OUTPUT_OVP2_15000_VALUE 16500
#define OUTPUT_OVP2_20000_VALUE 21500

#define OUTPUT_MAX_CURRENT_VALUE 5000

// 统一的输入保护检查函数 - 支持保护触发和恢复检查
bool check_input_protection_ex(uint8_t port_id, PROTECT_TYPE protect_type, uint32_t input_voltage, uint32_t protocol_voltage, uint32_t input_current, uint32_t protocol_current, PROTECT_CHECK_MODE mode)
{
    bool is_trigger_mode = (mode == PROTECT_CHECK_TRIG);

    switch (protect_type)
    {
    case PROTECT_INPUT_UVP1:
        if (is_trigger_mode)
        {
            return input_voltage < INPUT_MIN_VOLTAGE_VALUE;
        }
        else
        {
            return input_voltage > INPUT_MIN_VOLTAGE_VALUE + 500;
        }

    case PROTECT_INPUT_UVP2:
        if (protocol_voltage <= 5000)
        {
            if (is_trigger_mode)
            {
                return input_voltage < INPUT_UVP2_5000_VALUE;
            }
            else
            {
                return input_voltage > INPUT_UVP2_5000_RE_VALUE;
            }
        }
        else if (protocol_voltage <= 9000)
        {
            if (is_trigger_mode)
            {
                return input_voltage < INPUT_UVP2_9000_VALUE;
            }
            else
            {
                return input_voltage > INPUT_UVP2_9000_RE_VALUE;
            }
        }
        else if (protocol_voltage <= 12000)
        {
            if (is_trigger_mode)
            {
                return input_voltage < INPUT_UVP2_12000_VALUE;
            }
            else
            {
                return input_voltage > INPUT_UVP2_12000_RE_VALUE;
            }
        }
        else if (protocol_voltage <= 15000)
        {
            if (is_trigger_mode)
            {
                return input_voltage < INPUT_UVP2_15000_VALUE;
            }
            else
            {
                return input_voltage > INPUT_UVP2_15000_RE_VALUE;
            }
        }
        else if (protocol_voltage <= 20000)
        {
            if (is_trigger_mode)
            {
                return input_voltage < INPUT_UVP2_20000_VALUE;
            }
            else
            {
                return input_voltage > INPUT_UVP2_20000_RE_VALUE;
            }
        }
        else
        {
            if (is_trigger_mode)
            {
                return input_voltage < protocol_voltage - 2000;
            }
            else
            {
                return input_voltage > protocol_voltage - 2000;
            }
        }

    case PROTECT_INPUT_OVP1:
        // 检查输入过压保护1 - 触发模式下电压高于阈值触发保护，恢复模式下电压低于阈值允许恢复
        if (is_trigger_mode)
        {
            return input_voltage > INPUT_MAX_VOLTAGE_VALUE;
        }
        else
        {
            return input_voltage < (INPUT_MAX_VOLTAGE_VALUE - 500); // 使用恢复迟滞值
        }

    case PROTECT_INPUT_OVP2:
        if (protocol_voltage <= 5000)
        {
            if (is_trigger_mode)
            {
                return input_voltage > INPUT_OVP2_5000_VALUE;
            }
            else
            {
                return input_voltage < INPUT_OVP2_5000_RE_VALUE;
            }
        }
        else if (protocol_voltage <= 9000)
        {
            if (is_trigger_mode)
            {
                return input_voltage > INPUT_OVP2_9000_VALUE;
            }
            else
            {
                return input_voltage < INPUT_OVP2_9000_RE_VALUE;
            }
        }
        else if (protocol_voltage <= 12000)
        {
            if (is_trigger_mode)
            {
                return input_voltage > INPUT_OVP2_12000_VALUE;
            }
            else
            {
                return input_voltage < INPUT_OVP2_12000_RE_VALUE;
            }
        }
        else if (protocol_voltage <= 15000)
        {
            if (is_trigger_mode)
            {
                return input_voltage > INPUT_OVP2_15000_VALUE;
            }
            else
            {
                return input_voltage < INPUT_OVP2_15000_RE_VALUE;
            }
        }
        else if (protocol_voltage <= 20000)
        {
            if (is_trigger_mode)
            {
                return input_voltage > INPUT_OVP2_20000_VALUE;
            }
            else
            {
                return input_voltage < INPUT_OVP2_20000_RE_VALUE;
            }
        }
        else
        {
            if (is_trigger_mode)
            {
                return input_voltage > protocol_voltage + 2000;
            }
            else
            {
                return input_voltage < protocol_voltage + 2000;
            }
        }

    case PROTECT_INPUT_OCP1:
        if (is_trigger_mode)
        {
            return input_current > INPUT_MAX_CURRENT_VALUE;
        }
        else
        {
            return input_current < (INPUT_MAX_CURRENT_VALUE - 500); // 使用恢复迟滞值
        }

    case PROTECT_INPUT_OCP2:

        if (input_current > 500)
        {
            if (is_trigger_mode)
            {
                return input_current > protocol_current + 500;
            }
            else
            {
                return input_current < protocol_current; // 移除额外的500mA，当实际电流小于协议电流时允许恢复
            }
        }
        break;

    default:
        break;
    }
    return false;
}

// 统一的输出保护检查函数 - 只支持保护触发模式（适用于放电保护）
bool check_output_protection_ex(uint8_t port_id, PROTECT_TYPE protect_type, uint32_t output_voltage, uint32_t protocol_voltage, uint32_t output_current, uint32_t protocol_current)
{

    if (power[port_id].vbus_ready_flag == 0)
        return false;

    switch (protect_type)
    {
    case PROTECT_OUTPUT_UVP1:
        // 检查输出欠压保护1 - 触发模式下电压低于阈值触发保护
        return output_voltage < OUTPUT_MIN_VOLTAGE_VALUE;

    case PROTECT_OUTPUT_UVP2:

        if ((power[port_id].vbus_ready_flag) && (OUT_QC3 != protocol.dpdm[port_id].out.state) && (!protocol_direct_charge_det(port_id)))
        {
            if (protocol_voltage <= 5000)
            {
                return output_voltage < OUTPUT_UVP2_5000_VALUE;
            }
            else if (protocol_voltage <= 9000)
            {
                return output_voltage < OUTPUT_UVP2_9000_VALUE;
            }
            else if (protocol_voltage <= 12000)
            {
                return output_voltage < OUTPUT_UVP2_12000_VALUE;
            }
            else if (protocol_voltage <= 15000)
            {
                return output_voltage < OUTPUT_UVP2_15000_VALUE;
            }
            else if (protocol_voltage <= 20000)
            {
                return output_voltage < OUTPUT_UVP2_20000_VALUE;
            }
            else
            {
                return output_voltage < protocol_voltage - 2000; // 默认情况：输出电压低于协议电压2V则触发保护
            }
        }
    case PROTECT_OUTPUT_OVP1:
        // 检查输出过压保护1 - 触发模式下电压高于阈值触发保护
        return output_voltage > OUTPUT_MAX_VOLTAGE_VALUE;

    case PROTECT_OUTPUT_OVP2:

        if (power[port_id].vbus_ready_flag)
        {
            if (protocol_voltage <= 5000)
            {
                return output_voltage > OUTPUT_OVP2_5000_VALUE;
            }
            else if (protocol_voltage <= 9000)
            {
                return output_voltage > OUTPUT_OVP2_9000_VALUE;
            }
            else if (protocol_voltage <= 12000)
            {
                return output_voltage > OUTPUT_OVP2_12000_VALUE;
            }
            else if (protocol_voltage <= 15000)
            {
                return output_voltage > OUTPUT_OVP2_15000_VALUE;
            }
            else if (protocol_voltage <= 20000)
            {
                return output_voltage > OUTPUT_OVP2_20000_VALUE;
            }
            else
            {
                return output_voltage > protocol_voltage + 2000; // 默认情况：输出电压高于协议电压2V则触发保护
            }
        }

    case PROTECT_OUTPUT_OCP1:
        // 检查输出过流保护1 - 触发模式下电流超过阈值触发保护
        return output_current > OUTPUT_MAX_CURRENT_VALUE;

    case PROTECT_OUTPUT_OCP2:
        // 检查输出过流保护2 - 基于协议电流的保护
        return output_current > protocol_current + 500;

    default:
        break;
    }
    return false;
}

STRUCT_PROTECT protect[PORT_NUM];
void protect_port_det(uint8_t id)
{

    VoltageStatus Voltage_status;

    protect[id].trig = 0;
    protect[id].temp_software_flags = 0;

    switch (protect[id].state)
    {
    case 0:
        if (port[id].out.role)
        {
            protect[id].state = 1;
            protect[id].timer = 0;
            protect[id].software_flags = 0;
        }
        break;
    case 1:
        protect[id].temp_software_dp = (*adcval.dpdm[id].volt_dp > 4000);
        protect[id].temp_software_dm = (*adcval.dpdm[id].volt_dm > 4000);

        if (user_ports[id].port_mos_en)
        {
            // 根据端口角色区分处理输入或输出保护
            if (port[id].out.role == PORT_SINK)
            {
                // SINK模式：主要检查输入保护（来自端口的输入）
                protect[id].temp_software_uvp1 = check_input_protection_ex(id, PROTECT_INPUT_UVP1, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_TRIG);
                protect[id].temp_software_uvp2 = check_input_protection_ex(id, PROTECT_INPUT_UVP2, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_TRIG);

                protect[id].temp_software_ovp1 = check_input_protection_ex(id, PROTECT_INPUT_OVP1, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_TRIG);
                protect[id].temp_software_ovp2 = check_input_protection_ex(id, PROTECT_INPUT_OVP2, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_TRIG);

                protect[id].temp_software_ocp1 = check_input_protection_ex(id, PROTECT_INPUT_OCP1, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_TRIG);
                protect[id].temp_software_ocp2 = check_input_protection_ex(id, PROTECT_INPUT_OCP2, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_TRIG);
            }
            else if (port[id].out.role == PORT_SOURCE)
            {
                protect[id].temp_software_uvp1 = check_output_protection_ex(id, PROTECT_OUTPUT_UVP1, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id));
                protect[id].temp_software_uvp2 = check_output_protection_ex(id, PROTECT_OUTPUT_UVP2, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id));

                protect[id].temp_software_ovp1 = check_output_protection_ex(id, PROTECT_OUTPUT_OVP1, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id));
                protect[id].temp_software_ovp2 = check_output_protection_ex(id, PROTECT_OUTPUT_OVP2, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id));

                protect[id].temp_software_ocp1 = check_output_protection_ex(id, PROTECT_OUTPUT_OCP1, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id));
                protect[id].temp_software_ocp2 = check_output_protection_ex(id, PROTECT_OUTPUT_OCP2, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id));
            }
        }

        if (systick_state_keep(protect[id].temp_software_flags, &protect[id].timer, 500))
        {
            PRINT((LOG_PROTECT | INFO), "protect_soft_trig %d %d %d %d %d %x" NEWLINE,
                  id,
                  get_port_actual_voltage(id),
                  get_port_protocol_voltage(id),
                  get_port_actual_current(id),
                  get_port_protocol_current(id),
                  protect[id].temp_software_flags);

            protect[id].trig = 1;
            protect[id].timer = 0;
            protect[id].software_flags = protect[id].temp_software_flags;
            protect[id].temp_software_flags = 0;
            protect[id].state = 2; // 进入等待5秒状态
        }

        if (get_port_role(id) == PORT_NONE)
        {
            protect[id].state = 0;
            protect[id].timer = 0;
        }

        break;
    case 2:
        // 根据端口角色区分处理输入或输出保护
        if (get_port_role(id) == PORT_SINK)
        {
            // SINK模式：主要检查输入保护（来自端口的输入）
            if (protect[id].software_uvp1)
            {
                protect[id].temp_software_uvp1 = check_input_protection_ex(id, PROTECT_INPUT_UVP1, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_RE);
            }

            if (protect[id].software_uvp2)
            {
                protect[id].temp_software_uvp2 = check_input_protection_ex(id, PROTECT_INPUT_UVP2, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_RE);
            }

            if (protect[id].software_ovp1)
            {
                protect[id].temp_software_ovp1 = check_input_protection_ex(id, PROTECT_INPUT_OVP1, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_RE);
            }

            if (protect[id].software_ovp2)
            {
                protect[id].temp_software_ovp2 = check_input_protection_ex(id, PROTECT_INPUT_OVP2, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_RE);
            }

            if (protect[id].software_ocp1)
            {
                protect[id].temp_software_ocp1 = check_input_protection_ex(id, PROTECT_INPUT_OCP1, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_RE);
            }

            if (protect[id].software_ocp2)
            {
                protect[id].temp_software_ocp2 = check_input_protection_ex(id, PROTECT_INPUT_OCP2, get_port_actual_voltage(id), get_port_protocol_voltage(id), get_port_actual_current(id), get_port_protocol_current(id), PROTECT_CHECK_RE);
            }
        }
        else if (port[id].out.role == PORT_SOURCE)
        {
            ;
        }

        if (systick_state_keep((protect[id].temp_software_flags == protect[id].software_flags), &protect[id].timer, 500))
        {
            PRINT((LOG_PROTECT | INFO), "protect_soft_RE %d %d %d %d %d %x" NEWLINE,
                  id,
                  get_port_actual_voltage(id),
                  get_port_protocol_voltage(id),
                  get_port_actual_current(id),
                  get_port_protocol_current(id),
                  protect[id].temp_software_flags);
            protect[id].timer = 0;
            protect[id].temp_software_flags = 0;
            protect[id].software_flags = 0;
            protect[id].state = 0;
        }

        if (get_port_role(id) == PORT_NONE)
        {
            protect[id].state = 0;
            protect[id].timer = 0;
            protect[id].software_flags = 0;
        }
        break;
    case 3: // 等待5秒状态
        break;
    default:
        break;
    }
}

void protect_bat_det(void)
{
    uint16_t bat_temp = *adcval.battery_voltage;

    // 过压
    if (sys_bat.high_voltage_project == 0)
    {
        if (bat_temp >= sys_bat.eoc_voltage)
        {
            sys_bat.high_voltage_project = 1;
        }
    }
    else
    {
        if (bat_temp <= (sys_bat.eoc_voltage - 200))
        {
            sys_bat.high_voltage_project = 0;
        }
    }

    if (bat_temp <= sys_bat.cut_off_voltage)
    {
        sys_bat.cut_off = 1;
    }

    if (sys_bat.cut_off)
    {
        if ((sys_ctrt.charge_port < 0xff) && (sys_bat.level >= 1)) // 低电后的恢复条件为充电+电量大于1%
        {
            sys_bat.cut_off = 0;
        }
    }
}

void user_protect_ignore_fun(void)
{
    sys_ctrt.user_protect_ignore = 1;
    sys_ctrt.user_protect_ignore_time = 0;
}

void protect_module(void)
{
    if (sys_ctrt.user_protect_ignore)
    {
        if (systick_timeout(&sys_ctrt.user_protect_ignore_time, 3000))
        {
            sys_ctrt.user_protect_ignore = 0;
            protect[0].timer = 0;
            protect[1].timer = 0;
            protect[2].timer = 0;
            protect[0].trig = 0;
            protect[1].trig = 0;
            protect[2].trig = 0;
        }
        return;
    }

    function_loop(protect_port_det, PORT_NUM - 2, (uint8_t *)settings_in_ram.hardware.port_type);
    // protect_bat_det();
}

void print_projcet(void)
{
    PRINT((LOG_PROTECT | INFO), "ntc_bat_project %d %d" NEWLINE,
          sys_ctrt.ntc_project_software_flags,
          sys_bat.project_software_flags);
}
#endif
