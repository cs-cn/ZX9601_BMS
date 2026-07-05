#ifndef __SETTINGS_APP_H
#define __SETTINGS_APP_H

#include "public.h"

typedef struct {
    uint8_t hiccup_trig;
    uint8_t table_num;
    uint8_t table_temp;
    uint8_t change_pdo_trig;

} STRUCT_SETTINGS_APP_PORT;

typedef struct {
    STRUCT_SETTINGS_APP_PORT port[4];
    uint8_t factor_en_bit;
    uint8_t factor_status;
} STRUCT_SETTINGS_APP;
extern STRUCT_SETTINGS_APP settings_app;

void settings_init_all(void);
void settings_init_port(uint8_t id);
uint8_t settings_get_byte(uint16_t addr);
void settings_get_bytes(uint16_t addr, uint8_t *data, uint16_t len);
void settings_covered_by_byte(uint16_t addr, uint8_t data);
void settings_covered_by_bytes(uint16_t addr, uint8_t *data, uint16_t len);
void settings_port_table_num_get(uint8_t port_num, uint8_t factor_en_bit, uint8_t factor_status);
void settings_covered_by_table_num(uint8_t table, uint8_t reset);
void settings_covered_by_iicm(uint8_t read_or_write, uint8_t addr, uint8_t num, uint8_t* data);
void settings_covered_by_condition_table(uint8_t factor_en_bit, uint8_t factor_status);
void settings_change_pdo_ctrl(uint8_t id);
void settings_app_module(void);

#endif
