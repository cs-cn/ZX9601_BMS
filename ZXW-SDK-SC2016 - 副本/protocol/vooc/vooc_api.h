#ifndef __VOOC_API_H__
#define __VOOC_API_H__

#include "types.h"
#include "vooc.h"


enum vooc_info_write {
    VOOC_INFO_SRC_SET_DEFAULT_PDO,
    VOOC_INFO_SRC_SET_ADPT_ID,

    VOOC_INFO_SNK_SET_REQUEST,
    VOOC_INFO_SNK_SET_CONFIG_DOG,
    VOOC_INFO_SRC_SET_PDO_CHANGE,
    VOOC_INFO_SRC_SET_TRIGGER,
    VOOC_INFO_MAX,
};

enum vooc_info_read {
    VOOC_INFO_GET_READY,
    VOOC_INFO_GET_PORT_DATA,
    VOOC_INFO_GET_SRC_CAP,
    VOOC_INFO_GET_PDO_CHANGE,
    VOOC_INFO_GET_ENABLE,
    VOOC_INFO_GET_VBUS_IBUS,
};

union vooc_api_data {

};

bool vooc_info_write(uint8_t dpdm_id,uint8_t cmd, union vooc_api_data *data);
bool vooc_info_read(uint8_t dpdm_id,uint8_t cmd, union vooc_api_data *data);




#endif

