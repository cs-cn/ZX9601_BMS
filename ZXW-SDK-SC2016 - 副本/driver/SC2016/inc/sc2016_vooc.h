#ifndef __SC2016_VOOC_H__
#define __SC2016_VOOC_H__

#include "types.h"

#define VOOC_NUM            (2)

void hal_vooc_clk_set(uint8_t id, bool high);
void hal_vooc_set_clk_out(uint8_t id);
void hal_vooc_dat_set(uint8_t id, bool high);
bool hal_vooc_dat_get(uint8_t id);
void hal_vooc_set_dat_out(uint8_t id);
void hal_vooc_set_dat_in(uint8_t id);
void hal_vooc_out_init(uint8_t id);
void hal_vooc_out_entry(uint8_t id);
void hal_vooc_in_init(uint8_t id);
void hal_vooc_deinit(uint8_t id);

#endif
