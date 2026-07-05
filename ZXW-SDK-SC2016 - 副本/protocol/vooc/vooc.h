#ifndef __VOOC_PROTOCOL_H__
#define __VOOC_PROTOCOL_H__

#include "types.h"

/**************************** VOOC Definition ****************************/
/**
 * VOOC帧结构：
 * HEADER + T0 + T1 + T2 + T3 + T4  +  HEADER + R0 + R1 + R2 + R3 + R4 + R5 + R6
 * (3bits)     +    (5bits)         +  (3bits)   +   (7bits)
 * 命令编号     T0  T1  T2  T3  T4                      R0 ~ R6 回复
 * CMD_1        0   0   0   1   0       1111111:手机请求更改输出电流，other：Vbat=(R0~R6)*10+3404mV
 * CMD_2        0   0   1   0   0       R1R2=00：无效， R1R2=01：vbus偏低， R1R2=10：vbus偏高， R1R2=11：vbus合适
 * CMD_3        0   0   1   1   0       手机请求电流 = (R0~R6)*100mA
 * CMD_4        0   1   0   0   0       R0=0:不同意快充， R0=1：同意快充， 手机阻抗=(R1~R6)*5mΩ
 * CMD_5        0   1   0   1   0       R1R2=01：OK， R1R2=Other：ERR
 * CMD_6        0   1   1   0   0       R6=0；退出powerbank模式， R6=1；维持powerbank模式 (最大电流充电)
 * CMD_7        0   1   1   1   0       Reserved
 * CMD_8        1   0   0   0   0       Reserved
 * CMD_9        1   0   0   1   0       Reserved
 * CMD_A        1   0   1   0   0       R1R2R3=000：手机快充模式， R1R2R3=001：充电宝模式， R0必须回复0
 * CMD_B        1   0   1   1   0       Reserved
 * CMD_C        1   1   0   0   0       与手机进行加密校验
 * CMD_D        1   1   0   1   0       询问手机充电曲线
 */
#define VOOC_CMD_C0                     (0x02)  // CMD_GET_BATT_VOL
#define VOOC_CMD_C1                     (0x04)  // CMD_IS_VUBS_OK
#define VOOC_CMD_C2                     (0x06)  // CMD_ASK_CURRENT_LEVEL
#define VOOC_CMD_C3                     (0x08)  // CMD_ASK_FASTCHG_ORNOT
#define VOOC_CMD_C4                     (0x0A)  // CMD_TELL_MODEL
#define VOOC_CMD_C5                     (0x0C)  // CMD_TELL_PB_CURRENT
#define VOOC_CMD_C6                     (0x14)  // CMD_ASK_AP_STATUS
#define VOOC_CMD_C7                     (0x18)  // CMD_IDENTIFICATION
#define VOOC_CMD_C8                     (0x1A)  // CMD_ASK_BAT_MODEL
#define VOOC_CMD_C9                     (0x12)  // CMD_TELL_USB_BAD

#define VOOC_CMD_GET_BATT_VOL           (0x01)  // CMD_1
#define VOOC_CMD_IS_VUBS_OK             (0x02)  // CMD_2
#define VOOC_CMD_ASK_CURRENT_LEVEL      (0x03)  // CMD_3
#define VOOC_CMD_ASK_FASTCHG_ORNOT      (0x04)  // CMD_4
#define VOOC_CMD_TELL_MODEL             (0x05)  // CMD_5
#define VOOC_CMD_TELL_PB_CURRENT        (0x06)  // CMD_6
#define VOOC_CMD_TELL_FW_VERSION        (0x07)  // CMD_7
#define VOOC_CMD_ASK_UPDATE_ORNOT       (0x08)  // CMD_8
#define VOOC_CMD_TELL_USB_BAD           (0x09)  // CMD_9
#define VOOC_CMD_ASK_AP_STATUS          (0x0A)  // CMD_A
#define VOOC_CMD_ASK_CUR_UPDN           (0x0B)  // CMD_B
#define VOOC_CMD_IDENTIFICATION         (0x0C)  // CMD_C
#define VOOC_CMD_ASK_BAT_MODEL          (0x0D)  // CMD_D
#define VOOC_CMD_MAX                    (0x0D)  // MAX

#define VOOC_T0_BIT                     (BIT(4))
#define VOOC_T1_BIT                     (BIT(3))
#define VOOC_T2_BIT                     (BIT(2))
#define VOOC_T3_BIT                     (BIT(1))
#define VOOC_T4_BIT                     (BIT(0))
#define VOOC_TX_MASK                    (0x1F)

#define VOOC_R0_BIT                     (BIT(6))
#define VOOC_R1_BIT                     (BIT(5))
#define VOOC_R2_BIT                     (BIT(4))
#define VOOC_R3_BIT                     (BIT(3))
#define VOOC_R4_BIT                     (BIT(2))
#define VOOC_R5_BIT                     (BIT(1))
#define VOOC_R6_BIT                     (BIT(0))
#define VOOC_RX_RES_MASK                (0x3F)
#define VOOC_RX_HEADER_MASK             (0x380)
#define VOOC_RX_MASK                    (0x7F)

#define VOOC_VBUS_HIGH                  (VOOC_R1_BIT)
#define VOOC_VBUS_LOW                   (VOOC_R2_BIT)
#define VOOC_VBUS_OK                    (VOOC_R1_BIT|VOOC_R2_BIT)

#define VOOC_MAX_RES        (250)  //mohm
#define VOOC_INIT_VOL       (5100) //mV
#define VOOC_INIT_CUR       (3000) //mA
#define VOOC2_DEF_VOL       (5250) //mV
#define VOOC2_DEF_CUR       (2000) //mA
#define VOOC4_DEF_VOL       (4100) //mV
#define VOOC4_DEF_CUR       (1000) //mA
#define SVOOC_DEF_VOL       (8000) //mV
#define SVOOC_DEF_CUR       (3000) //mA
#define PB_DEF_VOL          (5250) //mV
#define PB_DEF_CUR          (6000) //mA

#define VOOC2_MAX_CUR       (4000) //mA
#define VOOC4_MAX_CUR       (6000) //mA
#define SVOOC_MAX_CUR       (6500) //mA
#define SVOOC_P_MAX_CUR     (7300) //mA

#define VOOC_TH_I1          (250)  //mA
#define VOOC_TH_I2          (2000) //mA
#define VOOC_TH_I3          (3000) //mA
#define VOOC_TH_V4          (4316) //mV
#define VOOC_TH_V5          (4300) //mV

#define VOOC_T1             (400)  // <1000 ms
#define VOOC_T2             (2600) // 2000 ~ 5000ms
#define VOOC_T3             (100)  // <200 ms
#define VOOC_T4             (3000) // <5000 ms
#define VOOC_T5             (300)  // <500 m

#define VOOC_RESET_TIME     (800)

#define VOOC_VBUS_STEP      (80)   //mV

#define VOOC_DET_IMON       (1000) //mA
#define VOOC_DET_TIME       (4000) //ms

#define VOOC_VOL_BOUND_L    (3000) //mV
#define VOOC_VOL_BOUND_H    (5000) //mV
#define SVOOC_VOL_BOUND_L   (6000) //mV
#define SVOOC_VOL_BOUND_H   (9000) //mV

#define VOOC_CC_VOLTAGE     (5500) //mV
#define SVOOC_CC_VOLTAGE    (10000)//mV
#define SVOOC_P_CC_VOLTAGE  (11000)//mV

#define VOOC_RES_COMP       (0)   //mohm

//vooc版本和其对应的编号
#define VOOC2_HEADER        (0x05) // 0b101
#define VOOC4_HEADER        (0x03) // 0b011
#define SVOOC_HEADER        (0x04) // 0b100

#define VOOC_TIMER           (1000)


enum vooc_power_type {
    VOOC_20W = 0,           // VOOC2
    VOOC_30W = 1,           // VOOC4
    SVOOC_33W = 2,          // SVOOC
    SVOOC_50W = 3,          // SVOOC
    SVOOC_65W = 4,          // SVOOC
    SVOOC_P_67W = 5,        // SVOOC+
    SVOOC_P_80W = 6,        // SVOOC+
    SVOOC_P_100W = 7,       // SVOOC+
};

enum cable_type {
    VOOC_CABLE_A = 0,
    VOOC_CABLE_C = 1
};

enum vooc_out_state {
    CMD_0_DEFAULT = 0,            //0
    CMD_1_GET_BATT_VOL,           //1
    CMD_2_CHECK_VUBS_OK,          //2
    CMD_3_ASK_CURRENT_LEVEL,      //3
    CMD_4_ASK_FASTCHG_OR_NOT,     //4
    CMD_5_TELL_MODEL,             //5
    CMD_6_TELL_PB_CURRENT,        //6
    CMD_7_TELL_FW_VERSION,        //7
    CMD_8_ASK_UPDATE_ORNOT,       //8
    CMD_9_TELL_USB_BAD,           //9
    CMD_A_ASK_AP_STATUS,          //10
    CMD_B_ASK_CUR_UPDN,           //11
    CMD_C_IDENTIFICATION,         //12
    CMD_D_ASK_BAT_MODEL,          //13
    ERROR_RECOVERY = 0xFF         //0xFF
};

enum vooc_phy_state {
    PHY_IDLE = 0,
    PHY_SENDING,
    PHY_WAITTING_CLK,
    PHY_RECEIVING,
    PHY_TRANS_DONE
};

enum vooc_phy_time_idx {
    TIMER_DET_20US,
    TIMER_DET_40US,
    TIMER_DET_400US,
    TIMER_DET_3MS,
    TIMER_DET_MAX,
};

enum vooc_trigger_type {
    VOOC_TRIGGER_NULL,
    VOOC_TRIGGER_TIMER,
    VOOC_TRIGGER_LOOP,
};

struct vooc_phy_config {
    uint8_t reserve1            :1;
    uint8_t vooc_cable_type     :1; // 0:A, 1:C
    uint8_t vooc_cable_a_mask   :1;
    uint8_t vooc_cable_c_mask   :1;
    uint8_t vooc_id_pin_index   :1;
    uint8_t vooc_power_type     :3;

    uint8_t vooc_adaptor_id;
    uint8_t vooc_res_sign;
    uint8_t vooc_res_comp;
    uint8_t vooc_rx_clk_pos_th;
    uint8_t vooc_msg_delay[VOOC_CMD_MAX];
    uint16_t vooc_phy_timer[TIMER_DET_MAX];
};

union vooc_flag {
    uint8_t phy_en      : 1;
    uint8_t inited      : 1;
    uint8_t rx_pkt      : 1;
    uint8_t tx_pkt      : 1;
    uint8_t wdt_expired : 1;
    uint8_t rx_seq      : 1;
    uint8_t tx_seq      : 1;
    uint8_t rst_cause   : 1;
};

struct vooc_phy_ctrl {
    uint16_t t1; // SEQ T1
    uint16_t t2; // SEQ T2
    uint16_t t3; // SEQ T3
    uint16_t t4; // SEQ T4
    uint16_t t5; // CLK Low time
    uint16_t t6; // CLK High time
    uint16_t t7; // CLK High time
};

struct vooc_cable {
    bool (*cable_detect_a) (uint8_t id);
    bool (*cable_detect_c) (uint8_t id);
};


struct vooc_port_s {
    bool enable;
    uint8_t dpdm_id;
    int8_t timer_id;
    uint8_t state;
    volatile union vooc_flag flag;
    uint16_t tick;

    //common
    enum vooc_trigger_type last_type;
    uint8_t header;

    //tx msg
    uint8_t tx_data;
    volatile uint16_t tx_tick;
    uint16_t tx_msg_delay;

    //rx msg
    volatile uint16_t rx_tick;
    volatile uint16_t rx_data;
    
    // 手机传回的电压、电流曲线
    uint8_t vol_curve[8];
    uint8_t cur_curve[8];
    uint8_t curve_num;
    uint8_t curve_index;
    uint8_t curve_count;
    uint8_t true_index;

    // 线缆检测 flag
    uint8_t cable_authen_done;

    // 加密校验相关变量
    uint8_t verify_code[4];
    uint8_t step_index;
    uint8_t verify_done;
    uint8_t vooc_request_retry_count;

    // 协议电压、电流信息
    uint16_t vbus_mv;
    uint16_t vbus_target;
    uint16_t ibus_ma;
    uint16_t ibus_limit;
    uint16_t vooc_ireq;
    uint16_t vooc_vbat_mv;
    uint16_t *vooc_vmon_mv;
    uint16_t *vooc_imon_ma;

    // 线缆阻抗检测 (mohm)
    uint16_t vooc_res_val;
    uint16_t vooc_init_res;
    uint16_t vooc_res_avg;

    uint16_t low_cur_tick;
    uint16_t error_tick;

    uint8_t vooc_stable_count;

    volatile enum vooc_phy_state phy_state;

    struct vooc_cable cable_det_cb;
};

extern struct vooc_port_s vooc_port[VOOC_NUM];

static inline uint8_t vooc_path_check(uint8_t id) {
#if defined(SC2006)
    // DPDM0   <----> UFCS0
    // DPDM1/2 <----> UFCS1
    return id >= VOOC_NUM ? (VOOC_NUM - 1) : id;
#elif defined(SC2016)
    // DPDM0/3 <----> UFCS0
    // DPDM1/2 <----> UFCS1
    return id >= VOOC_NUM ? (VOOC_NUM - 1) : id;
#else
    #error "Chip Select Error !!!"
#endif
}

static inline bool vooc_id_check(uint8_t dpdm_id,uint8_t id) {
    if(vooc_port[id].dpdm_id != dpdm_id || vooc_port[id].enable == false)
        return false;
    else
        return true;
}

typedef enum {
    VOOC_BUS,
    VOOC_VMON,
    VOOC_IMON,
    VOOC_MAX_PDO,
} VOOC_INFO;

bool vooc_out_detect(uint8_t dpdm_id);
void vooc_deinit(uint8_t dpdm_id);
void vooc_out_init(uint8_t dpdm_id);
void vooc_out_main(uint8_t dpdm_id);
void vooc_set_info(uint8_t id, VOOC_INFO info, uint32_t value);
uint32_t vooc_get_info(uint8_t id, VOOC_INFO info);

#endif
