#include "sc2016.h"
#include "sc2016_driver.h"

#ifdef DRIVER_GPIO_EN

static pFunc gpio_cb[GPIO_NUM];

static void hal_gpio_d_mode(uint32_t pin, GPIO_MODE mode) {
    if (mode == GPIO_MODE_INPUT) {
        GPIO->OEN &= ~pin;
    } else if (mode == GPIO_MODE_OUTPUT) {
        GPIO->OEN |=  pin;
    }
}

static void hal_gpio_d_mode_raw(uint32_t pin, uint32_t mode) {
    uint32_t oen = GPIO->OEN;
    oen &= ~pin;
    oen |= mode;
    GPIO->OEN = oen;
}

static void hal_gpio_d_res(uint32_t pin, GPIO_RES res) {
    if (res == GPIO_RES_PU) {
        GPIO->RUD |= pin;
        GPIO->RES |= pin;
        GPIO->PWR = GPIO_PWR_GPIO_POWER_EN;
    } else if (res == GPIO_RES_PD) {
        GPIO->RUD &= ~pin;
        GPIO->RES |=  pin;
    } else if (res == GPIO_RES_NONE) {
        GPIO->RES &= ~pin;
        if (!GPIO->RES)
            GPIO->PWR &= ~GPIO_PWR_GPIO_POWER_EN;
    }
}

static void hal_gpio_d_enable_intr(uint32_t pin, GPIO_INT intr) {
    if (intr == GPIO_INT_RISING) {
        GPIO->M0 &= ~pin;
        GPIO->M1 &= ~pin;
    } else if (intr == GPIO_INT_FALLING) {
        GPIO->M0 |= pin;
        GPIO->M1 &= ~pin;
    } else if (intr == GPIO_INT_EDGE) {
        GPIO->M0 |= pin;
        GPIO->M1 |= pin;
    }
    GPIO->IE |= pin;
}

static void hal_gpio_d_disable_intr(uint32_t pin) {
    GPIO->IE &= ~pin;
}

static void hal_gpio_d_output(uint32_t pin, STATE status) {
    (status) ? (GPIO->OUT |= pin) : (GPIO->OUT &= ~pin);
}

static void hal_gpio_d_output_raw(uint32_t pin, uint32_t status) {
    uint32_t out = GPIO->OUT;
    out &= ~pin;
    out |= status;
    GPIO->OUT = out;
}

static void hal_gpio_d_output_toggle(uint32_t pin) {
    GPIO->OUT ^= pin;
}

static bool hal_gpio_d_get_output(uint32_t pin) {
    return ((GPIO->OUT & pin) != 0);
}

static bool hal_gpio_d_get_input(uint32_t pin) {
    return ((GPIO->IN & pin) != 0);
}

static void hal_gpio_d_clr_intr_flag(uint32_t pin) {
    GPIO->IC |= pin;
}

void hal_gpio_mode(uint32_t pin, GPIO_MODE mode) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        hal_gpio_a_mode(adie_pin, mode);
    if (ddie_pin)
        hal_gpio_d_mode(ddie_pin, mode);
}

void hal_gpio_res(uint32_t pin, GPIO_RES res) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        hal_gpio_a_res(adie_pin, res);
    if (ddie_pin)
        hal_gpio_d_res(ddie_pin, res);
}

void hal_gpio_enable_intr(uint32_t pin, GPIO_INT intr) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        hal_gpio_a_enable_intr(adie_pin, intr);
    if (ddie_pin)
        hal_gpio_d_enable_intr(ddie_pin, intr);
}

void hal_gpio_disable_intr(uint32_t pin) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        hal_gpio_a_disable_intr(adie_pin);
    if (ddie_pin)
        hal_gpio_d_disable_intr(ddie_pin);
}

void hal_gpio_output(uint32_t pin, STATE status) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        hal_gpio_a_output(adie_pin, status);
    if (ddie_pin)
        hal_gpio_d_output(ddie_pin, status);
}

void hal_gpio_output_toggle(uint32_t pin) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        hal_gpio_a_output_toggle(adie_pin);
    if (ddie_pin)
        hal_gpio_d_output_toggle(ddie_pin);
}


bool hal_gpio_get_output(GPIO_PIN pin) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        return hal_gpio_a_get_output(adie_pin);
    else
        return hal_gpio_d_get_output(ddie_pin);
}

bool hal_gpio_get_input(GPIO_PIN pin) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        return hal_gpio_a_get_input(adie_pin);
    else
        return hal_gpio_d_get_input(ddie_pin);
}

void hal_gpio_clr_intr_flag(uint32_t pin) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        hal_gpio_a_clr_intr_flag(adie_pin);
    if (ddie_pin)
        hal_gpio_d_clr_intr_flag(ddie_pin);
}

void hal_gpio_mode_raw(uint32_t pin, uint32_t mode) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        hal_gpio_a_mode_raw(adie_pin, (mode & adie_pin));
    if (ddie_pin)
        hal_gpio_d_mode_raw(ddie_pin, (mode & ddie_pin));
}

void hal_gpio_output_raw(uint32_t pin, uint32_t output) {
    uint32_t adie_pin = pin & AGPIO_ALL;
    uint32_t ddie_pin = pin & DGPIO_ALL;

    if (adie_pin)
        hal_gpio_a_output_raw(adie_pin, (output & adie_pin));
    if (ddie_pin)
        hal_gpio_d_output_raw(ddie_pin, (output & ddie_pin));
}

void hal_gpio_register_callback(uint32_t pin, pFunc p_gpio_cb) {
    uint8_t id = 0;

    while (pin) {
        if (pin & 0x01)
            gpio_cb[id] = p_gpio_cb;
        pin = pin >> 1;
        id++;
    }
}

void GPIO_IRQHandler(DIE_MOD die_id) {
    uint16_t gpio_if;

    if (DDIE == die_id) {
        gpio_if = GPIO->IF;
        for (uint8_t i = 0; i < DGPIO_NUM; i++) {
            if (gpio_if & BIT(i)) {
                if (gpio_cb[i])
                    gpio_cb[i]();
                GPIO->IC = BIT(i);
            }
        }
    } else {
        gpio_if = hal_gpio_a_get_intr_flag();
        for (uint8_t i = 0; i < AGPIO_NUM; i++) {
            if (gpio_if & BIT(i)) {
                if (gpio_cb[DGPIO_NUM + i])
                    gpio_cb[DGPIO_NUM + i]();
            }
        }
    }
}

ATTRIBUTE_ISR void DGPIO_IRQHandler(void) {
    GPIO_IRQHandler(DDIE);
}

#endif
