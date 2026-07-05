#include "all.h"

void port_fast_charging_ctrl(uint8_t id, uint8_t enable)
{
    set_fastcharge_protocol_enable(id, PD, enable);
    set_fastcharge_protocol_enable(id, QC2, enable);
    set_fastcharge_protocol_enable(id, QC3, enable);
    set_fastcharge_protocol_enable(id, AFC, enable);
    set_fastcharge_protocol_enable(id, SCP, enable);
    set_fastcharge_protocol_enable(id, VOOC, enable);
    set_fastcharge_protocol_enable(id, UFCS, enable);
    set_fastcharge_protocol_enable(id, APPLE, 1);
    set_fastcharge_protocol_enable(id, XIAOMI, enable);
    set_fastcharge_protocol_enable(id, BC12, 1);
    set_fastcharge_protocol_enable(id, HVDCP, enable);
}

void power_limit_pdo_set(uint8_t id, uint8_t power)
{
    switch (power)
    {
    case 14:
        set_pd_standard_parameters(id, 5, 2400, 1);
        set_pd_standard_parameters(id, 9, 1500, 1);
        set_pd_standard_parameters(id, 12, 2500, 0);
        break;
    case 20:
        set_pd_standard_parameters(id, 5, 3000, 1);
        set_pd_standard_parameters(id, 9, 2200, 1);
        set_pd_standard_parameters(id, 12, 2500, 0);
        break;
    case 30:
        set_pd_standard_parameters(id, 5, 3000, 1);
        set_pd_standard_parameters(id, 9, 3000, 1);
        set_pd_standard_parameters(id, 12, 2500, 1);
        // set_pd_standard_parameters(id, 15, 2000, 1);

        if (protocol.pd[id].out.xiaomi_verify)
        {
            // set_pd_standard_parameters(id, 20, 1500, 1);
            // set_pd_pps_parameters(id, 1, 5000, 11000, 2700, 1);
            // set_pd_pps_parameters(id, 2, 5000, 20000, 1500, 1);
        }
        else
        {
            // set_pd_standard_parameters(id, 20, 1500, 1);
            #if USER_2016
            // set_pd_pps_parameters(id, 1, 3300, 11000, 2700, 1);
            // set_pd_pps_parameters(id, 2, 5000, 21000, 1420, 1);
            #else
            set_pd_pps_parameters(id, 1, 5000, 11000, 2700, 1);
            set_pd_pps_parameters(id, 2, 5000, 20000, 1500, 1);
            #endif
        }
        
        #if USER_2016
        // set_ufcs_parameters(id, 0, 3400, 5500, 400, 3000, 1);
        #else
        set_ufcs_parameters(id, 0, 5000, 11000, 400, 2700, 1);
        #endif

        break;

    case 33:

        set_pd_standard_parameters(id, 5, 3000, 1);
        set_pd_standard_parameters(id, 9, 3000, 1);
        set_pd_standard_parameters(id, 12, 2500, 1);
        set_pd_standard_parameters(id, 15, 2000, 1);

        if (protocol.pd[id].out.xiaomi_verify)
        {
            set_pd_standard_parameters(id, 20, 1500, 1);
            set_pd_pps_parameters(id, 1, 5000, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 20000, 1500, 1);
        }
        else
        {
            set_pd_standard_parameters(id, 20, 1500, 1);

            #if USER_2016
            set_pd_pps_parameters(id, 1, 3300, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 21000, 1570, 1);
            #else
            set_pd_pps_parameters(id, 1, 5000, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 20000, 1500, 1);
            #endif

        }

        #if USER_2016
            set_ufcs_parameters(id, 0, 3400, 5500, 400, 3000, 1);
        #else
            set_ufcs_parameters(id, 0, 5000, 11000, 400, 3000, 1);
        #endif

        break;

    case 45:

        set_pd_standard_parameters(id, 5, 3000, 1);
        set_pd_standard_parameters(id, 9, 3000, 1);
        set_pd_standard_parameters(id, 12, 3000, 1);
        set_pd_standard_parameters(id, 15, 3000, 1);

        if (protocol.pd[id].out.xiaomi_verify)
        {
            set_pd_standard_parameters(id, 20, 2250, 1);
            set_pd_pps_parameters(id, 1, 5000, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 20000, 2250, 1);
        }
        else
        {
            set_pd_standard_parameters(id, 20, 2250, 1);
            
            #if USER_2016
            set_pd_pps_parameters(id, 1, 3300, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 21000, 2140, 1);
            #else
            set_pd_pps_parameters(id, 1, 5000, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 20000, 2250, 1);
            #endif

        }

        #if USER_2016
        set_ufcs_parameters(id, 0, 3400, 5500, 400, 3000, 1);
        #else
        set_ufcs_parameters(id, 0, 5000, 11000, 400, 3000, 1);
        #endif

        break;

    case 65:
        set_pd_standard_parameters(id, 5, 3000, 1);
        set_pd_standard_parameters(id, 9, 3000, 1);
        set_pd_standard_parameters(id, 12, 3000, 1);
        set_pd_standard_parameters(id, 15, 3000, 1);

        if (protocol.pd[id].out.xiaomi_verify)
        {
            set_pd_standard_parameters(id, 20, 3350, 1);
            set_pd_pps_parameters(id, 1, 5000, 11000, 5900, 1);
            set_pd_pps_parameters(id, 2, 5000, 21000, 3250, 1);
        }
        else
        {
            set_pd_standard_parameters(id, 20, 3350, 1);

            #if USER_2016
            set_pd_pps_parameters(id, 1, 3300, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 21000, 3000, 1);
            #else
            set_pd_pps_parameters(id, 1, 3300, 11000, 5900, 1);
            set_pd_pps_parameters(id, 2, 3300, 21000, 3250, 1);
            #endif

        }

        #if USER_2016
        set_ufcs_parameters(id, 0, 3400, 5500, 400, 3000, 1);
        #else
        set_ufcs_parameters(id, 0, 5000, 11000, 400, 3000, 1);
        #endif

        break;

    case 67:
        set_pd_standard_parameters(id, 5, 3000, 1);
        set_pd_standard_parameters(id, 9, 3000, 1);
        set_pd_standard_parameters(id, 12, 3000, 1);
        set_pd_standard_parameters(id, 15, 3000, 1);

        if (protocol.pd[id].out.xiaomi_verify)
        {
            set_pd_standard_parameters(id, 20, 3350, 1);
            set_pd_pps_parameters(id, 1, 5000, 11000, 6000, 1);
            set_pd_pps_parameters(id, 2, 5000, 21000, 3350, 1);
        }
        else
        {
            set_pd_standard_parameters(id, 20, 3350, 1);

            #if USER_2016
            set_pd_pps_parameters(id, 1, 3300, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 21000, 3000, 1);
            #else
            set_pd_pps_parameters(id, 1, 3300, 11000, 6000, 1);
            set_pd_pps_parameters(id, 2, 3300, 21000, 3350, 1);
            #endif

        }
        
        #if USER_2016
        set_ufcs_parameters(id, 0, 3400, 5500, 400, 3000, 1);
        #else
        set_ufcs_parameters(id, 0, 5000, 11000, 400, 3000, 1);
        #endif

        break;

    case 100:
        set_pd_standard_parameters(id, 5, 3000, 1);
        set_pd_standard_parameters(id, 9, 3000, 1);
        set_pd_standard_parameters(id, 12, 3000, 1);
        set_pd_standard_parameters(id, 15, 3000, 1);

        if (protocol.pd[id].out.xiaomi_verify)
        {
            set_pd_standard_parameters(id, 20, 5000, 1);
            set_pd_pps_parameters(id, 1, 5000, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 20000, 5000, 1);
        }
        else
        {
            set_pd_standard_parameters(id, 20, 5000, 1);

            #if USER_2016
            set_pd_pps_parameters(id, 1, 3300, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 21000, 3000, 1);
            #else
            set_pd_pps_parameters(id, 1, 5000, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 20000, 5000, 1);
            #endif

        }

        #if USER_2016
        set_ufcs_parameters(id, 0, 3400, 5500, 400, 3000, 1);
        #else
        set_ufcs_parameters(id, 0, 5000, 11000, 400, 3000, 1);
        #endif

        break;

    case 120:
        set_pd_standard_parameters(id, 5, 3000, 1);
        set_pd_standard_parameters(id, 9, 3000, 1);
        set_pd_standard_parameters(id, 12, 3000, 1);
        set_pd_standard_parameters(id, 15, 3000, 1);

        if (protocol.pd[id].out.xiaomi_verify)
        {
            set_pd_standard_parameters(id, 20, 5000, 1);
            set_pd_pps_parameters(id, 1, 5000, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 20000, 5000, 1);
        }
        else
        {
            set_pd_standard_parameters(id, 20, 5000, 1);

            #if USER_2016
            set_pd_pps_parameters(id, 1, 3300, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 21000, 3000, 1);
            #else
            set_pd_pps_parameters(id, 1, 5000, 11000, 3000, 1);
            set_pd_pps_parameters(id, 2, 5000, 20000, 5000, 1);
            #endif
        }
        
        #if USER_2016
        set_ufcs_parameters(id, 0, 3400, 5500, 400, 3000, 1);
        #else
        set_ufcs_parameters(id, 0, 5000, 11000, 400, 3000, 1);
        #endif

        break;

    default:
        break;
    }
    pd_api_src_pdo_init(id);
    PRINT_LINE((LOG_APP | INFO), "power_budget_Change: %d %d %d", id,sys_ctrt.bat_ntc_temp,power);
}

void set_fastcharge_protocol_enable(uint8_t id, FastChargeProtocol protocol, uint8_t enable)
{
    switch (protocol)
    {
    case PD:
        if (id < 2)
        {
            settings_in_ram.pd.ch[id].pd_en = enable;
        }
        break;
    case QC2:
        settings_in_ram.dpdm.ch[id].qc2_en = enable;
        break;
    case QC3:
        settings_in_ram.dpdm.ch[id].qc3_en = enable;
        break;
    case AFC:
        settings_in_ram.dpdm.ch[id].afc_en = enable;
        break;
    case FCP:
        settings_in_ram.dpdm.ch[id].fcp_en = enable;
        break;
    case SCP:
        settings_in_ram.dpdm.ch[id].scp_en = enable;
        break;
    case VOOC:
        settings_in_ram.dpdm.ch[id].vooc_en = enable;
        break;
    case UFCS:
        settings_in_ram.dpdm.ch[id].ufcs_en = enable;
        break;
    case APPLE:
        settings_in_ram.dpdm.ch[id].apple_en = enable;
        break;
    case XIAOMI:
        settings_in_ram.dpdm.ch[id].xiaomi_en = enable;
        break;
    case BC12:
        settings_in_ram.dpdm.ch[id].bc12_en = enable;
        break;
    case HVDCP:
        settings_in_ram.dpdm.ch[id].hvdcp_en = enable;
        break;
    default:
        break;
    }
}

void set_dpdm_feature_enable(uint8_t id, FeatureType feature, uint8_t enable)
{
    switch (feature)
    {
    case TYPEC:
        settings_in_ram.dpdm.ch[id].is_typec = enable;
        break;
    case AFC_12V:
        settings_in_ram.dpdm.ch[id].afc_12v_en = enable;
        break;
    case FCP_12V:
        settings_in_ram.dpdm.ch[id].fcp_12v_en = enable;
        break;
    default:
        break;
    }
}

void set_dpdm_parameters(uint8_t id, ParamType param_type, uint16_t value)
{
    switch (param_type)
    {
    case DEF_MODE:
        settings_in_ram.dpdm.ch[id].def_mode = value;
        break;
    case APPLE_SELECT:
        settings_in_ram.dpdm.ch[id].apple_select = value;
        break;
    case QC2_MAX_VOLT:
        settings_in_ram.dpdm.ch[id].qc2_max_volt = value;
        break;
    case SCP_MAX_VOLT:
        settings_in_ram.dpdm.ch[id].scp_max_volt = value;
        break;
    case DEF_5V_CURR:
        settings_in_ram.dpdm.ch[id].def_5v_curr = value / 50;
        break;
    case DPDM_MAX_CURR:
        settings_in_ram.dpdm.ch[id].dpdm_max_curr = value / 50;
        break;
    case QC3_MIN_VOLT:
        settings_in_ram.dpdm.ch[id].qc3_min_volt = value / 100;
        break;
    case QC3_MAX_VOLT:
        settings_in_ram.dpdm.ch[id].qc3_max_volt = value / 100;
        break;
    case DPDM_MAX_WATT:
        settings_in_ram.dpdm.ch[id].dpdm_max_watt = value;
        break;
    case QC3_MAX_WATT:
        settings_in_ram.dpdm.ch[id].qc3_max_watt = value;
        break;
    default:
        break;
    }
}

void set_qc2_current(uint8_t id, uint8_t voltage, uint16_t current_ma)
{
    uint8_t current_val = current_ma / 50;

    switch (voltage)
    {
    case 5:
        settings_in_ram.dpdm.ch[id].qc2_5v_curr = current_val;
        break;
    case 9:
        settings_in_ram.dpdm.ch[id].qc2_9v_curr = current_val;
        break;
    case 12:
        settings_in_ram.dpdm.ch[id].qc2_12v_curr = current_val;
        break;
    case 20:
        settings_in_ram.dpdm.ch[id].qc2_20v_curr = current_val;
        break;
    default:
        break;
    }
}

void set_dpdm_phy_path(uint8_t path_id, uint8_t enable)
{
    if (path_id == 1)
    {
        settings_in_ram.dpdm.comm.phy_path1 = enable;
    }
    else if (path_id == 2)
    {
        settings_in_ram.dpdm.comm.phy_path2 = enable;
    }
}

void set_pd_standard_parameters(uint8_t id, uint8_t voltage, uint16_t current_ma, uint8_t enable)
{
    
    if(id==2)
    {
        id = 1;
    }    
    
    if (id < 2)
    {
        uint8_t current_val = current_ma / 50;
        uint8_t remainder = current_ma % 50;
        uint8_t add_10ma = remainder / 10; // 将余数转换为10mA单位

        switch (voltage)
        {
        case 5:
            settings_in_ram.pd.ch[id].pdo_5v_curr = current_val;
            settings_in_ram.pd.ch[id].pdo_5v_curr_add_10ma = add_10ma;
            break;
        case 9:
            settings_in_ram.pd.ch[id].pdo_9v_en = enable;
            settings_in_ram.pd.ch[id].pdo_9v_curr = current_val;
            settings_in_ram.pd.ch[id].pdo_9v_curr_add_10ma = add_10ma;
            break;
        case 12:
            settings_in_ram.pd.ch[id].pdo_12v_en = enable;
            settings_in_ram.pd.ch[id].pdo_12v_curr = current_val;
            settings_in_ram.pd.ch[id].pdo_12v_curr_add_10ma = add_10ma;
            break;
        case 15:
            settings_in_ram.pd.ch[id].pdo_15v_en = enable;
            settings_in_ram.pd.ch[id].pdo_15v_curr = current_val;
            settings_in_ram.pd.ch[id].pdo_15v_curr_add_10ma = add_10ma;
            break;
        case 20:
            settings_in_ram.pd.ch[id].pdo_20v_en = enable;
            settings_in_ram.pd.ch[id].pdo_20v_curr = current_val;
            settings_in_ram.pd.ch[id].pdo_20v_curr_add_10ma = add_10ma;
            break;
        case 28:
            settings_in_ram.pd.ch[id].pdo_28v_en = enable;
            settings_in_ram.pd.ch[id].pdo_28v_curr = current_val;
            // 28V没有add_10ma字段，无需处理
            break;
        default:
            break;
        }
    }
}

void set_pd_pps_parameters(
    uint8_t id,
    uint8_t pps_id,
    uint16_t min_voltage_mv,
    uint16_t max_voltage_mv,
    uint16_t current_ma,
    uint8_t enable)
{

    if(id==2)
    {
        id = 1;
    } 
    
    if (id < 2)
    {
        uint16_t min_volt_val = min_voltage_mv / 100;
        uint16_t max_volt_val = max_voltage_mv / 100;
        uint8_t current_val = current_ma / 50;

        switch (pps_id)
        {
        case 1:
            settings_in_ram.pd.ch[id].pps1_en = enable;
            settings_in_ram.pd.ch[id].pps1_volt_min = min_volt_val;
            settings_in_ram.pd.ch[id].pps1_volt_max = max_volt_val;
            settings_in_ram.pd.ch[id].pps1_curr = current_val;
            break;
        case 2:
            settings_in_ram.pd.ch[id].pps2_en = enable;
            settings_in_ram.pd.ch[id].pps2_volt_min = min_volt_val;
            settings_in_ram.pd.ch[id].pps2_volt_max = max_volt_val;
            settings_in_ram.pd.ch[id].pps2_curr = current_val;
            break;
        case 3:
            settings_in_ram.pd.ch[id].pps3_en = enable;
            settings_in_ram.pd.ch[id].pps3_volt_min = min_volt_val;
            settings_in_ram.pd.ch[id].pps3_volt_max = max_volt_val;
            settings_in_ram.pd.ch[id].pps3_curr = current_val;
            break;
        default:
            break;
        }
    }
}

void set_ufcs_parameters(
    uint8_t id,
    uint8_t pdo_id,
    uint16_t min_voltage_mv,
    uint16_t max_voltage_mv,
    uint16_t min_current_ma,
    uint16_t max_current_ma,
    uint8_t enable)
{
    uint16_t min_volt_val = min_voltage_mv / 100;
    uint16_t max_volt_val = max_voltage_mv / 100;
    uint8_t min_current_val = min_current_ma / 50;
    uint8_t max_current_val = max_current_ma / 50;

    switch (pdo_id)
    {
    case 0:
        settings_in_ram.ufcs.ch[id].pdo0_en = enable;
        settings_in_ram.ufcs.ch[id].pdo[0].min_volt = min_volt_val;
        settings_in_ram.ufcs.ch[id].pdo[0].max_volt = max_volt_val;
        settings_in_ram.ufcs.ch[id].pdo[0].min_curr = min_current_val;
        settings_in_ram.ufcs.ch[id].pdo[0].max_curr = max_current_val;
        break;
    case 1:
        settings_in_ram.ufcs.ch[id].pdo1_en = enable;
        settings_in_ram.ufcs.ch[id].pdo[1].min_volt = min_volt_val;
        settings_in_ram.ufcs.ch[id].pdo[1].max_volt = max_volt_val;
        settings_in_ram.ufcs.ch[id].pdo[1].min_curr = min_current_val;
        settings_in_ram.ufcs.ch[id].pdo[1].max_curr = max_current_val;
        break;
    case 2:
        settings_in_ram.ufcs.ch[id].pdo2_en = enable;
        settings_in_ram.ufcs.ch[id].pdo[2].min_volt = min_volt_val;
        settings_in_ram.ufcs.ch[id].pdo[2].max_volt = max_volt_val;
        settings_in_ram.ufcs.ch[id].pdo[2].min_curr = min_current_val;
        settings_in_ram.ufcs.ch[id].pdo[2].max_curr = max_current_val;
        break;
    default:
        break;
    }
}

void set_pd_avs_parameters(
    uint8_t id,
    uint8_t avs_id,
    uint16_t vol_5_15_cur,
    uint16_t vol_15_20_cur,
    uint8_t enable)
{
    settings_in_ram.pd.ch[id].pps3_en = 0;
    if (id < 2)
    {
        uint16_t cur_5_15 = vol_5_15_cur / 100;
        uint16_t cur_15_20 = vol_15_20_cur / 100;

        switch (avs_id)
        {
        case 1:
            settings_in_ram.pd.ch[id].spr_avs1_en = enable;
            settings_in_ram.pd.ch[id].pps1_volt_max = cur_5_15;
            settings_in_ram.pd.ch[id].pps1_volt_min = cur_15_20;
            break;
        case 2:
            settings_in_ram.pd.ch[id].spr_avs2_en = enable;
            settings_in_ram.pd.ch[id].pps2_volt_max = cur_5_15;
            settings_in_ram.pd.ch[id].pps2_volt_min = cur_15_20;
            break;
        case 3:
            settings_in_ram.pd.ch[id].spr_avs3_en = enable;
            settings_in_ram.pd.ch[id].pps3_volt_max = cur_5_15;
            settings_in_ram.pd.ch[id].pps3_volt_min = cur_15_20;
            break;
        default:
            break;
        }
    }    
}
