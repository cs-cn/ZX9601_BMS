#ifndef __TFCP_H__
#define __TFCP_H__

#include "config.h"
#include "types.h"

#define TFCP_SLAVE_ADDR   0x36 // I2C slave address = 0x1B << 1
#define TFCPD_CRC_SEED    0x07 // CRC8 seed = X8+X2+X+1
#define TFCPE_CRC_SEED    0x13 // CRC8 seed = X8+X4+X+1
#define REG_B2_VALID_VBUS 5500
#define REG_B2_VALID_IBUS 2200

#define TFCP_MAX_VOLTAGE  21000 // 11000
#define CC_COEFFICIENT    (1.1f)
#if TRANSSION_33W
#define TFCP_MAX_CURRENT 3300
#elif TRANSSION_45W
#define TFCP_MAX_CURRENT 4500
#elif TRANSSION_70W
#define TFCP_MAX_CURRENT 7000
#endif

#define TFCP_HV_HOLD_TIME           10  // dp dm pull up > 2V hold time 8ms  then deshort dp dm
#define TFCP_DP_PULL_DOWN_HOLD_TIME 3   // dp < VIL hold time 3ms then I2c comm
#define TFCP_EXIT_DEBOUNCE_TIME     100 // DP or DM < VIL
// p_tfcp_ctrl->reg_map bit value
#define A0_FW_Version               0x01 // v1.5
#define A0_FW_SubVersion            0x00 // 0x07
#define A0_Spec_Version             0x01 // 0x16
#define A0_HW_Version               0x00 // 0x13
#define A3_Year_H                   0x20
#define A3_Year_L                   0x23
#define A3_Month                    0x12 // 0x09
#define A3_Day                      0x22

#if TRANSSION_33W
#define A4_Po_MAX_H 0x01 // Po_MAX = 330*0.1W
#define A4_Po_MAX_L 0x4A
#elif TRANSSION_45W
#define A4_Po_MAX_H 0x01 // Po_MAX = 450*0.1W
#define A4_Po_MAX_L 0xC2
#elif TRANSSION_70W
#define A4_Po_MAX_H 0x02 // Po_MAX = 700*0.1W
#define A4_Po_MAX_L 0xBC
#endif

#if TRANSSION_33W
#define A5_Vo_MAX_H 0x2A // Vo_MAX = 11000mV
#define A5_Vo_MAX_L 0xF8
#elif TRANSSION_45W
#define A5_Vo_MAX_H 0x2A // Vo_MAX = 11000mV
#define A5_Vo_MAX_L 0xF8
#elif TRANSSION_70W
#define A5_Vo_MAX_H 0x52 // Vo_MAX = 21000mV
#define A5_Vo_MAX_L 0x08
#endif

#if TRANSSION_33W
#define A5_Io_MAX_H 0x0C // Io_MAX = 3300mA
#define A5_Io_MAX_L 0xE4
#elif TRANSSION_45W
#define A5_Io_MAX_H 0x11 // Io_MAX = 4400mA
#define A5_Io_MAX_L 0x94
#elif TRANSSION_70W
#define A5_Io_MAX_H 0x1B // Io_MAX = 7000mA
#define A5_Io_MAX_L 0x58
#endif

#define A6_Vo_MIN_H               0x0F // Vo_MIN = 4000mV
#define A6_Vo_MIN_L               0xA0
#define A6_Io_MIN_H               0x01 // Io_MIN = 300mA
#define A6_Io_MIN_L               0x2C
#define A8_OP_Mode                0x00000001
#define A8_RFC_Mode               0x00000002
#define A8_AC_Off                 0x00000004
#define A8_PS_Rdy                 0x00000008
#define A8_CRC_Error              0x00000010
#define A8_WDT_Timeout            0x00000020
#define A8_I2C_Timeout            0x00000040
#define A8_OVP                    0x00010000
#define A8_OTP                    0x00020000
#define A8_OTP1                   0x00040000
#define A8_UVP                    0x00080000
#define A8_OCP                    0x00100000
#define A8_IO_OVP                 0x00200000
#define B1_WDT_EN                 0x2
#define B2_Vset_default_H         0x14 // Vset default = 5300mV
#define B2_Vset_default_L         0xB4
#define B2_Iset_default_H         0x0B // Iset default = 3000mA
#define B2_Iset_default_L         0xB8
#define B3_WDT_default_H          0x27 // 10000
#define B3_WDT_default_L          0x10

#define REG_MAP_SIZE_X            18
#define REG_MAP_SIZE_Y            10

#define REG_MAP_SIZE              19
// tfcp reg_mapp bit name X
#define REG_VERSION_INFO          0  // 0xA0
#define REG_IC_VENDOR_INFO        1  // 0xA1
#define REG_TFCP_ID               2  // 0xA2
#define REG_DATE_CODE             3  // 0xA3
#define REG_MAX_POWER             4  // 0xA4
#define REG_MAX_VOL_CUR           5  // 0xA5
#define REG_MIN_VOL_CUR           6  // 0xA6
#define REG_READ_VOL_CUR          7  // 0xA7
#define REG_CHG_STATUS            8  // 0xA8
#define REG_TEMP                  9  // 0XA9
#define REG_SET_OUTPUT_CTRL       10 // 0xB0
#define REG_SET_TFCP_MODE0        11 // 0xB1
#define REG_SET_VOL_CUR           12 // 0xB2
#define REG_SET_WDT_CNT           13 // 0xB3
#define REG_E3                    14 //
#define REG_E4                    15 //
#define REG_SET_TEST_MODE_VOL_CUR 16 // 0xB5
#define REG_TFCP_MODEL            17 // 0x16
#define REG_TFCP_LED_SETTING      18 // 0xB7
// TFCP command received parameters
#define TFCP_CMD_DATA_LEN         8
#define TFCP_CMD_RW_PRFIX         0xB0
#define TFCP_CMD_R_PRFIX          0xA0
#define TFCP_CMD_R_LEN            2
#define TFCP_CMD_CURRENT_R        1
#define TFCP_CMD_CURRENT_W        2
#define TFCP_CMD_CURRENT_Er       0
#define TFCP_CMD_BYTE             0
#define TFCP_LENGTH_BYTE          1

#define CMD_SIZE_A0               4
#define CMD_SIZE_A1               4
#define CMD_SIZE_A2               8
#define CMD_SIZE_A3               4
#define CMD_SIZE_A4               2
#define CMD_SIZE_A5               4
#define CMD_SIZE_A6               4
#define CMD_SIZE_A7               4
#define CMD_SIZE_A8               4
#define CMD_SIZE_A9               2
#define CMD_SIZE_B0               1
#define CMD_SIZE_B1               1
#define CMD_SIZE_B2               4
#define CMD_SIZE_B3               2

#define CMD_SIZE_B5               4
#define CMD_SIZE_16               1

#define CMD_SIZE_B7               1
#define CMD_SIZE_E3               5
#define CMD_SIZE_E4               4

#define MAX_CMD_SIZE              8
struct tfcp_reg_map {
    uint8_t cmd;
    uint8_t size;
    uint8_t data[MAX_CMD_SIZE];
};

#if 0
struct tfcp_reg_map_byte {
    uint8_t cmd;
    uint8_t size;
    uint8_t data;
};

struct tfcp_reg_map_word {
    uint8_t cmd;
    uint8_t size;
    uint16_t data;
};

struct tfcp_reg_map_4_byte {
    uint8_t cmd;
    uint8_t size;
    uint32_t data;
};

struct tfcp_reg_map_8_byte {
    uint8_t cmd;
    uint8_t size;
    uint64_t data;
};

struct tfcp_reg_map {
    struct tfcp_reg_map_4_byte  version_info;
    struct tfcp_reg_map_4_byte  ic_vendor_info;
    struct tfcp_reg_map_8_byte  tfcp_id;
    struct tfcp_reg_map_4_byte  date_code;
    struct tfcp_reg_map_word    max_power;
    struct tfcp_reg_map_4_byte  max_vol_cur;
    struct tfcp_reg_map_4_byte  min_vol_cur;
    struct tfcp_reg_map_4_byte  read_vol_cur;
    struct tfcp_reg_map_4_byte  chg_status;
    struct tfcp_reg_map_word    temp;
    struct tfcp_reg_map_byte    set_output_ctrl;
    struct tfcp_reg_map_byte    set_tfcp_mode0;
    struct tfcp_reg_map_4_byte  set_vol_cur;
    struct tfcp_reg_map_word    set_wdt_cnt;

    struct tfcp_reg_map_4_byte  set_test_mode_vol_cur;
    struct tfcp_reg_map_byte    tfcp_model;
    struct tfcp_reg_map_byte    led_setting;
    struct tfcp_reg_map_8_byte  e3;
    struct tfcp_reg_map_4_byte  e4;
};
#endif

typedef struct {
    uint8_t cmd_data[TFCP_CMD_DATA_LEN]; // cmd, length, data
    uint8_t crc_length;                  // length of cmd+length+data
    uint8_t crc;
    uint8_t current_rw;
} Struct_tfcp_cmd;

typedef struct tfcp_ctrl {
    uint8_t tfcp_valid;
    uint8_t cccv_flag;
    volatile uint16_t wdt_tick16_1ms;
    volatile uint16_t psready_tick16_1ms;
    // uint8_t reg_map[REG_MAP_SIZE_X][REG_MAP_SIZE_Y];
    struct tfcp_reg_map reg_map[REG_MAP_SIZE];
    Struct_tfcp_cmd cmd_buffer;
    uint16_t vbus_request_mv;
    uint16_t ibus_request_ma;
    uint8_t mode;
    uint8_t test_mode;
    uint16_t tfcp_jump_tick_1ms;
    uint16_t tfcp_18w_tick_1ms;
    uint16_t tfcp_exit_tick_1ms;
    uint16_t block_mosfet_1ms;
    void (*out_process)(void);
} Struct_tfcp_ctrl;

enum {
    TFCP_MODEL_D_CRC07,
    TFCP_MODEL_E_CRC13,
};

enum {
    CV_MODE,
    CC_MODE,
};

enum {
    // TFCP_REGMAP_INDEX_REG,
    // TFCP_REGMAP_INDEX_SIZE,
    TFCP_REG_BIT0_7,
    TFCP_REG_BIT8_15,
    TFCP_REG_BIT16_23,
    TFCP_REG_BIT24_31,
};

void tfcp_out_init(void);
void tfcp_out_deinit(void);
void tfcp_set_status(Struct_tfcp_ctrl* p_tfcp_ctrl, uint32_t status);
void tfcp_reset_status(Struct_tfcp_ctrl* p_tfcp_ctrl, uint32_t status);

// Struct_tfcp_ctrl * p_tfcp_ctrl;
extern Struct_tfcp_ctrl* p_tfcp_ctrl;

#endif
