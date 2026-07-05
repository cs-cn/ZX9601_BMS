#ifndef __UFCS_EVENT_H__
#define __UFCS_EVENT_H__

#define ufcs_evt_transit_set(id,evt_type)      (ufcs_port[id].evt_type_transit = evt_type)
#define ufcs_set_refuse_reason(id,reason_type) (ufcs_port[id].refuse.reason = reason_type)
#define is_ufcs_evt_transit(id,evt_type)       ((ufcs_port[id].evt_type_transit != evt_type) ? true : false)
#define ufcs_evt_transit_get(id)               (ufcs_port[id].evt_type_transit)
#define ufcs_evt_set_error(id,code)            (ufcs_port[id].evt_error_code = code)
#define ufcs_evt_get_error(id)                 (ufcs_port[id].evt_error_code)
#define ufcs_evt_set_mask(id,evt_type)         (ufcs_port[id].evt_mask = evt_type) 
#define ufcs_evt_get_mask(id)                  (ufcs_port[id].evt_mask) 
#define is_ufcs_evt_mask(id,evt_type)          (ufcs_port[id].evt_mask == evt_type) 

enum ufcs_evt_send_softreset_state {
    EVT_SEND_SOFTRESET_HANDLE,
    EVT_SEND_SOFTRESET_SUBJ,
    EVT_SEND_SOFTRESET_ERROR,
    EVT_SEND_SOFTRESET_DONE,
};

enum ufcs_evt_dev_softreset_state {
    EVT_DEV_SOFT_REST_INIT,
    EVT_DEV_SOFT_REST_DONE,
};


enum ufcs_evt_power_transition_state {
    EVT_POWER_TRANSITION_INIT,
    EVT_POWER_TRANSITION_ACCEPT,
    EVT_POWER_TRANSITION_HANDLE,
    EVT_POWER_TRANSITION_READY,
    EVT_POWER_TRANSITION_DONE,
};

enum ufcs_evt_vender_flow_state {
    EVT_VENDER_FLOW_INIT,
    EVT_VENDER_FLOW_HANDLE,
    EVT_VENDER_FLOW_DEBOUNCE,
    EVT_VENDER_FLOW_ERROR,
    EVT_VENDER_FLOW_DONE,
};

enum ufcs_evt_verify_flow_state {
    EVT_VERIFY_FLOW_INIT,
    EVT_VERIFY_FLOW_ACCEPT,
    EVT_VERIFY_FLOW_REFUSE,
    EVT_VERIFY_FLOW_GET_DEV_INFO,
    EVT_VERIFY_FLOW_WAIT_DEV_INFO,
    EVT_VERIFY_FLOW_RESP,
    EVT_VERIFY_FLOW_ERROR,
    EVT_VERIFY_FLOW_DONE,
};

enum ufcs_power_change_state {
    EVT_POWER_CHANGE_INIT,
    EVT_POWER_CHANGE_WAIT,
    EVT_POWER_CHANGE_HANDLE,
    EVT_POWER_CHANGE_SYNC,
    EVT_POWER_CHANGE_DEBOUNCE,
};

enum ufcs_command_reply_state {
    EVT_COMMAND_REPLY_INIT,
    EVT_COMMAND_REPLY_BUILD,
    EVT_COMMAND_REPLY_HANDLE,
    EVT_COMMAND_CABLE_REPLY_ERROR,
    EVT_COMMAND_REPLY_ERROR,
    EVT_COMMAND_REPLY_DONE,
};

enum wait_msg_type {
    WAIT_MSG_PENDING,
    WAIT_MSG_SUCCESS,
    WAIT_MSG_REFUSE,
    WAIT_MSG_MISMATCH,
};

enum ufcs_command_wait_packet_state {
    EVT_COMMAND_WAIT_PACKET_INIT,
    EVT_COMMAND_WAIT_PACKET_CONFIG,
    EVT_COMMAND_WAIT_PACKET_ING,
    EVT_COMMAND_WAIT_PACKET_REFUSE,
    EVT_COMMAND_WAIT_PACKET_ERROR,
    EVT_COMMAND_WAIT_PACKET_DONE,
};

enum ufcs_notify_hardreset_state {
    EVT_NOTIFY_HARDRESET_INIT,
    EVT_NOTIFY_HARDRESET_HANDLE,
    EVT_NOTIFY_HARDRESET_ERROR,
    EVT_NOTIFY_HARDRESET_DONE,
    EVT_NOTIFY_HARDRESET_EXIT,
};

enum ufcs_exec_hardreset_state {
    EVT_EXEC_HARDRESET_SNK_RESET,
    EVT_EXEC_HARDRESET_HANDLE,
};

enum ufcs_evt_wait_cable_detect_state {
    EVT_WAIT_CABLE_DETECT_INIT,
    EVT_WAIT_CABLE_DETECT_HIZ,
    EVT_WAIT_CABLE_DETECT_WAIT,
    EVT_WAIT_CABLE_DETECT_GAP,
    EVT_WAIT_CABLE_DETECT_ADD_ACK,
    EVT_WAIT_CABLE_DETECT_ERROR,
    EVT_WAIT_CABLE_DETECT_DONE,
};

enum ufcs_evt_dev_cable_detect_state {
    EVT_DEV_CABLE_DETECT_INIT,
    EVT_DEV_CABLE_DETECT_START,
    EVT_DEV_CABLE_DETECT_WAIT_ACCEPT,
    EVT_DEV_CABLE_DETECT_GET_CABLE_INFO,
    EVT_DEV_CABLE_DETECT_WAIT_CABLE_INFO,
    EVT_DEV_CABLE_DETECT_CABLE_SOFT_RESET,
    EVT_DEV_CABLE_DETECT_CABLE_HARD_RESET,
    EVT_DEV_CABLE_DETECT_END_CABLE_DETECT,
    EVT_DEV_CABLE_DETECT_SEND_CABLE_INFO,
    EVT_DEV_CABLE_DETECT_DONE,
};

enum evt_snk_common_flow_state {
    EVT_SNK_COMMON_FLOW_INIT,
    EVT_SNK_COMMON_SEND_PING,
    EVT_SNK_COMMON_GET_SRC_CAP,
    EVT_SNK_COMMON_WAIT_SRC_CAP,
    EVT_SNK_COMMON_GET_DEV_INFO,
    EVT_SNK_COMMON_WAIT_DEV_INFO,
    EVT_SNK_COMMON_CONFIG_WATCHDOG,
    EVT_SNK_COMMON_WAIT_ACCEPT,
    EVT_SNK_COMMON_TETS_REQUEST,
    EVT_SNK_COMMON_REQUEST,
    EVT_SNK_COMMON_WAIT_REQ_ACCEPT,
    EVT_SNK_COMMON_WAIT_REQ_PS_READY,
    EVT_SNK_COMMON_GET_SRC_INFO,
    EVT_SNK_COMMON_WAIT_SRC_INFO,
    EVT_SNK_COMMON_IDLE,
    EVT_SNK_COMMON_TEST_SOFTRESET,
    EVT_SNK_COMMON_TEST_REQUEST,
    EVT_SNK_COMMON_TEST_CHECK,
    EVT_SNK_COMMON_TEST_PENDING,
    EVT_SNK_COMMON_MAX,
};

struct ctrl_msg_map {
    enum ufcs_event evt;
    enum ufcs_ctrl_msg ctrl_msg;
};

struct data_build_list {
    enum ufcs_event evt;
    union ufcs_comm_msg* (*handle)(uint8_t id,void* args);
};

struct vender_build_list {
    enum ufcs_event evt;
    union ufcs_comm_msg *(*handle)(uint8_t id, void *args);
};

struct wait_msg_build_list {
    enum ufcs_event evt;
    enum ufcs_msg_type type;
    uint8_t msg_idx;
};

void ufcs_evt_update(uint8_t id);
void ufcs_evt_request(uint8_t id,enum ufcs_event evt);

void ufcs_recv_msg_notify(uint8_t id,enum ufcs_msg_type type, uint8_t msg_idx);

void ufcs_power_change_task(uint8_t id);

#endif
