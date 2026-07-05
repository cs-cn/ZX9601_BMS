#ifndef __UFCS_TRANSFER_H__
#define __UFCS_TRANSFER_H__

#include "types.h"

#define UFCS_PHY_PORT_MAX 2 //UFCS_NUM

#define UFCS_UART_TX_FIFO_INIT_CNT 1
#define UFCS_UART_TX_ACK_CNT 5
#define UFCS_SINK_HADSHAKE_RETRY 3

/*
*** Message from host to firmware
--|      Buffer[0]: Header high
--|      Buffer[1]: Header low
--|      Buffer[2]: Command type 1 byte
--|      Buffer[3]: Data len, 1 bytes
--|      Buffer[4:N]: Data area, N bytes
--|      Buffer[N+1]: crc8,1 bytes


*** response message from firmware to host
--|      Buffer[0]: Header high
--|      Buffer[1]: Header low
--|      Buffer[2]: Command type 1 byte
--|      Buffer[3]: Data len, 1 bytes
--|      Buffer[4:N]: Data area, N bytes
--|      Buffer[N+1]: crc8,1 bytes
*/

#define UFCS_COM_DATA_HEADER_POS    0
#define UFCS_COM_DATA_CMD_TYPE_POS  2 // command ID
#define UFCS_COM_DATA_DATA_SIZE_POS 3 // data length pos
#define UFCS_COM_DATA_DATA_POS      4

#define UFCS_COM_PREAMBLE_AA_LEN    1
#define UFCS_COM_HEADER_LEN         2 // sof length 1 byte
#define UFCS_COM_CMD_ID_LEN         1 // command ID is 1 byte
#define UFCS_COM_VENDER_ID_LEN      2 // vender ID is 2 byte
#define UFCS_COM_DATA_SIZE_LEN      1 // data size is 1 bytes
#define UFCS_COM_CRC_LEN            1 // crc8 word is 1 bytes

#define UFCS_COM_FIXED_FIELD_LEN    (UFCS_COM_HEADER_LEN + UFCS_COM_CMD_ID_LEN + UFCS_COM_CRC_LEN)
#define UFCS_COM_FIXED_VENDER_LEN   (UFCS_COM_HEADER_LEN + UFCS_COM_VENDER_ID_LEN + UFCS_COM_CRC_LEN)

#define UFCS_MAX_COMM_BUFFER_SIZE   62
#define UFCS_MAX_MESSAGE_SIZE       (UFCS_COM_PREAMBLE_AA_LEN + UFCS_COM_FIXED_VENDER_LEN + UFCS_COM_DATA_SIZE_LEN + UFCS_MAX_COMM_BUFFER_SIZE)

#define UFCS_DATE_LENGTH_BLANK      0

#define UFCS_COM_SOF                0xAA

#define UFCS_VER                    0x09 //1.2

// 数据包组合
#define SET_HEADER_ID(id)                                              SWAP16(id << 9)

#define UFCS_HEADER(addr, id, type)                                    ((type) | (UFCS_VER << 3) | ((id) << 9) | ((addr) << 13))

#define UFCS_SEND_ACK_HEADER(addr, id, type)                           (type | (UFCS_VER << 3) | (id << 9) | (addr << 13))

#define DATA_REQUEST(cur, vol, mode_id)                                (cur | (vol << 16) | (mode_id << 60))

#define DATA_SOURCE_INFO(cur, vol, usb_temp, dev_temp)                 (cur | (vol << 16) | (usb_temp << 32) | (dev_temp << 40))

#define DATA_SINK_INFO(cur, vol, usb_temp, cell_temp)                  (cur | (vol << 16) | (usb_temp << 32) | (cell_temp << 40))

#define DATA_CABLE_INFO(max_cur, max_vol, ohm, cable_id, vender_id)    (max_cur | (max_vol << 8) | (ohm << 16) | (cable_id << 32) | (vender_id << 48))

#define DATA_DEVICE_INFO(soft_ver, hard_ver, ic_vender_id, dev_vender) (soft_ver | (hard_ver << 16) | (ic_vender_id << 32) | (dev_vender << 48))

// cap data message
#define DATA_OUT_CAP(min_cur, max_cur, min_vol, max_vol, min_step, step_cur, mode_id) \
    (min_cur | (max_cur << 8) | (min_vol << 24) | (max_vol << 40) | (min_step << 56) | (step_cur << 57) | (mode_id << 60))

// power change swap
#define SWAP_POWER_CHANGE(value) ((value & 0x00ff0000) >> 16) | (value & 0x0000ff00) | ((value & 0x000000ff) << 16)

// general
#define GENERAL_VOL_CUR_ENCODE(val) (val / 10)
#define GENERAL_VOL_CUR_DECODE(val) (val * 10)

// header 解析
#define UFCS_HEADER_ADDR(header) (header >> 13)
#define UFCS_HEADER_ID(header)   ((header >> 9) & 0x0F)
#define UFCS_HEADER_VER(header)  ((header >> 3) & 0x3F)
#define UFCS_HEADER_TYPE(header) (header & 0x07)

#define UFCS_CAP_IDX(idx)        (idx + 1)

// timer
#define tDet1                2 // 1.5 ~ 2.5ms
#define tDet2                8 // 5 ~ 8ms
#define tDet3                2
#define tDet4                8
#define tDpDet               13
#define tWaitPing            120
#define tDataRoleSwitch      1

#define tACKReceive          10
#define tACKtransmit         1
#define tSenderResponse_ufcs 50
#define tReceiverRespone     40
#define tPowerSupply         550
#define tCableInfoRespone    1200
#define tRestartTrans        1085
#define tCableTrans          1000
#define tFrameReceive        700

#define tResetCable          1000
#define tResetSource         2000
#define tResetSink           2000

#define tPowerChangeInter    1000

#define tTxDelay             7
#define tExitDelay           4
#define tReack               4

#define tDetUnattach         2

#define tRequestGep          400

// counter
#define MSG_NUMBER_MAX_COUNT 15
#define MSG_RETRY_MAX_COUNT  4

#define UFCS_TIMER           (100)
#define tResetCableCnt       (tResetCable / UFCS_TIMER)
#define tResetSourceCnt      (tResetSource / UFCS_TIMER)
#define tResetSinkCnt        (tResetSink / UFCS_TIMER)

#define UFCS_DETECT_TIMEOUT_CNT     (14000 / UFCS_TIMER)
#define UFCS_HARDRESET_CNT          (1900 / UFCS_TIMER)
#define UFCS_CABLERESET_MIN_CNT     (1000 / UFCS_TIMER)
#define UFCS_CABLERESET_MAX_CNT     (1500 / UFCS_TIMER)
#define UFCS_BIT_INTERVAL_CNT       (700 / UFCS_TIMER)

//比直接使用宏定义节省44byte
static uint16_t swap16(uint16_t val) {
    return SWAP16(val);
};

static uint32_t swap32(uint32_t val) {
    return SWAP32(val);
};

static uint64_t swap64(uint64_t val) {
    return SWAP64(val);
};

enum ret_status {
    RET_SUCCESS,
    RET_PENDING,
    RET_DEV_BUSY,
    RET_TIMEOUT,
    RET_INVALID_BAUD,
    RET_INVALID_HEADER,
    RET_INVALID_TPYE,
    RET_INVALID_ADDR,
    RET_INVALID_ID,
    RET_INVALID_COMMAND,
    RET_INVALID_PARAMETER,
    RET_NOT_INITIALIZED,
    RET_ALREADY_INITIALIZED,
    RET_BUFFER_TOO_SMALL,
    RET_BUFFER_TOO_LONG,
    RET_DATA_DISCARD,
    RET_NOT_SUPPORT,
    RET_NON_FEEDBACK,
    RET_DELAY_FEEDBACK,
    RET_CRC_ERROR,
    RET_CRC_ERROR_AND_NAK,
    RET_REFUSE_NOT_DEFINE,          // sink resp:refuse+reason
    RET_REFUSE_NOT_SUPPORT,         // sink resp:refuse+reason
    RET_REFUSE_DEV_BUSY,            // sink resp:refuse+reason
    RET_REFUSE_VOL_OR_CUR_OVERFLOW, // sink resp:refuse+reason
    RET_REFUSE_OTHER,
    RET_ACK_DELAY,
    RET_EXIT,
};

// header
enum ufcs_msg_addr {
    HEAD_ADDR_SOURCE = 1,
    HEAD_ADDR_SINK = 2,
    HEAD_ADDR_CABLE = 3,
    HEAD_ADDR_MAX,
};

enum ufcs_msg_type {
    HEAD_TYPE_CTRL = 0,
    HEAD_TYPE_DATA = 1,
    HEAD_TYPE_VENDER = 2,
    HEAD_TYPE_MAX,
};

/* ctrl message type */
enum ufcs_ctrl_msg {
    UFCS_CTRL_PING,
    UFCS_CTRL_ACK,
    UFCS_CTRL_NCK,
    UFCS_CTRL_ACCEPT,
    UFCS_CTRL_SOFT_RESET,
    UFCS_CTRL_POWER_READY,
    UFCS_CTRL_GET_SOURCE_CAP,
    UFCS_CTRL_GET_SOURCE_INFO,
    UFCS_CTRL_GET_SINK_INFO,
    UFCS_CTRL_GET_CABLE_INFO,
    UFCS_CTRL_GET_DEVICE_INFO,
    UFCS_CTRL_GET_ERROR_INFO,
    UFCS_CTRL_DETECT_CABLE_INFO,
    UFCS_CTRL_START_CABLE_DETECT,
    UFCS_CTRL_END_CABLE_DETECT,
    UFCS_CTRL_EXIT_UFCS_MODE,
    UFCS_CTRL_GET_SINK_INFO_EXT,
    UFCS_CTRL_MAX,
};

/* Data message type */
enum ufcs_data_msg {
    UFCS_DATA_UNUSED,
    UFCS_DATA_OUTPUT_CAP,
    UFCS_DATA_REQUEST,
    UFCS_DATA_SOURCE_INFO,
    UFCS_DATA_SINK_INFO,
    UFCS_DATA_CABLE_INFO,
    UFCS_DATA_DEVICE_INFO,
    UFCS_DATA_ERROR_INFO,
    UFCS_DATA_CONFIG_WATCHDOG,
    UFCS_DATA_REFUSE,
    UFCS_DATA_VERIFY_REQUEST,
    UFCS_DATA_VERIFY_RESPONSE,
    UFCS_DATA_POWER_CHANGE,
    UFCS_DATA_SINK_INFO_EXT,
    UFCS_DATA_TEST_REQUEST = 0xFF,
    UFCS_DATA_MAX,
};

typedef struct {
    uint8_t sof; /* Start Of Frame  */
    uint16_t header;
    uint8_t command; /* command         */
} __attribute__((packed)) ufcs_ctrl_msg_s;

typedef struct {
    uint8_t sof; /* Start Of Frame  */
    uint16_t header;
    uint8_t command; /* command         */
    uint8_t len;
    uint8_t buf[UFCS_MAX_COMM_BUFFER_SIZE]; /* data buffer     */
} __attribute__((packed)) ufcs_data_msg_s;

typedef struct {
    uint8_t sof; /* Start Of Frame  */
    uint16_t header;
    uint16_t vid;
    uint8_t len;
    uint8_t buf[UFCS_MAX_COMM_BUFFER_SIZE]; /* data buffer     */
} __attribute__((packed)) ufcs_vender_msg_s;

union ufcs_comm_msg {
    ufcs_ctrl_msg_s ctrl;
    ufcs_data_msg_s data;
    ufcs_vender_msg_s vender;
    uint8_t stream[UFCS_MAX_MESSAGE_SIZE];
};

enum ufcs_rx_state {
    UFCS_RX_STATE_SOF = 0,
    UFCS_RX_STATE_DATA,
};

enum ufcs_tx_rx_packet_state {
    UFCS_TX_RX_PACKET_IDLE,
    UFCS_TX_RX_PACKET_BUSY,
};

enum ufcs_ack_type {
    MSG_ACK_NULL,
    MSG_ACK,
    MSG_NACK,
};

enum ufcs_msg_exchange {
    MSG_EXCHANGE_INIT,
    MSG_EXCHANGE_TX_DELAY,
    MSG_EXCHANGE_SEND,
    MSG_EXCHANGE_REACK,
    MSG_EXCHANGE_CHECK,
    MSG_EXCHANGE_WAIT,
};

enum ufcs_msg_exchange_ret {
    MSG_RESULT_PENDING,
    MSG_RESULT_ACK,
    // MSG_RESULT_NAK,
    MSG_RESULT_ACK_TIMEOUT,
    MSG_RESULT_DATA_READY,
    MSG_RESULT_DATA_REFUSE,
    MSG_RESULT_DATA_TIMEOUT,
    MSG_RESULT_INVALID_PARAM,
    MSG_RESULT_EXIT, // 硬件复位信号的返回值
};

enum dpdm_isr_type {
    UFCS_DPDM_ISR_INIT,
    UFCS_DPDM_ISR_HANDSHAKE,
    UFCS_DPDM_ISR_HARDRESET,
};

enum ufcs_timer_isr_type {
    UFCS_TIMER_ISR_NULL,
    UFCS_TIMER_ISR_SEC_DETECT,
    UFCS_TIMER_ISR_SNK_HANDSHAKE,
    UFCS_TIMER_ISR_SEND_HARDRESET,
    UFCS_TIMER_ISR_HARDRESET_CHECK,
    UFCS_TIMER_ISR_FRAME_INTERVEL,
};

enum hard_reset_check {
    HARD_RESET_IDLE,
    HARD_RESET_CHECK,
    HARD_RESET_RECV,
};

enum hard_reset_send{
    HARD_RESET_INIT,
    HARD_RESET_DELAY,
    HARD_RESET_EXIT
};

enum hard_reset_type {
    HARD_RESET_NULL,
    HARD_RESET_SINK,
    HARD_RESET_CABLE,
};

enum handshake_result {
    HANDSHAKE_PENDING,
    HANDSHAKE_NOT_INIT,
    HANDSHAKE_TIMEOUT,
    HANDSHAKE_SUCCESS,
};

enum ufcs_tx_isr_type {
    UFCS_TX_STATE_NULL,
    UFCS_TX_STATE_INIT,
    UFCS_TX_STATE_ING,
    UFCS_TX_STATE_EXIT,
};

enum ufcs_trigger_type {
    UFCS_TRIGGER_NULL,
    UFCS_TRIGGER_DATA_READY,
    UFCS_TRIGGER_HEARTBEAT,
    UFCS_TRIGGER_LOOP,
};

enum ufcs_retry_ack_type {
    RETRY_ACK_NULL,
    RETRY_ACK_AFTER_RETRY_MSG,
    RETRY_ACK_AFTER_RECV_ACK,
};

struct ufcs_trans_flag_s {
    uint8_t hand_shake_ready;
    uint8_t hand_shake_fail ;
    uint8_t recv_cable_hardreset;
    uint8_t recv_src_hardreset;
    uint8_t rx_busy;
    uint8_t rx_ack_type;
    uint8_t tx_busy;
    uint8_t retry_ack;
    uint8_t hard_reset_check; // 检测是否收到硬件复位信号
    uint8_t hard_reset_type; // 1 = sink hardreset,2 = cable hardreset
};

typedef union ufcs_comm_msg* (*reply_msg_callback)(uint8_t id,void* args);

struct ufcs_transfer_s {
    // basic
    bool enable;
    uint8_t dpdm_id;
    uint8_t timer_id;
    bool is_src;
    
    uint16_t cal_baud;
    volatile enum ufcs_msg_exchange transfer_state;
    uint8_t bit_interval_tick;
	
    // msg
    enum ufcs_msg_type msg_type; // ctrl/data
    uint16_t msg_cmd;            // resp cmd index
    // uint8_t expected_msg_id;
    uint8_t msg_try_count;
    
    //common
    volatile struct ufcs_trans_flag_s flag;
    volatile enum ufcs_timer_isr_type timer_isr_state;
    volatile uint8_t timer_trigger_tick;
    volatile uint16_t timer_isr_tick;
    
    //rx msg
    volatile enum ufcs_rx_state rx_state;
    volatile uint16_t rx_length;
    volatile uint16_t rx_isr_tick;
    
    //tx msg
    volatile uint8_t tx_fifo_pos;
    volatile uint16_t tx_length;
    uint16_t tx_msg_tick;
    uint16_t tx_delay_tick;

    //src handshake detect
    volatile uint8_t src_detect_state;
    volatile uint8_t src_detect_count;
    volatile uint16_t src_detect_tick;
    uint8_t src_dm_edge_last;

#if UFCS_IN
    //sink handshake detect
    volatile uint8_t snk_detect_state;
    volatile uint16_t snk_detect_tick;
    volatile uint8_t snk_retry_count;
    volatile uint8_t snk_edge_count;
    volatile uint8_t snk_detect_count;
#endif

    //send hardreset
    volatile enum hard_reset_send reset_state;
    volatile uint16_t send_reset_tick;
    volatile uint16_t send_reset_delay;

    //recv hardreset
    volatile uint16_t recv_reset_tick;

    uint8_t msg_send_id;
    uint8_t msg_recv_id;

    union ufcs_comm_msg resp_msg; // 接收数据帧
    union ufcs_comm_msg send_msg; // 发送数据帧

    bool test_req_enable;//for ufcs认证
};

extern struct ufcs_transfer_s ufcs_trans[UFCS_PHY_PORT_MAX];


static inline uint8_t ufcs_path_check(uint8_t id) {
#if defined(SC2006)
    // DPDM0   <----> UFCS0
    // DPDM1/2 <----> UFCS1
    return (id != 0);
#elif defined(SC2016)
    // DPDM0/3 <----> UFCS0
    // DPDM1/2 <----> UFCS1
    return (id != 0 && id != 3);//port 1 or 2 == UFCS1
#else
    #error "Chip Select Error !!!"
#endif
}

static inline bool ufcs_id_check(uint8_t dpdm_id,uint8_t id) {
    if(ufcs_trans[id].dpdm_id != dpdm_id || ufcs_trans[id].enable == false)
        return false;
    else
        return true;
}

static inline void ufcs_timer_isr_state_reset(uint8_t id) {
    ufcs_trans[id].timer_trigger_tick = 0;
    ufcs_trans[id].timer_isr_state = UFCS_TIMER_ISR_HARDRESET_CHECK;
}

void ufcs_src_uart_init(uint8_t id,uint8_t dpdm_id,pFuncId isr_func);
void ufcs_snk_uart_init(uint8_t id,uint8_t dpdm_id,pFuncId isr_func);

void ufcs_rx_parse_reset(uint8_t id);
void ufcs_phy_state_reset(uint8_t id);

void ufcs_send_hardreset(uint8_t id,enum hard_reset_type type);
bool ufcs_hard_reset_check(uint8_t id);
bool ufcs_unattached_detect(uint8_t id,uint16_t rx_time_span);

void ufcs_uart_irq_server(uint8_t id);

enum ret_status ufcs_send_msg(uint8_t id,union ufcs_comm_msg* p_send_msg);
enum ret_status ufcs_check_rx_msg(uint8_t id,union ufcs_comm_msg* p_resp_msg);

bool ufcs_rx_parse_check(uint8_t id);

void ufcs_transfer_init(uint8_t dpdm_id,uint8_t id,bool src_en);
void ufcs_transfer_deinit(uint8_t id);

static void ufcs_set_rx_ack_nak(uint8_t id,enum ufcs_ack_type msg_type) {
    ufcs_trans[id].flag.rx_ack_type = msg_type;
}

static bool is_ufcs_recv_ack_or_nak(uint8_t id) {
    return (ufcs_trans[id].flag.rx_ack_type != MSG_ACK_NULL);
}

enum ufcs_msg_exchange_ret ufcs_msg_exchange_handle(uint8_t id,reply_msg_callback const msg_construct, void* const data,uint8_t retry);

void ufcs_dpdm_isr(uint8_t dpdm_id);


#endif
