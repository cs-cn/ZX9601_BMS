
#include "all.h"
#include "stddef.h"

#if PB621_2016_2C2A_30W

#define SETTINGS_CRC_POLY           0x31
#define SETTINGS_CRC_INIT           0x00


SETTINGS settings_in_ram = {0};

#if defined(__CC_ARM)
const SETTINGS_IN_FLASH settings_in_rom __attribute__((at(0x0100))) = {
#elif defined(__GNUC__)
const SETTINGS_IN_FLASH settings_in_rom __attribute__((section(".settings"))) = {
#else
const SETTINGS_IN_FLASH settings_in_rom = {
#endif
.settings = {
    .config_header = {
        .header        = 0xaa,
        .setting_crc8  = 0xaa,
        .setting_size  = 0x81F,//(sizeof(SETTINGS_IN_FLASH) - sizeof(SETTINGS_HEADER)),
        .chip_id       = 0x2016,
        .cust_id       = 0,
    },

    .trim_info = {
        .info = {
            0x00 * 2, 4, // Imon offset Vref=2.253V
            0x0E * 2, 4, // Imon offset Vref=2.253V
            0x0F * 2, 4  // Imon offset Vref=1.024V
        },
    },

    .hardware = {
        .factor_type = {FACTOR_TYPE_NONE, FACTOR_TYPE_NONE, FACTOR_TYPE_NONE, FACTOR_TYPE_NONE,
                        FACTOR_TYPE_NONE, FACTOR_TYPE_NONE, FACTOR_TYPE_NONE, FACTOR_TYPE_NONE},
        .port_type = {PORT_TYPE_TYPEC, PORT_TYPE_TYPEC, PORT_TYPE_USBA, PORT_TYPE_USBA},
        .port_power = {0, 0, 0, 0},
#if ENABLE_8570_BMS || ENABLE_8580_BMS
        .power_type = {POWER_TYPE_IICM0, POWER_TYPE_IICM1, POWER_TYPE_NONE, POWER_TYPE_NONE},
        .iicm_chip = {IICM_CHIP_SC2016, IICM_CHIP_SC2016, IICM_CHIP_NONE, IICM_CHIP_NONE},
#else
        .power_type = {POWER_TYPE_IICM0, POWER_TYPE_NONE, POWER_TYPE_NONE, POWER_TYPE_NONE},
        .iicm_chip = {IICM_CHIP_SC2016, IICM_CHIP_NONE, IICM_CHIP_NONE, IICM_CHIP_NONE},
#endif  
        .port_ibus_res = {26, 25, 42, 193}, //初版
    },

    .ctrl[0] = {
        .port_role = PORT_DRP,
    },
    .ctrl[1] = {
        .port_role = PORT_DRP,
    },
    .ctrl[2] = {
        .port_role = PORT_SOURCE,
    },
    .ctrl[3] = {
        .port_role = PORT_SOURCE,
    },

    .typec = {
        .comm = {
            .unattached_src_time = 10,
            .unattached_snk_time = 60,
            .cc_debounce_time = 110,
        },
        .ch[0] = {
            .rp = 2,
            .emarker_en = 1,
            .dead_battery_charge_en = 1,
            .try_source_time = 100,
            .try_sourced_time = 0,
            .try_source2_time = 0,
            .try_sink_time = 0,
        },
        .ch[1] = {
            .rp = 2,
            .emarker_en = 1,
            .dead_battery_charge_en = 1,
            .try_source_time = 100,
            .try_sourced_time = 0,
            .try_source2_time = 0,
            .try_sink_time = 0,
        },
#if defined(SC2006)
        .ch[2] = {
            .rp = 2,
            .emarker_en = 1,
            .dead_battery_charge_en = 1,
            .try_source_time = 100,
            .try_sourced_time = 0,
            .try_source2_time = 0,
            .try_sink_time = 0,
        },
#endif
    },

    .pd = {
        .comm = {
            .sink_comm_en = 0,
            .source_comm_en = 0,
            .phy_path = 0,

            .vid = {0x1c, 0x31, 0x00, 0x00},
            .xid = {0x00, 0x00, 0x00, 0x00},
            .pid = {0x16, 0x20},
            .bcd = {0x00, 0x00},

            .pps_ps_ready_curr = 4,
            .pps_ps_ready_offset_ratio = 0,
            .ps_ready_offset_volt = 0,
            .fix_ps_ready_time = 10,
            .pps_ps_ready_time = 5,
            .pps_req_timeout = 0,
            .src_cap_timeout = 0,
            .first_pd_message_delay = 0,

            .pps_error_time      = 9,
            .pps_error_count     = 3,
            .send_pr_swap_time = 100,
        },
        .ch[0] = {
            .pdo_9v_en = 1,
            .pdo_12v_en = 1,
            .pdo_15v_en = 1,
            .pdo_20v_en = 1,
            .pps1_en = 1,
            .pps2_en = 1,
            .pps3_en = 0,
            .pd_en = 1,

            .pdo_28v_en = 0,
            .pdo_36v_en = 0,
            .pdo_48v_en  = 0,
            .epr_avs1_en  = 0,
            .epr_avs2_en  = 0,
            .epr_avs3_en  = 0,

            .pdo0 = {0x00, 0x00, 0x00, 0x20},
            .pdo_5v_curr = 3000/50,
            .pdo_9v_curr = 3000/50,                                                                                                                                                                                                                                                                                                                                                    
            .pdo_12v_curr = 3000/50,
            .pdo_15v_curr = 3000/50,
            .pdo_20v_curr = 2250/50,
            .pdo_5v_curr_add_10ma = 0,
            .pdo_9v_curr_add_10ma = 0,
            .pdo_12v_curr_add_10ma = 0,
            .pdo_15v_curr_add_10ma = 0,
            .pdo_20v_curr_add_10ma = 0,
            .pps1_volt_max = 11000/100,
            .pps1_volt_min = 3300/100,
            .pps1_curr = 3000/50,
			.pps1_power_limited_watt = 0,
            .pps2_volt_max = 21000/100,
            .pps2_volt_min = 5000/100,
            .pps2_curr = 2250/50,
			.pps2_power_limited_watt = 0,
            .pps3_volt_max = 21000/100,
            .pps3_volt_min = 5000/100,
            .pps3_curr = 3000/50,
			.pps3_power_limited_watt = 0,
            .pdo_28v_curr = 5000/50,
            .epr_avs1_volt_max = 28000/200,
            .epr_avs1_volt_min = 15000/200,
            .epr_avs1_watt = 140,
            .pdo_ilimit_no_emarker = 3000/50,

            .pps_disable_flag = 0,
            .pps_disable_count = 0,
            .pps_disable_time = 5,
            .reported_pdp = 140,

        },
        .ch[1] = {
            .pdo_9v_en = 1,
            .pdo_12v_en = 1,
            .pdo_15v_en = 1,
            .pdo_20v_en = 1,
            .pps1_en = 1,
            .pps2_en = 1,
            .pps3_en = 0,
            .pd_en = 1,

            .pdo_28v_en = 0,
            .pdo_36v_en = 0,
            .pdo_48v_en  = 0,
            .epr_avs1_en  = 0,
            .epr_avs2_en  = 0,
            .epr_avs3_en  = 0,

            .pdo0 = {0x00, 0x00, 0x00, 0x20},
            .pdo_5v_curr = 3000/50,
            .pdo_9v_curr = 3000/50,
            .pdo_12v_curr = 3000/50,
            .pdo_15v_curr = 3000/50,
            .pdo_20v_curr = 2250/50,
            .pdo_5v_curr_add_10ma = 0,
            .pdo_9v_curr_add_10ma = 0,
            .pdo_12v_curr_add_10ma = 0,
            .pdo_15v_curr_add_10ma = 0,
            .pdo_20v_curr_add_10ma = 0,
            .pps1_volt_max = 11000/100,
            .pps1_volt_min = 3300/100,
            .pps1_curr = 3000/50,
            .pps1_power_limited_watt = 0,
            .pps2_volt_max = 21000/100,
            .pps2_volt_min = 5000/100,
            .pps2_curr = 2250/50,
            .pps2_power_limited_watt = 0,
            .pdo_28v_curr = 5000/50,
            .epr_avs1_volt_max = 28000/200,
            .epr_avs1_volt_min = 15000/200,
            .epr_avs1_watt = 140,
            .pdo_ilimit_no_emarker = 3000/50,
            
            .pps_disable_flag = 0,
            .pps_disable_count = 0,
            .pps_disable_time = 5,
            .reported_pdp = 140,
        },
    },
    .dpdm = {
        .comm = {
            .phy_path1 = 0,
            .phy_path2 = 0,
        },
        .ch[0] = {
            .qc2_en = 1,
            .qc3_en = 1,
            .afc_en = 1,
            .fcp_en = 1,
            .scp_en = 1,
            .vooc_en = 0,
            .ufcs_en = 1,
            .apple_en = 1,

            .xiaomi_en = 0,
            .is_typec = 1,
            .bc12_en = 1,
            .hvdcp_en = 1,
            .def_mode = 3,
            .apple_select = 2,

            .qc2_max_volt = 2,
            .afc_12v_en = 1,
            .fcp_12v_en = 1,
            .scp_max_volt = 2,

            .def_5v_curr = 3000/50,
            .dpdm_max_curr = 3000/50,
            .qc3_min_volt = 36,
            .qc3_max_volt = 90,
            .dpdm_max_watt = 18,
            .qc2_5v_curr = 0,
            .qc2_9v_curr = 0,
            .qc2_12v_curr = 0,
            .qc2_20v_curr = 0,
            .qc3_max_watt = 0,
        },
        .ch[1] = {
            .qc2_en = 1,
            .qc3_en = 1,
            .afc_en = 1,
            .fcp_en = 1,
            .scp_en = 1,
            .vooc_en = 0,
            .ufcs_en = 1,
            .apple_en = 1,

            .xiaomi_en = 0,
            .is_typec = 1,
            .bc12_en = 1,
            .hvdcp_en = 1,
            .def_mode = 3,
            .apple_select  = 2,

            .qc2_max_volt = 2,
            .afc_12v_en = 1,
            .fcp_12v_en = 1,
            .scp_max_volt = 2,

            .def_5v_curr = 3000/50,
            .dpdm_max_curr = 3000/50,
            .qc3_min_volt = 36,
            .qc3_max_volt = 90,
            .dpdm_max_watt = 18,
            .qc2_5v_curr = 0,
            .qc2_9v_curr = 0,
            .qc2_12v_curr = 0,
            .qc2_20v_curr = 0,
            .qc3_max_watt = 0,
        },
        .ch[2] = {
            .qc2_en = 1,
            .qc3_en = 1,
            .afc_en = 1,
            .fcp_en = 1,
            .scp_en = 1,
            .vooc_en = 0,
            .ufcs_en = 1,
            .apple_en = 1,

            .xiaomi_en = 0,
            .is_typec = 0,
            .bc12_en = 1,
            .hvdcp_en = 1,
            .def_mode = 3,
            .apple_select = 2,

            .qc2_max_volt = 2,
            .afc_12v_en = 1,
            .fcp_12v_en = 1,
            .scp_max_volt = 2,

            .def_5v_curr = 3000/50,
            .dpdm_max_curr = 3000/50,
            .qc3_min_volt = 36,
            .qc3_max_volt = 120,
            .dpdm_max_watt = 18,
            .qc2_5v_curr = 0,
            .qc2_9v_curr = 0,
            .qc2_12v_curr = 0,
            .qc2_20v_curr = 0,
            .qc3_max_watt = 0,
        },
        #if defined(SC2016)
        .ch[3] = {
            .qc2_en = 1,
            .qc3_en = 1,
            .afc_en = 1,
            .fcp_en = 1,
            .scp_en = 1,
            .vooc_en = 0,
            .ufcs_en = 1,
            .apple_en = 1,

            .xiaomi_en = 0,
            .is_typec = 0,
            .bc12_en = 1,
            .hvdcp_en = 1,
            .def_mode = 3,
            .apple_select = 2,

            .qc2_max_volt = 2,
            .afc_12v_en = 1,
            .fcp_12v_en = 1,
            .scp_max_volt = 2,

            .def_5v_curr = 3000/50,
            .dpdm_max_curr = 3000/50,
            .qc3_min_volt = 36,
            .qc3_max_volt = 120,
            .dpdm_max_watt = 18,
            .qc2_5v_curr = 0,
            .qc2_9v_curr = 0,
            .qc2_12v_curr = 0,
            .qc2_20v_curr = 0,
            .qc3_max_watt = 0,
        },
        #endif
    },

    .afcp = {
        // .comm = {
        //     // .reserved = 0,
        // },
        .ch[0] = {
            .afc_data = {0},
            .fcp_data = {0},
            .scp_data = {0},
        },
        .ch[1] = {
            .afc_data = {0},
            .fcp_data = {0},
            .scp_data = {0},
        },
    },

    .ufcs = {
        // .comm = {
        //     // .reserved = 0,
        // },
        .ch[0] = {
            .pdo0_en = 1,
            .pdo1_en = 1,
            .pdo2_en = 0,
            .ntc_en = 1,

            .step_volt = 1,
            .step_curr = 4,

            .pdo[0] = {.min_volt = 3400/100 , .max_volt = 5500/100 , .min_curr = 400/50   , .max_curr = 3000/50  },
            .pdo[1] = {.min_volt = 5500/100, .max_volt = 11000/100, .min_curr = 400/50   , .max_curr = 3000/50  },
            .pdo[2] = {.min_volt = 11000/100, .max_volt = 21000/100, .min_curr = 400/50   , .max_curr = 3000/50  },
        },
        .ch[1] = {
            .pdo0_en = 1,
            .pdo1_en = 1,
            .pdo2_en = 0,
            .ntc_en = 1,

            .step_volt = 1,
            .step_curr = 4,

            .pdo[0] = {.min_volt = 3400/100 , .max_volt = 5500/100 , .min_curr = 400/50   , .max_curr = 3000/50  },
            .pdo[1] = {.min_volt = 5500/100, .max_volt = 11000/100, .min_curr = 400/50   , .max_curr = 3000/50  },
            .pdo[2] = {.min_volt = 11000/100, .max_volt = 21000/100, .min_curr = 400/50   , .max_curr = 3000/50  },
        },
    },

    .vooc = {
        .comm = {
            .rx_clk_pos_th = 15,
            .phy_timer = { 10,   // unit: 50us
                           10,   // unit: 50us
                           20,   // unit: 50us
                           30,   // unit: 50us
                           5,    // unit: 10us
                           10,   // unit: 50us
                           5},   // unit: 1ms
            .msg_delay = { 46,   //CMD_1  // 30ms
                           36,   //CMD_2  // first 30/60ms, other 20ms
                           46,   //CMD_3  // first 30ms, other 30ms
                           46,   //CMD_4  // first 30ms, other 30ms
                           26,   //CMD_5  // first 30ms, other 10ms
                           46,   //CMD_6  // first 30ms, other 30ms
                           46,   //CMD_7  // unused
                           46,   //CMD_8  // unused
                           26,   //CMD_9  // first 10ms, other 10ms
                           46,   //CMD_A  // first 30ms, other 30ms
                           46,   //CMD_B  // unused
                           26,   //CMD_C  // first 30ms, other 10ms
                           36},  //CMD_D  // first 30ms, other 20ms
        },
        .ch[0] = {
            .cable_type = 1,
            .cable_a_mask = 0,
            .cable_c_mask = 1,
            .id_pin_index = 0,
            .power_type = 4,

            .max_power = 65,
            .adaptor_id = 0x14,
            .res_sign = 0,
            .res_comp = 0,
        },
        .ch[1] = {
            .cable_type = 1,
            .cable_a_mask = 0,
            .cable_c_mask = 1,
            .id_pin_index = 0,
            .power_type = 4,

            .max_power = 65,
            .adaptor_id = 0x14,
            .res_sign = 0,
            .res_comp = 0,
        },
    },

    .charge[0] = {
        .handshake_priority = {PORT_TYEPC_SINK_PROTOCOL_SEL_PD,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_QC20,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                            },

        .input_watt_pd    = 45,
        .input_volt_pd    = 20000/100,
        .input_watt_dpdm  = 18,
        .input_volt_dpdm  = 12000/100,
        .input_watt_pps   = 30,
        .input_volt_pps   = 8000/100,
        .input_watt_dc     = 10,
        .input_volt_dc     = 5000/100,
        .non_standard_en  = 0,
        .acdc_fb_sel = 0,
        .input_watt_ufcs  = 30,
        .input_volt_ufcs  = 10000/100,
    },
    .charge[1] = {
        .handshake_priority = {PORT_TYEPC_SINK_PROTOCOL_SEL_PD,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_QC20,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                            },

        .input_watt_pd    = 45,
        .input_volt_pd    = 20000/100,
        .input_watt_dpdm  = 18,
        .input_volt_dpdm  = 12000/100,
        .input_watt_pps   = 30,
        .input_volt_pps   = 8000/100,
        .input_watt_dc     = 10,
        .input_volt_dc     = 5000/100,
        .non_standard_en  = 0,
        .acdc_fb_sel = 0,
        .input_watt_ufcs  = 30,
        .input_volt_ufcs  = 10000/100,
    },
    .charge[2] = {
        .handshake_priority = {PORT_TYEPC_SINK_PROTOCOL_SEL_PD,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_QC20,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                               PORT_TYEPC_SINK_PROTOCOL_SEL_NONE,
                            },

        .input_watt_pd    = 45,
        .input_volt_pd    = 9000/100,
        .input_watt_dpdm  = 18,
        .input_volt_dpdm  = 9000/100,
        .input_watt_pps   = 30,
        .input_volt_pps   = 8000/100,
        .input_watt_dc     = 10,
        .input_volt_dc     = 5000/100,
        .non_standard_en  = 0,
        .acdc_fb_sel = 0,
        .input_watt_ufcs  = 30,
        .input_volt_ufcs  = 10000/100,
    },

    
    .iicm[0] = {
        //SC2017
        .pin = 4,
        .addr = 0x74,
        .reg = {{0x00, 0x00}, {0x01, 0x05}, {0x02, 0x03}, {0x03, 0x00}, {0x04, 0x7F}, {0x05, 0xF0}, {0x10, 0x07}, {0x11, 0x64},
                {0x12, 0x00}, {0x15, 0xFF}, {0x16, 0x03}, {0x19, 0x50}, {0x1A, 0x00}, {0x1D, 0x00}, {0xFF, 0x00}, {0xFF, 0x00}},                
        .vbus_fb_sel = 0,
        .ce_pin = 20,
        .pstop_pin = 20,
        .vbus_fb_para = 0,
    },
#if ENABLE_8570_BMS || ENABLE_8580_BMS
    .iicm[1] = {
        .pin = 2,
        .addr = BMS_ADDR,
        .reg = {{0x00, 0x00}, {0x01, 0x04}, {0x02, 0x03}, {0x03, 0x00}, {0x04, 0x7F}, {0x05, 0xF0}, {0x10, 0x07}, {0x11, 0x64}, 
                {0x12, 0x00}, {0x15, 0xFF}, {0x16, 0x03}, {0x19, 0x50}, {0x1A, 0x00}, {0x1D, 0x00}, {0xFF, 0x00}, {0xFF, 0x00}},                
        .vbus_fb_sel = 0,
        .ce_pin = 20,
        .pstop_pin = 20,
        .vbus_fb_para = 0,
    },
#endif

    
},
    .port[0] = {
        .usually_open = 0,
        .single_mos = 1,

        .key_type_power_off = KEY_LONG,
        .key_type_power_on = KEY_1P,

        .usba_work_watt = 200,
        .usba_not_work_watt = 100,
        .insert_vbus_high = 0,
        .insert_vbus_low = 20,
        .insert_dpdm_high = 1,
        .insert_dpdm_low = 0,
        .light_load_curr = 50,
        .light_load_time = 10000/1000,
        .keep_steady_time = 15,

        .hiccup_delay_time      = 10,
        .change_pdo_error_det_time    = 60,

    },
    .port[1] = {
        .usually_open = 0,
        .single_mos = 1,

        .key_type_power_off = KEY_LONG,
        .key_type_power_on = KEY_1P,

        .usba_work_watt = 200,
        .usba_not_work_watt = 100,
        .insert_vbus_high = 0,
        .insert_vbus_low = 20,
        .insert_dpdm_high = 1,
        .insert_dpdm_low = 0,
        .light_load_curr = 50,
        .light_load_time = 10000/1000,
        .keep_steady_time = 15,

        .hiccup_delay_time      = 10,
        .change_pdo_error_det_time    = 60,

    },
    .port[2] = {
        .usually_open = 0,
        .single_mos = 1,

        .key_type_power_off = KEY_LONG,
        .key_type_power_on = KEY_NO,

        .usba_work_watt = 200,
        .usba_not_work_watt = 100,
        .insert_vbus_high = 25,
        .insert_vbus_low = 20,
        .insert_dpdm_high = 1,
        .insert_dpdm_low = 0,
        .light_load_curr = 50,
        .light_load_time = 10000/1000,
        .keep_steady_time = 15,

        .hiccup_delay_time      = 10,
        .change_pdo_error_det_time    = 60,

    },
    .port[3] = {
        .usually_open = 0,
        .single_mos = 1,

        .key_type_power_off = KEY_LONG,
        .key_type_power_on = KEY_NO,

        .usba_work_watt = 200,
        .usba_not_work_watt = 100,
        .insert_vbus_high = 25,
        .insert_vbus_low = 20,
        .insert_dpdm_high = 1,
        .insert_dpdm_low = 0,
        .light_load_curr = 50,
        .light_load_time = 10000/1000,
        .keep_steady_time = 15,

        .hiccup_delay_time      = 10,
        .change_pdo_error_det_time    = 60,

    },
    .power[0] = {
        .volt_offset_common_5v  = 15,
        .volt_offset_common_9v  = 15,
        .volt_offset_common_12v = 15,
        .volt_offset_common_15v = 15,
        .volt_offset_common_20v = 15,

        .volt_offset_qc3    = 0,
        .volt_step_val = 0,

        .min_curr_limit     = 50,
        .curr_offset_common = 30,
        .curr_offset_pps = 0,
        .curr_offset_qc3 = 30,
        .curr_offset_scp  = 0,
        .curr_offset_ufcs = 0,

        .cable_curr_add_volt_max_volt = 150,
        .cable_curr_add_volt_step_volt = 50,
        .cable_curr_add_volt_step_curr = 8,
        .cable_curr_add_volt_en_5v  = 1,
        .cable_curr_add_volt_en_9v  = 0,
        .cable_curr_add_volt_en_12v = 0,
        .cable_curr_add_volt_en_15v = 0,
        .cable_curr_add_volt_en_20v = 0,

        .gate_turn_on_curr = 5000/50,
        .drive_share_curr = 4000/50,

        .volt_offset_spr_avs = 0,
        .curr_offset_spr_avs = 20,

    },

    .power[1] = {
        .volt_offset_common_5v  = 15,
        .volt_offset_common_9v  = 15,
        .volt_offset_common_12v = 15,
        .volt_offset_common_15v = 15,
        .volt_offset_common_20v = 15,

        .volt_offset_qc3    = 0,
        .volt_step_val = 0,

        .min_curr_limit     = 50,
        .curr_offset_common = 30,
        .curr_offset_pps = 0,
        .curr_offset_qc3 = 30,
        .curr_offset_scp  = 0,
        .curr_offset_ufcs = 0,

        .cable_curr_add_volt_max_volt = 150,
        .cable_curr_add_volt_step_volt = 50,
        .cable_curr_add_volt_step_curr = 8,
        .cable_curr_add_volt_en_5v  = 1,
        .cable_curr_add_volt_en_9v  = 0,
        .cable_curr_add_volt_en_12v = 0,
        .cable_curr_add_volt_en_15v = 0,
        .cable_curr_add_volt_en_20v = 0,

        .gate_turn_on_curr = 5000/50,
        .drive_share_curr = 4000/50,

        .volt_offset_spr_avs = 0,
        .curr_offset_spr_avs = 20,

    },
    .power[2] = {
        .volt_offset_common_5v  = 15,
        .volt_offset_common_9v  = 15,
        .volt_offset_common_12v = 15,
        .volt_offset_common_15v = 15,
        .volt_offset_common_20v = 15,

        .volt_offset_qc3    = 0,
        .volt_step_val = 0,

        .min_curr_limit     = 50,
        .curr_offset_common = 30,
        .curr_offset_pps = 0,
        .curr_offset_qc3 = 30,
        .curr_offset_scp  = 0,
        .curr_offset_ufcs = 0,

        .cable_curr_add_volt_max_volt = 150,
        .cable_curr_add_volt_step_volt = 50,
        .cable_curr_add_volt_step_curr = 8,
        .cable_curr_add_volt_en_5v  = 1,
        .cable_curr_add_volt_en_9v  = 0,
        .cable_curr_add_volt_en_12v = 0,
        .cable_curr_add_volt_en_15v = 0,
        .cable_curr_add_volt_en_20v = 0,

        .gate_turn_on_curr = 5000/50,
        .drive_share_curr = 4000/50,

        .volt_offset_spr_avs = 0,
        .curr_offset_spr_avs = 20,

    },
    .power[3] = {
        .volt_offset_common_5v  = 15,
        .volt_offset_common_9v  = 15,
        .volt_offset_common_12v = 15,
        .volt_offset_common_15v = 15,
        .volt_offset_common_20v = 15,
        .volt_offset_qc3    = 0,

        .volt_step_val = 0,

        .min_curr_limit     = 50,
        .curr_offset_common = 30,
        .curr_offset_pps = 0,
        .curr_offset_qc3 = 30,
        .curr_offset_scp  = 0,
        .curr_offset_ufcs = 0,

        .cable_curr_add_volt_max_volt = 150,
        .cable_curr_add_volt_step_volt = 50,
        .cable_curr_add_volt_step_curr = 8,
        .cable_curr_add_volt_en_5v  = 1,
        .cable_curr_add_volt_en_9v  = 0,
        .cable_curr_add_volt_en_12v = 0,
        .cable_curr_add_volt_en_15v = 0,
        .cable_curr_add_volt_en_20v = 0,

        .gate_turn_on_curr = 5000/50,
        .drive_share_curr = 4000/50,

        .volt_offset_spr_avs = 0,
        .curr_offset_spr_avs = 20,

    },
    .protect[0] = {
        .min_uvp_val   = 30,
        .min_uvp_time  = 100,
        .max_ovp_val   = 150,
        .max_ovp_time  = 100,
        .max_ocp_val   = 140,
        .max_ocp_time  = 100,
        .uvp_offset = 20,
        .uvp_ratio = 110,
        .uvp_time = 100,
        .ovp_offset = 30,
        .ovp_ratio = 128,
        .ovp_time = 100,
        .ocp_offset = 10,
        .ocp_ratio = 128,
        .ocp_time = 200,

        .hardware_ocp_en     = 1,
        .hardware_uvp_en     = 1,
        .hardware_ovp_en     = ENABLE,
        .hardware_scp_en     = ENABLE,
        .hardware_dpdmovp_en     = 1,
        .hardware_ccovp_en     = 1,

        .hardware_ocp_para  = 0,
        .hardware_uvp_para  = 0,
        .hardware_ovp_para  = OVP_TH_24V,
        .hardware_scp_para  = SCP_TH_200mV,

        .hicup_count   = 0,//5
    },
    .protect[1] = {
        .min_uvp_val   = 30,
        .min_uvp_time  = 100,
        .max_ovp_val   = 150,
        .max_ovp_time  = 100,
        .max_ocp_val   = 140,
        .max_ocp_time  = 100,
        .uvp_offset = 20,
        .uvp_ratio = 110,
        .uvp_time = 100,
        .ovp_offset = 30,
        .ovp_ratio = 128,
        .ovp_time = 100,
        .ocp_offset = 10,
        .ocp_ratio = 128,
        .ocp_time = 200,

        .hardware_ocp_en     = 1,
        .hardware_uvp_en     = 1,
        .hardware_ovp_en     = ENABLE,
        .hardware_scp_en     = ENABLE,
        .hardware_dpdmovp_en     = 1,
        .hardware_ccovp_en     = 1,

        .hardware_ocp_para  = 0,
        .hardware_uvp_para  = 0,
        .hardware_ovp_para  = OVP_TH_24V,
        .hardware_scp_para  = SCP_TH_200mV,

        .hicup_count   = 0,//5
    },
    .protect[2] = {
        .min_uvp_val   = 30,
        .min_uvp_time  = 100,
        .max_ovp_val   = 150,
        .max_ovp_time  = 100,
        .max_ocp_val   = 140,
        .max_ocp_time  = 100,
        .uvp_offset = 20,
        .uvp_ratio = 110,
        .uvp_time = 100,
        .ovp_offset = 30,
        .ovp_ratio = 128,
        .ovp_time = 100,
        .ocp_offset = 10,
        .ocp_ratio = 128,
        .ocp_time = 200,

        .hardware_ocp_en     = 1,
        .hardware_uvp_en     = 1,
        .hardware_ovp_en     = ENABLE,
        .hardware_scp_en     = ENABLE,
        .hardware_dpdmovp_en     = 1,
        .hardware_ccovp_en     = 1,

        .hardware_ocp_para  = 0,
        .hardware_uvp_para  = 0,
        .hardware_ovp_para  = OVP_TH_24V,
        .hardware_scp_para  = SCP_TH_200mV,

        .hicup_count   = 0,
    },
    .protect[3] = {
        .min_uvp_val   = 30,
        .min_uvp_time  = 100,
        .max_ovp_val   = 150,
        .max_ovp_time  = 100,
        .max_ocp_val   = 140,
        .max_ocp_time  = 100,
        .uvp_offset = 20,
        .uvp_ratio = 110,
        .uvp_time = 100,
        .ovp_offset = 30,
        .ovp_ratio = 128,
        .ovp_time = 100,
        .ocp_offset = 10,
        .ocp_ratio = 128,
        .ocp_time = 200,

        .hardware_ocp_en     = 1,
        .hardware_uvp_en     = 1,
        .hardware_ovp_en     = ENABLE,
        .hardware_scp_en     = ENABLE,
        .hardware_dpdmovp_en     = 1,
        .hardware_ccovp_en     = 1,

        .hardware_ocp_para  = 0,
        .hardware_uvp_para  = 0,
        .hardware_ovp_para  = OVP_TH_24V,
        .hardware_scp_para  = SCP_TH_200mV,

        .hicup_count   = 0,
    },

    
    .iics = {
        .pin = 1,
        .addr = 0x42,
    },
    .common = {
        .input_curr_step_val  = 100,
        .input_curr_step_time = 100,
        .charge_unknown_curr      = 3000/50,
        .charge_sdp_curr         = 500/50,
        .charge_cdp_curr         = 1500/50,
        .charge_dcp_curr         = 2000/50,
        .charge_float_curr       = 1000/50,
        .charge_apple_1A0_curr   = 1000/50,
        .charge_apple_2A1_curr   = 2100/50,
        .charge_apple_2A4_curr   = 2400/50,
        .charge_apple_3A0_curr   = 3000/50,
        .self_plug_timeout1       = 300/4,
        .self_plug_timeout2       = 300/4,
        .self_plug_timeout3       = 300/4,
        .fb_default_volt = {0/100, 0/100},
        .fb_step_mv      = {200, 200},
        .fb_step_time    = {0, 0},
        .fb_dcdc_en      = {0, 0},
        .program_timeout  = 5000>>7,
        .program_key_type = {KEY_5P, KEY_LONG, KEY_NONE},
        .protocol_only_en = 0,
        .sleep_typec_rp_90ua = 0,
        .adc_duty_time = 1,
    },



    .key = {
        .pin = 8,
        .one_press_time = 50/10,
        .dual_press_time = 500/10,
        .long_press_time = 1500/100,
    },
    .other = {
        .sleep_gpio_pd = {0xFF, 0xF8, 0x00},
        .adc_channel_en = {0x00, 0x00, 0x00},
        .indet_csp_en = 1,
        .vbus_sns_div = VBUS_SNS_DIV_1DIV10,
        .sleep_en = 1,           
        .sleep_mode = SLEEP_GREEN,
        .sleep_toggle_en = 0,
        .config_test_iic = SEL_ALL_DIS,
        .ready_to_sleep_time = 1000/10,
    },

#if 1
    .datax = {
        .factor_bits = 0XFF,
        .condition_table = {
        {0x00, 0x00},
        {0x00, 0x00},
        {0x00, 0x00},
        {0x00, 0x00},
        {0x00, 0x00},
        {0x00, 0x00},
        {0x00, 0x00},
        {0x00, 0x00}
        },
        .port_table_num[0]={0, 4, 4, 4, 0, 4, 4, 4,
                            0, 6, 0, 6, 0, 0, 0, 0,
                           },
        .port_table_num[1]={0, 8, 9, 9, 0, 7, 0, 11,
                            0, 5, 0, 0, 0, 0, 0, 0,
                           },
        .port_table_num[2]={0, 0, 10, 10, 0, 0, 0, 10,
                            0, 0, 3, 3, 0, 0, 0, 0,
                           },
        .port_table_num[3]={0, 0, 0, 0, 0, 0, 0, 0},
// 注意每个异常表都从“settings_offset_pd + 0x00”开始
//  .difference_table = {
//  {settings_addr(settings_offset_header_user), 0X00},
//  // settings_addr(settings_offset_header_user, 0X00),
//  // {{(uint8_t)settings_offset_header_user, (uint8_t)(settings_offset_header_user>>8)}, 0X00},
//  },
#if 1
        .difference_table = {
        //表1：C0-DIS
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_ctrl0 + 0x00), 0},//port role
        //表2：C1-DIS
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_ctrl1 + 0X00), 0},//port role
        //表3：A1-DIS
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_ctrl2 + 0X00), 0},//port role
        //表4：C0-O65-I65
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_pd0 + 0X00), GUI_PDO_9V|GUI_PDO_12V|GUI_PDO_15V|GUI_PDO_20V|GUI_PDO_PPS1|GUI_PD_EN},
        {settings_addr(settings_offset_pd0 + (offsetof(SETTINGS_PD_CONF, pdo_20v_curr))), 3250/50},
        {settings_addr(settings_offset_pd0 + offsetof(SETTINGS_PD_CONF, pps1_curr)), 3250/50},
        {settings_addr(settings_offset_charge0 + offsetof(SETTINGS_CHARGE, input_watt_pd)), 65},
        //表5：C1-O65-I65
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_pd1 + 0X00), GUI_PDO_9V|GUI_PDO_12V|GUI_PDO_15V|GUI_PDO_20V|GUI_PDO_PPS1|GUI_PD_EN},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pdo_20v_curr)), 3250/50},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pps1_curr)), 3250/50},
        {settings_addr(settings_offset_charge1 + offsetof(SETTINGS_CHARGE, input_watt_pd)), 65},
        //表6：C0-O30-Idis
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_pd0 + 0X00), GUI_PDO_9V|GUI_PDO_12V|GUI_PDO_15V|GUI_PDO_20V|GUI_PDO_PPS1|GUI_PD_EN},
        {settings_addr(settings_offset_pd0 + offsetof(SETTINGS_PD_CONF, pdo_12v_curr)), 2500/50},
        {settings_addr(settings_offset_pd0 + offsetof(SETTINGS_PD_CONF, pdo_15v_curr)), 2000/50},
        {settings_addr(settings_offset_pd0 + offsetof(SETTINGS_PD_CONF, pdo_20v_curr)), 1500/50},
        {settings_addr(settings_offset_pd0 + offsetof(SETTINGS_PD_CONF, pps1_volt_max)), 11000/100},
        {settings_addr(settings_offset_pd0 + offsetof(SETTINGS_PD_CONF, pps1_curr)), 3000/50},
        {settings_addr(settings_offset_ctrl0 + 0x00), PORT_SOURCE},//port role
        //表7：C1-O30-Idis
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_pd1 + 0X00), GUI_PDO_9V|GUI_PDO_12V|GUI_PDO_15V|GUI_PDO_20V|GUI_PDO_PPS1|GUI_PD_EN},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pdo_12v_curr)), 2500/50},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pdo_15v_curr)), 2000/50},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pdo_20v_curr)), 1500/50},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pps1_volt_max)), 11000/100},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pps1_curr)), 3000/50},
        {settings_addr(settings_offset_ctrl1 + 0x00), PORT_SOURCE},//port role
        //表8：C1-O30-I65
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_pd1 + 0X00), GUI_PDO_9V|GUI_PDO_12V|GUI_PDO_15V|GUI_PDO_20V|GUI_PDO_PPS1|GUI_PD_EN},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pdo_12v_curr)), 2500/50},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pdo_15v_curr)), 2000/50},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pdo_20v_curr)), 1500/50},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pps1_volt_max)), 11000/100},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pps1_curr)), 3000/50},
        {settings_addr(settings_offset_charge1 + offsetof(SETTINGS_CHARGE, input_watt_pd)), 65},
        //表9：C1-O10-I65
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_pd1 + 0X00), GUI_PD_EN},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pdo_5v_curr)), 2000/50},
        {settings_addr(settings_offset_dpdm1 + 0X00), GUI_DPDM_SET_APPLE},
        {settings_addr(settings_offset_dpdm1 + offsetof(SETTINGS_DPDM_CONF, dpdm_max_watt)), 10},
        {settings_addr(settings_offset_charge1 + offsetof(SETTINGS_CHARGE, input_watt_pd)), 65},
        //表10：A-10W
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_dpdm2 + 0X00), GUI_DPDM_SET_APPLE},
        {settings_addr(settings_offset_dpdm2 + offsetof(SETTINGS_DPDM_CONF, dpdm_max_watt)), 10},//dpdm max curr
        //表11：C1-O10-Idis
        {settings_addr(settings_offset_header_user), 0X00},
        {settings_addr(settings_offset_pd1 + 0X00), GUI_PD_EN},
        {settings_addr(settings_offset_pd1 + offsetof(SETTINGS_PD_CONF, pdo_5v_curr)), 2000/50},
        {settings_addr(settings_offset_dpdm1 + 0X00), GUI_DPDM_SET_APPLE},
        {settings_addr(settings_offset_dpdm1 + offsetof(SETTINGS_DPDM_CONF, dpdm_max_watt)), 10},
        {settings_addr(settings_offset_ctrl1 + 0x00), PORT_SOURCE},//port role
        },
#endif
    },
#endif
    .version = {VERSION_HARD, VERSION_BYTE0, VERSION_BYTE1, VERSION_BYTE2, VERSION_BYTE3},
};


void power_allocation_ctrl_for_port0(void) {

    if((port[1].out.steady_role == PORT_SINK)) {
        settings_in_ram.ctrl[0].port_role = PORT_NONE;
    } else {
        settings_in_ram.ctrl[0].port_role = PORT_DRP;
    }

    settings_in_ram.charge[0].input_watt_pd = settings_in_rom.settings.charge[0].input_watt_pd;

    if(port[0].out.steady_role == PORT_SINK) {
        return;
    }
    if((port[1].out.steady_role) || (port[2].out.steady_role) || (port[3].out.steady_role)) {
        settings_app.port[0].table_num = OUTPUT_10W;
    } else {
        settings_app.port[0].table_num = OUTPUT_30W;
    }
}

void power_allocation_ctrl_for_port1(void) {

    if((port[0].out.steady_role == PORT_SINK)) {
        settings_in_ram.ctrl[1].port_role = PORT_NONE;
    } else {
        settings_in_ram.ctrl[1].port_role = PORT_DRP;
    }

    settings_in_ram.charge[1].input_watt_pd = settings_in_rom.settings.charge[1].input_watt_pd;

    if(port[1].out.steady_role == PORT_SINK) {
        return;
    }
    if((port[0].out.steady_role) || (port[2].out.steady_role) || (port[3].out.steady_role)) {
        settings_app.port[1].table_num = OUTPUT_10W;
    } else {
        settings_app.port[1].table_num = OUTPUT_30W;
    }
}

void power_allocation_ctrl_for_port2(void) {

    if((port[0].out.steady_role == PORT_SINK) || (port[1].out.steady_role == PORT_SINK)) {
        settings_in_ram.ctrl[2].port_role = PORT_NONE;
    } else {
        settings_in_ram.ctrl[2].port_role = PORT_SOURCE;
    }

    if((port[0].out.steady_role) || (port[1].out.steady_role) || (port[3].out.steady_role)) {
        settings_app.port[2].table_num = OUTPUT_10W;
    } else {
        settings_app.port[2].table_num = OUTPUT_30W;
    }
}

void power_allocation_ctrl_for_port3(void) {

    if((port[0].out.steady_role == PORT_SINK) || (port[1].out.steady_role == PORT_SINK)) {
        settings_in_ram.ctrl[3].port_role = PORT_NONE;
    } else {
        settings_in_ram.ctrl[3].port_role = PORT_SOURCE;
    }

    if((port[0].out.steady_role) || (port[1].out.steady_role) || (port[2].out.steady_role)) {
        settings_app.port[3].table_num = OUTPUT_10W;
    } else {
        settings_app.port[3].table_num = OUTPUT_30W;
    }
}

void power_allocation_ctrl_for_potocol_path(void) {
    if (port[2].out.role) {
        settings_in_ram.dpdm.comm.phy_path2 = 1;
    } else {
        settings_in_ram.dpdm.comm.phy_path2 = 0;
    }
    if (port[3].out.role) {
        settings_in_ram.dpdm.comm.phy_path1 = 1;
    } else {
        settings_in_ram.dpdm.comm.phy_path1 = 0;
    }
    settings_in_ram.pd.comm.phy_path = 0;
}

void power_allocation_ctrl_for_all_port(void) {
    power_allocation_ctrl_for_potocol_path();
    if(!settings_app.factor_en_bit) {
        power_allocation_ctrl_for_port0();
        power_allocation_ctrl_for_port1();
        power_allocation_ctrl_for_port2();
        power_allocation_ctrl_for_port3();
    }
}

void power_allocation_table_num_para(uint8_t id, uint8_t table_num) {

    if(id == 0) {
        if(table_num == OUTPUT_DEFAULT) {

        } else if(table_num == OUTPUT_10W) {
            settings_in_ram.pd.ch[id].ch_bits[0] = GUI_PD_EN;
            settings_in_ram.pd.ch[id].pdo_5v_curr = 2000/50;
            settings_in_ram.dpdm.ch[id].ch_bits[0] = DPDM_SET_PROTOCOL_APPLE;
            settings_in_ram.dpdm.ch[id].hvdcp_en = 0;
        } else if(table_num == OUTPUT_30W) {

        }
    } else if(id == 1) {
        if(table_num == OUTPUT_DEFAULT) {

        } else if(table_num == OUTPUT_10W) {
            settings_in_ram.pd.ch[id].ch_bits[0] = GUI_PD_EN;
            settings_in_ram.pd.ch[id].pdo_5v_curr = 2000/50;
            settings_in_ram.dpdm.ch[id].ch_bits[0] = DPDM_SET_PROTOCOL_APPLE;
            settings_in_ram.dpdm.ch[id].hvdcp_en = 0;
        } else if(table_num == OUTPUT_30W) {

        }
    } else if(id == 2) {
        if(table_num == OUTPUT_DEFAULT) {

        } else if(table_num == OUTPUT_10W) {
            settings_in_ram.dpdm.ch[id].ch_bits[0] = DPDM_SET_PROTOCOL_APPLE;
            settings_in_ram.dpdm.ch[id].hvdcp_en = 0;
        } else if(table_num == OUTPUT_30W) {

        }
    } else if(id == 3) {
        if(table_num == OUTPUT_DEFAULT) {

        } else if(table_num == OUTPUT_10W) {
            settings_in_ram.dpdm.ch[id].ch_bits[0] = DPDM_SET_PROTOCOL_APPLE;
            settings_in_ram.dpdm.ch[id].hvdcp_en = 0;
        } else if(table_num == OUTPUT_30W) {

        }
    }
}

#endif

