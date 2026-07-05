#ifndef __MCU_DISP_H
#define __MCU_DISP_H

#include <stdint.h>

/* Calibrated logic pin mapping: 1 -> PA4, 2 -> PA3, 3 -> PB1, 4 -> PB0, 5 -> PA2. */
#define DISP_PIN1_GPIO_PORT  LED5_GPIO_PORT
#define DISP_PIN1_GPIO_PIN   LED5_GPIO_PIN
#define DISP_PIN2_GPIO_PORT  LED4_GPIO_PORT
#define DISP_PIN2_GPIO_PIN   LED4_GPIO_PIN
#define DISP_PIN3_GPIO_PORT  LED3_GPIO_PORT
#define DISP_PIN3_GPIO_PIN   LED3_GPIO_PIN
#define DISP_PIN4_GPIO_PORT  LED2_GPIO_PORT
#define DISP_PIN4_GPIO_PIN   LED2_GPIO_PIN
#define DISP_PIN5_GPIO_PORT  LED1_GPIO_PORT
#define DISP_PIN5_GPIO_PIN   LED1_GPIO_PIN

#define DISP_CONFIG_INPUT(port, pin)                 \
    do                                               \
    {                                                \
        GPIO_InitTypeDef gpio_init = {0};            \
        gpio_init.Pins = (pin);                      \
        gpio_init.Mode = GPIO_MODE_INPUT;            \
        GPIO_Init((port), &gpio_init);               \
    } while (0)

#define DISP_CONFIG_OUTPUT(port, pin, level)         \
    do                                               \
    {                                                \
        GPIO_InitTypeDef gpio_init = {0};            \
        gpio_init.Pins = (pin);                      \
        gpio_init.Mode = GPIO_MODE_OUTPUT_PP;        \
        GPIO_Init((port), &gpio_init);               \
        GPIO_WritePin((port), (pin), (level));       \
    } while (0)

#define LED_1_INPUT()  DISP_CONFIG_INPUT(DISP_PIN1_GPIO_PORT, DISP_PIN1_GPIO_PIN)
#define LED_2_INPUT()  DISP_CONFIG_INPUT(DISP_PIN2_GPIO_PORT, DISP_PIN2_GPIO_PIN)
#define LED_3_INPUT()  DISP_CONFIG_INPUT(DISP_PIN3_GPIO_PORT, DISP_PIN3_GPIO_PIN)
#define LED_4_INPUT()  DISP_CONFIG_INPUT(DISP_PIN4_GPIO_PORT, DISP_PIN4_GPIO_PIN)
#define LED_5_INPUT()  DISP_CONFIG_INPUT(DISP_PIN5_GPIO_PORT, DISP_PIN5_GPIO_PIN)

#define LED_1_OUT_H()  DISP_CONFIG_OUTPUT(DISP_PIN1_GPIO_PORT, DISP_PIN1_GPIO_PIN, GPIO_Pin_SET)
#define LED_2_OUT_H()  DISP_CONFIG_OUTPUT(DISP_PIN2_GPIO_PORT, DISP_PIN2_GPIO_PIN, GPIO_Pin_SET)
#define LED_3_OUT_H()  DISP_CONFIG_OUTPUT(DISP_PIN3_GPIO_PORT, DISP_PIN3_GPIO_PIN, GPIO_Pin_SET)
#define LED_4_OUT_H()  DISP_CONFIG_OUTPUT(DISP_PIN4_GPIO_PORT, DISP_PIN4_GPIO_PIN, GPIO_Pin_SET)
#define LED_5_OUT_H()  DISP_CONFIG_OUTPUT(DISP_PIN5_GPIO_PORT, DISP_PIN5_GPIO_PIN, GPIO_Pin_SET)

#define LED_1_OUT_L()  DISP_CONFIG_OUTPUT(DISP_PIN1_GPIO_PORT, DISP_PIN1_GPIO_PIN, GPIO_Pin_RESET)
#define LED_2_OUT_L()  DISP_CONFIG_OUTPUT(DISP_PIN2_GPIO_PORT, DISP_PIN2_GPIO_PIN, GPIO_Pin_RESET)
#define LED_3_OUT_L()  DISP_CONFIG_OUTPUT(DISP_PIN3_GPIO_PORT, DISP_PIN3_GPIO_PIN, GPIO_Pin_RESET)
#define LED_4_OUT_L()  DISP_CONFIG_OUTPUT(DISP_PIN4_GPIO_PORT, DISP_PIN4_GPIO_PIN, GPIO_Pin_RESET)
#define LED_5_OUT_L()  DISP_CONFIG_OUTPUT(DISP_PIN5_GPIO_PORT, DISP_PIN5_GPIO_PIN, GPIO_Pin_RESET)

extern volatile uint8_t Scan_data[4];

#define DISP_PART_ONE      0x01U
#define DISP_PART_TEN      0x02U
#define DISP_PART_HUNDRED  0x04U

typedef enum
{
    DISP_POWER_SCENE_IDLE = 0U,
    DISP_POWER_SCENE_DISCHARGE,
    DISP_POWER_SCENE_CHARGE,
    DISP_POWER_SCENE_ERROR
} DISP_PowerScene_t;

void LED_Scan(void);
void DISP_TimerInit(void);
void DISP_Clear(void);
void DISP_ShowPercent(uint8_t percent);
void DISP_ShowPercentFor(uint8_t percent, uint16_t timeMs);
void DISP_SetPowerScene(DISP_PowerScene_t scene, uint8_t percent);
uint8_t DISP_PowerSceneIsActive(void);
void DISP_KeyShortTogglePercent(uint8_t percent);
void DISP_RefreshPercent(uint8_t percent);
uint8_t DISP_IsActive(void);
void DISP_Task1ms(void);

#endif
