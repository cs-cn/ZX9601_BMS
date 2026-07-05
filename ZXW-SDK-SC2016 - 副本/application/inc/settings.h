#ifndef __SETTINGS_H__
#define __SETTINGS_H__

#include "public.h"
#include "device.h"
#include "config.h"

// #define CC_NUM  3
// #define PD_NUM  2
// #define DPDM_NUM  4
// #define AFCP_NUM  2
// #define UFCS_NUM  2
// #define VOOC_NUM  2
// #define NTC_LEVEL             7
// #define NTC_NUM             2
#define SETTINGS_PORT_NUM                 4




#define SETTING                 ((SETTINGS*)0x100)
#define SETTING_BASE0           (0x100)
#define SETTING_BASE1           (NVM_SIZE - SETTING_BASE1_SIZE)
#define SETTING_BASE1_SIZE      (0x400) // 1K
#define SETTING_VER             0x0001

// DPDM Settings
#define DPDM_SET_PROTOCOL_QC2   0x01
#define DPDM_SET_PROTOCOL_QC3   0x02
#define DPDM_SET_PROTOCOL_AFC   0x04
#define DPDM_SET_PROTOCOL_FCP   0x08
#define DPDM_SET_PROTOCOL_SCP   0x10
#define DPDM_SET_PROTOCOL_VOOC  0x20
#define DPDM_SET_PROTOCOL_UFCS  0x40
#define DPDM_SET_PROTOCOL_APPLE 0x80

#define DPDM_QC_MAX_5V_SET      0x00
#define DPDM_QC_MAX_9V_SET      0x01
#define DPDM_QC_MAX_12V_SET     0x02
#define DPDM_QC_MAX_20V_SET     0x03

#define DPDM_AFC_12V_EN         0x04
#define DPDM_FCP_12V_EN         0x08
#define DPDM_SCP_10V_EN         0x20


#define settings_offset_header      (0x00)
#define settings_offset_header_user (settings_offset_header + sizeof(SETTINGS_HEADER))
#define settings_offset_hardware    (settings_offset_header_user + sizeof(SETTINGS_USER_HEADER))
#define settings_offset_ctrl0      (settings_offset_hardware + sizeof(SETTINGS_HARDWARE))
#define settings_offset_ctrl1      (settings_offset_ctrl0 + sizeof(SETTINGS_CTRL))
#define settings_offset_ctrl2      (settings_offset_ctrl1 + sizeof(SETTINGS_CTRL))
#define settings_offset_ctrl3      (settings_offset_ctrl2 + sizeof(SETTINGS_CTRL))
#define settings_offset_typec       (settings_offset_ctrl3 + sizeof(SETTINGS_CTRL))
#define settings_offset_typec0      (settings_offset_typec + sizeof(SETTINGS_TYPEC_COMM))
#define settings_offset_typec1      (settings_offset_typec0 + sizeof(SETTINGS_TYPEC_CONF))
#define settings_offset_typec2      (settings_offset_typec1 + sizeof(SETTINGS_TYPEC_CONF))
#define settings_offset_pd          (settings_offset_typec2 + sizeof(SETTINGS_TYPEC_CONF))
#define settings_offset_pd0         (settings_offset_pd + sizeof(SETTINGS_PD_COMM))
#define settings_offset_pd1         (settings_offset_pd0 + sizeof(SETTINGS_PD_CONF))
#define settings_offset_dpdm        (settings_offset_pd1 + sizeof(SETTINGS_PD_CONF))
#define settings_offset_dpdm0       (settings_offset_dpdm + sizeof(SETTINGS_DPDM_COMM))
#define settings_offset_dpdm1       (settings_offset_dpdm0 + sizeof(SETTINGS_DPDM_CONF))
#define settings_offset_dpdm2       (settings_offset_dpdm1 + sizeof(SETTINGS_DPDM_CONF))
#define settings_offset_dpdm3       (settings_offset_dpdm2 + sizeof(SETTINGS_DPDM_CONF))
#define settings_offset_afcp        (settings_offset_dpdm3 + sizeof(SETTINGS_DPDM_CONF))
#define settings_offset_afcp0       (settings_offset_afcp + sizeof(SETTINGS_AFCP_COMM))
#define settings_offset_afcp1       (settings_offset_afcp0 + sizeof(SETTINGS_AFCP_CONF))
#define settings_offset_ufcs        (settings_offset_afcp1 + sizeof(SETTINGS_AFCP_CONF))
#define settings_offset_ufcs0       (settings_offset_ufcs + sizeof(SETTINGS_UFCS_COMM))
#define settings_offset_ufcs1       (settings_offset_ufcs0 + sizeof(SETTINGS_UFCS_CONF))
#define settings_offset_vooc        (settings_offset_ufcs1 + sizeof(SETTINGS_UFCS_CONF))
#define settings_offset_vooc0       (settings_offset_vooc + sizeof(SETTINGS_VOOC_COMM))
#define settings_offset_vooc1       (settings_offset_vooc0 + sizeof(SETTINGS_VOOC_CONF))
#define settings_offset_charge0     (settings_offset_vooc1 + sizeof(SETTINGS_VOOC_CONF))
#define settings_offset_charge1     (settings_offset_charge0 + sizeof(SETTINGS_CHARGE))
#define settings_offset_charge2     (settings_offset_charge1 + sizeof(SETTINGS_CHARGE))
#define settings_offset_charge3     (settings_offset_charge2 + sizeof(SETTINGS_CHARGE))
#define settings_offset_iicm0       (settings_offset_charge3 + sizeof(SETTINGS_CHARGE))
#define settings_offset_iicm1       (settings_offset_iicm0 + sizeof(SETTINGS_IICM))

#define settings_addr(x) \
    { (uint8_t)(x), (uint8_t)((x) >> 8) }

#define ntc_adc(x, y) {x&0xFF, x>>8, y&0xFF, y>>8}

#define GUI_DPDM_SET_QC2    0x01
#define GUI_DPDM_SET_QC3    0x02
#define GUI_DPDM_SET_AFC    0x04
#define GUI_DPDM_SET_FCP    0x08
#define GUI_DPDM_SET_SCP    0x10
#define GUI_DPDM_SET_VOOC   0x20
#define GUI_DPDM_SET_UFCS   0x40
#define GUI_DPDM_SET_APPLE  0x80

#define GUI_DPDM_QC_MAX_5V  0x00
#define GUI_DPDM_QC_MAX_9V  0x01
#define GUI_DPDM_QC_MAX_12V 0x02
#define GUI_DPDM_QC_MAX_20V 0x03
#define GUI_DPDM_AFC_12V_EN 0x04
#define GUI_DPDM_FCP_12V_EN 0x08
#define GUI_DPDM_SCP_LV_EN  0x10
#define GUI_DPDM_SCP_HV_EN  0x20
#define GUI_DPDM_SCP_HLV_EN 0x30

#define GUI_PDO_9V          0x01
#define GUI_PDO_12V         0x02
#define GUI_PDO_15V         0x04
#define GUI_PDO_20V         0x08
#define GUI_PDO_PPS1        0x10
#define GUI_PDO_PPS2        0x20
#define GUI_PDO_PPS3        0x40
#define GUI_PD_EN           0x80

typedef enum {
    FACTOR_TYPE_NONE = 0,
    FACTOR_TYPE_PORT0,
    FACTOR_TYPE_PORT1,
    FACTOR_TYPE_PORT2,
    FACTOR_TYPE_PORT3,
    FACTOR_TYPE_PORT0_SINK,
    FACTOR_TYPE_PORT1_SINK,
    FACTOR_TYPE_PORT2_SINK,
    FACTOR_TYPE_PORT3_SINK,
    FACTOR_TYPE_NTC1_HOT1,
    FACTOR_TYPE_NTC1_HOT2,
    FACTOR_TYPE_NTC1_COLD1,
    FACTOR_TYPE_NTC1_COLD2,
    FACTOR_TYPE_NTC2_HOT1,
    FACTOR_TYPE_NTC2_HOT2,
    FACTOR_TYPE_NTC2_COLD1,
    FACTOR_TYPE_NTC2_COLD2,
    FACTOR_TYPE_BATTERY_LOW,
} PORT_FACTOR_TYPE_E;

typedef enum {
    PORT_TYPE_NONE = 0,
    PORT_TYPE_TYPEC,
    PORT_TYPE_USBA,
    PORT_TYPE_MICRO,
    PORT_TYPE_ACDC,
    PORT_TYPE_DC,
    PORT_TYPE_WIRELESS,
} PORT_TYPE_E;

typedef enum {
    POWER_TYPE_NONE = 0,
    POWER_TYPE_FB1,
    POWER_TYPE_FB2,
    POWER_TYPE_INSIDE,
    POWER_TYPE_IICM0,
    POWER_TYPE_IICM1,
    POWER_TYPE_IICM2,
    POWER_TYPE_IICM3,
} POWER_TYPE_E;

typedef enum {
    IICM_CHIP_NONE = 0,
    IICM_CHIP_SC8815,
    IICM_CHIP_SC8911,
    IICM_CHIP_SC8910,
    IICM_CHIP_SC8933,
    IICM_CHIP_SC8886,
    IICM_CHIP_SC2016,
    IICM_CHIP_SC8808,
} IICM_CHIP_E;

//typedef enum {
//    UI_MODE_NONE = 0,
//    UI_MODE_LED,
//    UI_MODE_188,
//} DISABLE_UI_MODE_E;

/***************************** GUI definition based on 20221031 excel *****************************/
//      GUI editor area (settings base: 0x100)
typedef struct {
    uint8_t header;       //< 0x00 用于存放对应编辑解析规则版本
    uint8_t setting_crc8; //< 0x01 用于校验配置参数结构（外部辅助工具产生）
    uint16_t setting_size; //< 0x02 用于存放配置参数结构的大小（不包括HEADER本身的8bytes），方便导入截取和计算 crc8
    uint16_t chip_id; //< 0x04 用于区分各芯片，并配合 CustID 组合文件名匹配 json
    uint16_t cust_id; //< 0x06 用于区分客户项目，并配合ChipID 组合文件名匹配 json
} SETTINGS_HEADER;

typedef struct {
    uint16_t fw_size; //< 0x08 用于确定FW大小，特别是在IAP升级时做尾端CRC校验
    uint16_t hw_ver;  //< 0x0A 用于存放载体硬件版本号
    uint16_t fw_ver;  //< 0x0C 用于存放固件版本号
    uint16_t git_ver; //< 0x0E 用于存放固件对应的git提交版本号
} SETTINGS_USER_HEADER;

typedef struct {
    uint8_t info[8];
} SETTINGS_TRIM;

typedef struct {
    union {
        struct {
            PORT_FACTOR_TYPE_E factor_type[8];
            PORT_TYPE_E port_type[4];
            uint8_t port_power[4];
            POWER_TYPE_E power_type[4];
            IICM_CHIP_E iicm_chip[4];
            uint8_t port_ibus_res[4];
            uint8_t hardware_reserved[10];
        };
        uint8_t hardware_bits[1];
    };
} SETTINGS_HARDWARE;

typedef struct {
    union {
        struct {
            uint8_t port_role;
            uint8_t port_hiccup;

            uint8_t port_mos_dis : 1;
            uint8_t port_dpdm_dis : 1;
            uint8_t sys_reset : 1;
            uint8_t            : 0;

            uint8_t pd_api_src_send_src_cap : 1;
            uint8_t pd_api_send_soft_reset : 1;
            uint8_t pd_api_send_hard_reset : 1;
            uint8_t pd_api_pwr_swap : 1;
            uint8_t pd_api_snk_request_pdo : 1;
            uint8_t pd_api_data_swap : 1;
            uint8_t pd_api_get_sink_cap_ext : 1;
            uint8_t pd_api_vconn_swap : 1;

            uint8_t pd_api_get_battery_cap : 1;
            uint8_t pd_api_get_battery_status : 1;
            uint8_t            : 0;
            
            uint8_t ctrl_reserved[5];
        };
        uint8_t ctrl_bits[6];
    };
} SETTINGS_CTRL;

typedef struct {
    uint8_t unattached_src_time;
    uint8_t unattached_snk_time;
    uint8_t cc_debounce_time;
    uint8_t typec_comm_reserved[3];
} SETTINGS_TYPEC_COMM;

typedef struct {
    union {
        struct {
            uint8_t rp         : 2;
            uint8_t emarker_en : 1;
            uint8_t dead_battery_charge_en :1;
            uint8_t            : 0; // 空域，自动补全8BI

            uint8_t try_source_time;
            uint8_t try_sourced_time;
            uint8_t try_source2_time;
            uint8_t try_sink_time;
            uint8_t typec_reserved[5];
        };
        uint8_t ch_bits[1];
    };
} SETTINGS_TYPEC_CONF;

typedef struct {
    SETTINGS_TYPEC_COMM comm;
    SETTINGS_TYPEC_CONF ch[3];//CC_NUM
} SETTINGS_TYPEC;

typedef struct {
    union {
        struct {
            uint8_t sink_comm_en   : 1;
            uint8_t source_comm_en : 1;
            uint8_t phy_path       : 1;
            uint8_t mi_customize_vid     : 1;
            uint8_t                : 0; // 空域，自动补全8BI

            uint8_t vid[4];
            uint8_t xid[4];
            uint8_t pid[2];
            uint8_t bcd[2];

            uint8_t pps_ps_ready_curr;
            uint8_t pps_ps_ready_offset_ratio;
            uint8_t ps_ready_offset_volt;
            uint8_t fix_ps_ready_time;
            uint8_t pps_ps_ready_time;
            uint8_t pps_req_timeout;
            uint8_t src_cap_timeout;
            uint8_t first_pd_message_delay;

            uint8_t pps_error_time;
            uint8_t pps_error_count;

            uint8_t send_pr_swap_time;

            uint8_t src_ready_tx_fail_softreset : 1;
            uint8_t src_request_curr_or_pdo_curr : 1;
            uint8_t : 0;
            uint8_t pd_comm_reserved[4];
        };
        uint8_t comm_bits[1];
    };
} SETTINGS_PD_COMM;

typedef struct {
    union {
        struct {
            uint8_t pdo_9v_en  : 1;
            uint8_t pdo_12v_en : 1;
            uint8_t pdo_15v_en : 1;
            uint8_t pdo_20v_en : 1;
            uint8_t pps1_en    : 1;
            uint8_t pps2_en    : 1;
            uint8_t pps3_en    : 1;
            uint8_t pd_en      : 1;

            uint8_t pdo_28v_en : 1;
            uint8_t pdo_36v_en : 1;
            uint8_t pdo_48v_en : 1;
            uint8_t epr_avs1_en    : 1;
            uint8_t epr_avs2_en    : 1;
            uint8_t epr_avs3_en    : 1;
            uint8_t xiaomi_en  : 1;
            uint8_t            : 0; // 空域，自动补全8BI            

            uint8_t pdo0[4];
            uint8_t pdo_5v_curr;
            uint8_t pdo_9v_curr;
            uint8_t pdo_12v_curr;
            uint8_t pdo_15v_curr;
            uint8_t pdo_20v_curr;
            uint8_t pdo_5v_curr_add_10ma;
            uint8_t pdo_9v_curr_add_10ma;
            uint8_t pdo_12v_curr_add_10ma;
            uint8_t pdo_15v_curr_add_10ma;
            uint8_t pdo_20v_curr_add_10ma;
            uint8_t pps1_volt_max;
            uint8_t pps1_volt_min;
            uint8_t pps1_curr;
            uint8_t pps1_power_limited_watt;
            uint8_t pps2_volt_max;
            uint8_t pps2_volt_min;
            uint8_t pps2_curr;
            uint8_t pps2_power_limited_watt;
            uint8_t pps3_volt_max;
            uint8_t pps3_volt_min;
            uint8_t pps3_curr;
            uint8_t pps3_power_limited_watt;
            uint8_t pdo_28v_curr;
            uint8_t epr_avs1_volt_max;
            uint8_t epr_avs1_volt_min;
            uint8_t epr_avs1_watt;
            uint8_t pdo_ilimit_no_emarker;

            uint8_t spr_avs1_en   : 1;
            uint8_t spr_avs2_en   : 1;
            uint8_t spr_avs3_en   : 1;
            uint8_t            : 0; // 空域，自动补全8BI

            uint8_t pps_disable_flag   : 1;
            uint8_t pps_disable_count   : 3;
            uint8_t pps_disable_time   : 4;

            uint8_t reported_pdp;

            uint8_t sink_not_suport_dr_swap   : 1;
            uint8_t src_support_apple_pid_and_battery   : 1;
            uint8_t   : 0;

            uint8_t pd_reserved[7];
        };
        uint8_t ch_bits[3];
    };
} SETTINGS_PD_CONF;

typedef struct {
    SETTINGS_PD_COMM comm;
    SETTINGS_PD_CONF ch[2];//PD_NUM
} SETTINGS_PD;

typedef struct {
    union {
        struct {
            uint8_t phy_path1; // DPDM0/3
            uint8_t phy_path2; // DPDM1/2
            uint8_t dpdm_comm_reserved[5];
        };
        uint8_t comm_bits[1];
    };
} SETTINGS_DPDM_COMM;

typedef struct {
    union {
        struct {
            uint8_t qc2_en   : 1;
            uint8_t qc3_en   : 1;
            uint8_t afc_en   : 1;
            uint8_t fcp_en   : 1;
            uint8_t scp_en   : 1;
            uint8_t vooc_en  : 1;
            uint8_t ufcs_en  : 1;
            uint8_t apple_en : 1;

            uint8_t xiaomi_en    : 1;
            uint8_t is_typec     : 1;
            uint8_t bc12_en      : 1;
            uint8_t hvdcp_en     : 1;
            uint8_t def_mode     : 2;
            uint8_t apple_select : 2;

            uint8_t qc2_max_volt : 2;
            uint8_t afc_12v_en   : 1;
            uint8_t fcp_12v_en   : 1;
            uint8_t scp_max_volt : 2;
            uint8_t scp_integrated_cable   : 1;
            uint8_t              : 0; // 空域，自动补全8BI

            uint8_t def_5v_curr;
            uint8_t dpdm_max_curr;
            uint8_t qc3_min_volt;
            uint8_t qc3_max_volt;
            uint8_t dpdm_max_watt;
            uint8_t qc2_5v_curr;
            uint8_t qc2_9v_curr;
            uint8_t qc2_12v_curr;
            uint8_t qc2_20v_curr;
            uint8_t qc3_max_watt;
            uint8_t dpdm_reserved[5];
        };
        uint8_t ch_bits[3];
    };
} SETTINGS_DPDM_CONF;

typedef struct {
    SETTINGS_DPDM_COMM comm;
    SETTINGS_DPDM_CONF ch[4];
} SETTINGS_DPDM;

typedef struct {
    union {
        // struct {
        //     // uint8_t reserved;
        // };
        // uint8_t comm_bits[1];
    };
} SETTINGS_AFCP_COMM;

typedef struct {
    union {
        struct {
            uint8_t afc_data[3];
            uint8_t fcp_data[3];
            uint8_t scp_watt;
            uint8_t scp_curr;
            uint8_t scp_data[3];
            uint8_t afcp_reserved[2];
        };
        uint8_t ch_bits[3];
    };
} SETTINGS_AFCP_CONF;

typedef struct {
    SETTINGS_AFCP_COMM comm;
    SETTINGS_AFCP_CONF ch[2];//AFCP_NUM
} SETTINGS_AFCP;

typedef struct {
    union {
        // struct {
        //     // uint8_t reserved;
        // };
        // uint8_t comm_bits[1];
    };
} SETTINGS_UFCS_COMM;

typedef struct {
    uint8_t min_volt;
    uint8_t max_volt;
    uint8_t min_curr;
    uint8_t max_curr;
} SETTINGS_UFCS_PDO;

typedef struct {
    union {
        struct {
            uint8_t pdo0_en : 1;
            uint8_t pdo1_en : 1;
            uint8_t pdo2_en : 1;
            uint8_t ntc_en  : 1;
            uint8_t         : 0; // 空域，自动补全8BI

            uint8_t step_volt : 4;
            uint8_t step_curr : 4;

            SETTINGS_UFCS_PDO pdo[3];
            uint8_t ufcs_reserved[5];
        };
        uint8_t ch_bits[2];
    };
} SETTINGS_UFCS_CONF;

typedef struct {
    SETTINGS_UFCS_COMM comm;
    SETTINGS_UFCS_CONF ch[2];//UFCS_NUM
} SETTINGS_UFCS;

typedef struct {
    union {
        struct {
            uint8_t rx_clk_pos_th;
            uint8_t phy_timer[7];
            uint8_t msg_delay[13];
        };
        uint8_t comm_bits[1];
    };
} SETTINGS_VOOC_COMM;

typedef struct {
    union {
        struct {
            uint8_t cable_type   : 1; // 0:A, 1:C
            uint8_t cable_a_mask : 1;
            uint8_t cable_c_mask : 1;
            uint8_t id_pin_index : 1;
            uint8_t power_type   : 3;
            uint8_t              : 0; // 空域，自动补全8BI

            uint8_t max_power;
            uint8_t adaptor_id;
            uint8_t res_sign;
            uint8_t res_comp;
        };
        uint8_t ch_bits[1];
    };
} SETTINGS_VOOC_CONF;

typedef struct {
    SETTINGS_VOOC_COMM comm;
    SETTINGS_VOOC_CONF ch[2];//VOOC_NUM
} SETTINGS_VOOC;

typedef struct {
    union {
        struct {
            uint8_t handshake_priority[6];

            uint8_t input_watt_pd;
            uint8_t input_volt_pd;
            uint8_t input_watt_dpdm;
            uint8_t input_volt_dpdm;
            uint8_t input_watt_pps;
            uint8_t input_volt_pps;
            uint8_t input_watt_dc;
            uint8_t input_volt_dc;
            uint8_t non_standard_en : 1;
            uint8_t                 : 0; // 空域，自动补全8BIT
            uint8_t acdc_fb_sel;
            uint8_t input_watt_ufcs;
            uint8_t input_volt_ufcs;
            uint8_t input_watt_afcp;
            uint8_t input_volt_afcp;
            uint8_t direct_charge_curr_offset;
            uint8_t fix_charge_curr_offset;
            uint8_t charge_reserved[4];
        };
        uint8_t charge_bits[1];
    };
} SETTINGS_CHARGE;

typedef struct {
    union {
        struct {
            uint8_t usually_open : 1;
            uint8_t single_mos : 1;
            uint8_t              : 0; // 空域，自动补全8BIT

            uint8_t key_type_power_off;
            uint8_t key_type_power_on;

            uint8_t usba_work_watt;
            uint8_t usba_not_work_watt;
            uint8_t insert_vbus_high;
            uint8_t insert_vbus_low;
            uint8_t insert_dpdm_high;
            uint8_t insert_dpdm_low;
            uint8_t light_load_curr;
            uint8_t light_load_time;
            uint8_t keep_steady_time;
            uint8_t hiccup_delay_time;
            uint8_t change_pdo_error_det_time;

            uint8_t port_reserved[10];
        };
        uint8_t port_bits[1];
    };
} SETTINGS_PORT;

typedef struct {
    union {
        struct {
            int8_t volt_offset_common_5v;
            int8_t volt_offset_common_9v;
            int8_t volt_offset_common_12v;
            int8_t volt_offset_common_15v;
            int8_t volt_offset_common_20v;
            int8_t volt_offset_qc3;
            uint8_t volt_step_val;

            uint8_t min_curr_limit;
            uint8_t curr_ratio_common;
            uint8_t curr_offset_common;
            uint8_t curr_offset_qc3;
            uint8_t curr_offset_pps;
            uint8_t curr_offset_scp;
            uint8_t curr_offset_ufcs;

            uint8_t cable_curr_add_volt_max_volt;
            uint8_t cable_curr_add_volt_step_volt;
            uint8_t cable_curr_add_volt_step_curr;
            uint8_t cable_curr_add_volt_en_5v  : 1;
            uint8_t cable_curr_add_volt_en_9v  : 1;
            uint8_t cable_curr_add_volt_en_12v : 1;
            uint8_t cable_curr_add_volt_en_15v : 1;
            uint8_t cable_curr_add_volt_en_20v : 1;
            uint8_t                            : 0; // 空域，自动补全8BIT

            uint8_t gate_turn_on_curr;
            uint8_t drive_share_curr;

            uint8_t volt_offset_spr_avs;
            uint8_t curr_offset_spr_avs;

            uint8_t power_reserved[8];
        };
        uint8_t power_bits[1];
    };
} SETTINGS_POWER;

typedef struct {
    union {
        struct {
            uint8_t min_uvp_val;
            uint8_t min_uvp_time;
            uint8_t max_ovp_val;
            uint8_t max_ovp_time;
            uint8_t max_ocp_val;
            uint8_t max_ocp_time;
            uint8_t uvp_offset;
            uint8_t uvp_ratio;
            uint8_t uvp_time;
            uint8_t ovp_offset;
            uint8_t ovp_ratio;
            uint8_t ovp_time;
            uint8_t ocp_offset;
            uint8_t ocp_ratio;
            uint8_t ocp_time;

            uint8_t hardware_ocp_en     : 1;
            uint8_t hardware_uvp_en     : 1;
            uint8_t hardware_ovp_en     : 1;
            uint8_t hardware_scp_en     : 1;
            uint8_t hardware_dpdmovp_en : 1;
            uint8_t hardware_ccovp_en   : 1;
            uint8_t                     : 0; // 空域，自动补全8BIT

            uint8_t hardware_ocp_para;
            uint8_t hardware_uvp_para;
            uint8_t hardware_ovp_para;
            uint8_t hardware_scp_para;

            uint8_t hicup_count;

            uint8_t protect_reserved[5];
        };
        uint8_t protect_bits[1];
    };
} SETTINGS_PROTECT;

typedef struct {
    union {
        struct {
            uint8_t pin;
            uint8_t addr;
            uint8_t reg[20][2];
            uint8_t vbus_fb_sel;
            uint8_t ce_pin;
            uint8_t pstop_pin;
            uint8_t vbus_fb_para;
            uint8_t iicm_reserved[4];
        };
        uint8_t iicm_bits[1];
    };
} SETTINGS_IICM;

typedef struct {
    union {
        struct {
            uint8_t ntc_en   : 1;
            uint8_t ntc_curr : 2;
            uint8_t          : 0; // 空域，自动补全8BIT

            uint8_t threshold[NTC_LEVEL][4];
            uint8_t status_name[NTC_LEVEL];

            uint8_t ntc_reserved[4];
        };
        uint8_t ntc_bits[1];
    };
} SETTINGS_NTC;



typedef struct {
    union {
        struct {
            uint8_t pin;
            uint8_t addr;
            uint8_t iics_reserved[5];
        };
        uint8_t iics_bits[1];
    };
} SETTINGS_IICS;

typedef struct {
    union {
        struct {
            uint8_t input_curr_step_val;
            uint8_t input_curr_step_time;
            uint8_t charge_unknown_curr;
            uint8_t charge_sdp_curr;
            uint8_t charge_cdp_curr;
            uint8_t charge_dcp_curr;
            uint8_t charge_float_curr;
            uint8_t charge_apple_1A0_curr;
            uint8_t charge_apple_2A1_curr;
            uint8_t charge_apple_2A4_curr;
            uint8_t charge_apple_3A0_curr;

            uint8_t self_plug_timeout1;
            uint8_t self_plug_timeout2;
            uint8_t self_plug_timeout3;
            uint8_t fb_default_volt[2];
            uint8_t fb_step_mv[2];
            uint8_t fb_step_time[2];
            uint8_t fb_dcdc_en[2];
            uint8_t program_timeout;
            uint8_t program_key_type[3];
            uint8_t protocol_only_en;
            uint8_t sleep_typec_rp_90ua;
            uint8_t adc_duty_time;
            uint8_t pdi_Kpi;
            uint8_t pid_Kii;
            uint8_t pid_Kdi;
            uint8_t pid_Qli;
            
            uint8_t common_reserved[23];
        };
        uint8_t common_bits[1];
    };
} SETTINGS_COMMON;

//typedef struct {
//    union {
//        struct {
//            uint8_t single_cell_mah;
//            uint8_t cell_num;
//            uint8_t actual_use_ratio;
//            uint8_t battery_low_volt;
//            uint8_t battery_off_volt;
//            uint8_t battery_eoc_volt;
//            uint8_t battery_low_capacity;
//            uint8_t initial_percent[13];
//            uint8_t efficiency_charge;
//            uint8_t efficiency_discharge;
//            uint8_t led_capacity[6];
//            uint8_t calc_mode;
//            uint8_t pre_eoc_input_curr;
//            uint8_t pre_eoc_battery_volt_offset;
//            uint8_t capacity_reserved[10];
//        };
//        uint8_t capacity_bits[1];
//    };
//} SETTINGS_CAPACITY;

//typedef struct {
//    union {
//        struct {
//            uint8_t hardware_ui_mode;
//            uint8_t hardware_io_num;
//            uint8_t hardware_led_num;
//            uint8_t scan_irq_time;
//            uint8_t pin_led_io[5];
//            uint8_t mode_alarm_array[5];
//            uint8_t mode_charge_array[5];
//            uint8_t mode_eoc_array[5];
//            uint8_t mode_discharge_array[5];
//            uint8_t mode_check_capacity_array[5];
//            uint8_t mode_battery_low_array[5];

//            uint8_t style_poweron_speed_time;
//            uint8_t style_poweroff_speed_time;
//            uint8_t style_flicker_capacity_time;
//            uint8_t style_flicker_capacity_count;
//            uint8_t style_flicker_all_time;
//            uint8_t style_flicker_all_count;
//            uint8_t style_check_capacity_time;
//            uint8_t style_fix_bits1;
//            uint8_t style_fix_bits2;
//            uint8_t style_fix_bits3;
//            uint8_t style_fix_bits4;
//            uint8_t style_fix_bits5;
//            uint8_t style_time_delay1;
//            uint8_t style_time_delay2;
//            uint8_t style_time_delay3;
//            uint8_t style_time_delay4;
//            uint8_t style_time_delay5;

//            uint8_t fc_en;
//            uint8_t fc_mode;
//            uint8_t fc_work_condition;
//            uint8_t style_flicker_lowbat_time;
//            uint8_t style_flicker_lowbat_count;
//            uint8_t io_num_3_led_type[3];
//            uint8_t display_reserved[5];
//        };
//        uint8_t display_bits[1];
//    };
//} SETTINGS_DISPLAY;

typedef struct {
    union {
        struct {
            uint8_t pin; // 单位：100mah。
            uint8_t one_press_time;
            uint8_t dual_press_time;
            uint8_t long_press_time;
            uint8_t key_reserved[5];
        };
        uint8_t key_bits[1];
    };
} SETTINGS_KEY;

typedef struct {
    union {
        struct {
            uint8_t sleep_gpio_pd[3];
            uint8_t adc_channel_en[4];

            uint8_t indet_csp_en    :1;            
            uint8_t vbus_sns_div    :1;
            uint8_t                 :0; // 空域，自动补全8BIT

            uint8_t sleep_en        :1;
            uint8_t sleep_mode      :3;
            uint8_t sleep_toggle_en :1;
            uint8_t                 :0; // 空域，自动补全8BIT

            uint8_t config_test_iic;
            uint8_t ready_to_sleep_time;
            uint8_t other_reserved[39];
        };
        uint8_t other_bits[1];
    };
} SETTINGS_OTHER;

typedef struct {
    uint8_t addr[2];
    // uint16_t addr;
    uint8_t val;
} SETTINGS_difference_bits;

typedef struct {
    uint8_t factors;
    uint8_t number;
} SETTINGS_condition_bits;

typedef struct {
    union {
        struct {
            uint8_t factor_bits;
            SETTINGS_condition_bits condition_table[8];
            /*
            这里往下是48个BYTE是6个端口各个因子不同状态下的选的数据表值，
            每个端口占8个BYTE，最多5个因子参与功率分配，自身因子不影响自
            身的功率分配，所以2的4次方，每个端口最多有16种情况，放在8个BYTE里，
            每一种情况选用的数据表值占4个BIT。
            */
            uint8_t port_table_num[4][128];

            /*
            差异表数据
            这里往下是100个BYTE是数据表的内容，是与主表有差异的数据表。
            两个BYTE(一个地址，一个数据)表示一个差异数据，共可以表示50个差异数据。
            一个差异表可以包含多个差异数据，每个差异表都从0X10地址开始，
            直到下一个0X10地址为下一个差异表的数据。
            */
            SETTINGS_difference_bits difference_table[100];
            // uint8_t difference_table[100];
        };
        uint8_t difference_bits[1];
    };
} SETTINGS_DATAX;

typedef struct {
    /***** Common Hex-editor Header *****/
    SETTINGS_HEADER config_header;
    /*****   User defined settings  *****/
    // SETTINGS_USER_HEADER user_header;
    SETTINGS_TRIM trim_info;
    SETTINGS_HARDWARE hardware;
    SETTINGS_CTRL ctrl[SETTINGS_PORT_NUM];
    /*****     Protocol settings    *****/
    SETTINGS_TYPEC typec;
    SETTINGS_PD pd;
    SETTINGS_DPDM dpdm;
    SETTINGS_AFCP afcp;
    SETTINGS_UFCS ufcs;
    SETTINGS_VOOC vooc;
    // SETTINGS_VFCP vfcp;
    // SETTINGS_TFCP tfcp;
    /*****      System settings     *****/
    SETTINGS_CHARGE charge[SETTINGS_PORT_NUM];
    SETTINGS_IICM iicm[2];
} SETTINGS;
typedef struct {
    SETTINGS settings;
    SETTINGS_PORT port[SETTINGS_PORT_NUM];
    SETTINGS_POWER power[SETTINGS_PORT_NUM];
    SETTINGS_PROTECT protect[SETTINGS_PORT_NUM];
    SETTINGS_NTC ntc[2];
    SETTINGS_IICS iics;
    SETTINGS_COMMON common;
    //SETTINGS_CAPACITY capacity;
    //SETTINGS_DISPLAY display;
    SETTINGS_KEY key;
    SETTINGS_OTHER other;
    SETTINGS_DATAX datax;
    uint8_t version[5];
} SETTINGS_IN_FLASH; /*****************************         END of GUI definition *****************************/

extern SETTINGS settings_in_ram;
extern const SETTINGS_IN_FLASH settings_in_rom;

void settings_get_data_group(uint8_t* input_port, uint8_t input_status);
void settings_covered_by_data_group(uint8_t data_group);
void settings_covered_by_iicm(uint8_t read_or_write, uint8_t addr, uint8_t num, uint8_t* data);
void power_allocation_ctrl_for_all_port(void);
void power_allocation_table_num_para(uint8_t id, uint8_t table_num);

#endif
