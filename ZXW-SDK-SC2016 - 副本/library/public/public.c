#include "public.h"

/**
 * @brief System tick timer initial
 *
 * @param count     Count for 1ms, time = 8M / count
 * @param irq       System tick(CORET) IRQ number
 * @param priority  Interrupt priority
 */
void systick_init(uint32_t count, IRQn_Type irq, uint8_t priority) {
    SysTick_Config(count);
    NVIC_EnableIRQ(irq);
    NVIC_SetPriority(irq, priority);
}

/**
 * @brief
 *
 * @param p
 * @param ms
 * @return true
 * @return false
 */
bool systick_timeout(uint16_t* p, uint16_t ms) {
    if (*p == 0) {
        *p = systick_1ms;
    }

    if ((uint16_t)(systick_1ms - *p) >= ms) {
        *p = 0;
        return true;
    }

    return false;
}

/**
 * @brief Debounce state change at a fixed time
 *
 * @param state the current state
 * @param pc    state timer pointer
 * @param ms    debounce time
 * @return true   state keep unchanged for debounce time
 * @return false  state not true, or changed in debounce time
 */
bool systick_state_keep(uint8_t state, uint16_t* pc, uint16_t ms) {
    if (state) {
        if (systick_timeout(pc, ms)) {
            *pc = 0;
            return true;
        }
    } else {
        *pc = 0;
    }

    return false;
}

/**
 * @brief
 *
 * @param state state to check
 * @param timer timer to record state debounce time
 * @param io
 * @param io2
 * @return true   is falling eage
 * @return false  not falling eage
 */
bool sys_edge_is_falling(uint8_t* state, uint16_t* timer, uint8_t io1, uint8_t io2) {
    switch (*state) {
        case 0:
            if (systick_state_keep((io1), timer, 50)) {
                *state = 1;
            }
            break;
        case 1:
            if (systick_state_keep((io2), timer, 50)) {
                *state = 0;
                return true;
            }
            break;
        default:
            *state = 0;
            break;
    }
    return false;
}

/**
 * @brief
 *
 * @param state state to check
 * @param timer timer to record state debounce time
 * @param io
 * @param io2
 * @return true   is rising eage
 * @return false  not rising eage
 */
bool sys_edge_is_rising(uint8_t* state, uint16_t* timer, uint8_t io, uint8_t io2) {
    switch (*state) {
        case 0:
            if (systick_state_keep((!io), timer, 30)) {
                *state = 1;
            }
            break;
        case 1:
            if (systick_state_keep((io) && (io2), timer, 30)) {
                *state = 0;
                return true;
            }
            break;
        default:
            *state = 0;
            break;
    }
    return false;
}

/**
 * @brief
 *
 * @param var_real
 * @param var_smooth
 * @param base
 */
void sys_unit_smooth_filter(uint16_t var_real, uint16_t* var_smooth, uint8_t base) {
    uint16_t temp_unit;
    if (var_real < *var_smooth) {
        temp_unit = (*var_smooth - var_real) >> base;
        if (temp_unit <= 0) {
            temp_unit = 1;
        }
        if (*var_smooth > temp_unit) {
            *var_smooth -= temp_unit;
        }
    } else {
        temp_unit = (var_real - *var_smooth) >> base;
        if (temp_unit <= 0) {
            temp_unit = 1;
        }
        *var_smooth += temp_unit;
    }
}

/**
 * @brief
 *
 * @param start_addr
 * @param data
 * @param len
 */
void print_memory(uint32_t start_addr, uint8_t* data, uint16_t len) {
    uint32_t line = (len & 0x0F) ? (len / 0x10 + 1) : (len / 0x10);

    PRINT((LOG_APP | INFO), "Address     ");
    for (uint8_t i = 0; i < 0x10; i ++) {
        PRINT((LOG_APP | INFO), " %02X", i);
    }
    PRINT((LOG_APP | INFO), NEWLINE"--------------------------------------------------------"NEWLINE);

    for (uint16_t i = 0; i < line; i++) {
        PRINT((LOG_APP | INFO), "0x%08X  ", i * 0x10 + start_addr);
        for (uint16_t j = 0; j < 0x10; j++) {
            if (i * 0x10 + j >= len) {
                PRINT((LOG_APP | INFO), NEWLINE);
                return;
            }
            PRINT((LOG_APP | INFO), " %02X", *(data + i * 0x10 + j));
        }
        PRINT((LOG_APP | INFO), NEWLINE);
    }
    PRINT((LOG_APP | INFO), NEWLINE);
}

/**
 * @brief
 *
 * @param array
 * @param length
 */
void reverse_bytes(uint8_t* array, uint32_t length) {
    uint32_t i, j;
    uint8_t temp;

    for (i = 0, j = length - 1; i < j; i++, j--) {
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

