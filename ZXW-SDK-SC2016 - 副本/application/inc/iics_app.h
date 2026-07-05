#ifndef __IICS_APP_H
#define __IICS_APP_H
#include "public.h"

typedef struct {
    union {
        struct {
            uint8_t role        : 2;
            uint8_t steady_role : 2;
            uint8_t gate        : 1;
            uint8_t port_id          : 2;
            uint8_t port_id_fix     : 1;

            uint8_t protocol_pd_flag : 1;
            uint8_t protocol_pd_type : 2;
            uint8_t protocol_data_role : 1;
            uint8_t  : 0;

            uint16_t protocol_volt;
            uint16_t protocol_curr;
            uint16_t vbus_pwr;
            uint16_t vbus_mon;
            uint16_t ibus;
            uint8_t protocol_dpdm;
            uint8_t protect_falg;
            uint8_t port_reserved[1];
            uint8_t crc;
        };
        uint8_t bytes[0x10];
    };
} STRUCT_IICS_REG_PORT;


typedef enum {
    IICS_DATA_TYPE_SETTINGS = 0,
    IICS_DATA_TYPE_ADC,
    IICS_DATA_TYPE_PROTOCOL,
    IICS_DATA_TYPE_PROTOCOL_PD,
    IICS_DATA_TYPE_PROTOCOL_DPDM,
} IICS_DATA_TYPE_E;

typedef struct {
    union {
        struct {
            uint8_t num  : 4;
            uint8_t cmd  : 1;
            uint8_t trig : 1;
            uint8_t crc_dis : 1;
            uint8_t      : 0; // 空域，自动补全8BIT
            IICS_DATA_TYPE_E type;
            uint16_t addr;
            uint8_t data[12];
        };
        uint8_t bytes[0x10];
    };
} STRUCT_IICS_REG_DATA;

typedef struct {
    union {
        struct {
            uint8_t heartbeat;
            uint8_t read_reserved[14];
            uint8_t crc;
        };
        uint8_t bytes[0x10];
    };

} STRUCT_IICS_REG_READ;

typedef struct {
    union {
        struct {
            uint8_t port_role[4];
            uint8_t port_table_num[4];
            uint8_t port_num;
            uint8_t data_change;
            // uint8_t chip_reset;
            // uint8_t settings_reload;
            uint8_t read_reserved[4];
            uint8_t crc_dis;
            uint8_t crc;
        };
        uint8_t bytes[0x10];
    };
} STRUCT_IICS_REG_WRITE;

#pragma pack(push, 1)
typedef struct {
    union {
        struct {
            STRUCT_IICS_REG_PORT port;
            STRUCT_IICS_REG_DATA data;
            STRUCT_IICS_REG_READ read;
            STRUCT_IICS_REG_WRITE write;            
        }; 
        uint8_t bytes[10];
    };
} STRUCT_IICS_REG;
#pragma pack(pop)

typedef struct {
    uint16_t timer;
} STRUCT_IICS_WRITE;

typedef struct {
    uint16_t timer;
    uint16_t port_id_count;
} STRUCT_IICS_READ;

typedef struct {
    STRUCT_IICS_WRITE write;
    STRUCT_IICS_READ read;
    // STRUCT_IICS_REG reg;
    STRUCT_IICS_REG reg_temp;
} STRUCT_IICS;

extern STRUCT_IICS iics;

void iics_init(void);
void iics_module(void);

#endif
