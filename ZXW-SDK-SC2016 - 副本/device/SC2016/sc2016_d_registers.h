/**
 * @file   SC2016_D_REGISTERS.h
 * @author  <gui@southchip.com>
 * @date   Mon Jan 13 11:13:30 2025
 * @brief  Copyright (c)2018-2021 Southchip Semiconductor Technology(Shanghai) Co., Ltd.
 */
#ifndef __SC2016_D_REGISTERS_H__
#define __SC2016_D_REGISTERS_H__


#include "types.h"

/// -----------------------------------------------------------------
///                 TIM Registers - V0.1.2
/// -----------------------------------------------------------------
typedef struct {
    __IO uint32_t  CTRL;                  /**< 0X40000000 */
    __I  uint32_t  CNT;                   /**< 0X40000004 */
    __IO uint32_t  CCR0;                  /**< 0X40000008 */
} TIM_TypeDef;
#define TIM0 ((TIM_TypeDef *)             0X40000000)
#define TIM1 ((TIM_TypeDef *)             0X40001000)
#define TIM2 ((TIM_TypeDef *)             0X40002000)

/// ------ bitmap for <CTRL> register ------
#define TIM_CTRL_CLK_SCALE(x)             BF(x, 5, 0)      /**< Timer clock dividing ratio = timer_clk / (tm0_clk_scale+1) (1~32) */
#define TIM_CTRL_CLK_SCALE_MASK           0X0000001F
#define TIM_CTRL_CLK_SCALE_SET(m, x)      m->CTRL = (m->CTRL & ~TIM_CTRL_CLK_SCALE_MASK) | (x)
#define TIM_CTRL_CLK_SCALE_GET(m)         (m->CTRL & TIM_CTRL_CLK_SCALE_MASK) >> 0
#define TIM_CTRL_CAP_END(x)               BF(x, 3, 8)      /**< <0: DP_POS> DP Posedge<1: DP_NEG> DP Negedge<2: DP_EDGE> DP Edges<3: DM_POS> DM Posedge<4: DM_NEG> DM Negedge<5: DM_EDGE> DM Edges */
#define TIM_CTRL_CAP_END_MASK             0X00000700
#define TIM_CTRL_CAP_END_SET(m, x)        m->CTRL = (m->CTRL & ~TIM_CTRL_CAP_END_MASK) | (x)
#define TIM_CTRL_CAP_END_GET(m)           (m->CTRL & TIM_CTRL_CAP_END_MASK) >> 8
    #define TIM_CTRL_CAP_END_DP_POS       (0 << 8)         /**< DP Posedge */
    #define TIM_CTRL_CAP_END_DP_NEG       (1 << 8)         /**< DP Negedge */
    #define TIM_CTRL_CAP_END_DP_EDGE      (2 << 8)         /**< DP Edges */
    #define TIM_CTRL_CAP_END_DM_POS       (3 << 8)         /**< DM Posedge */
    #define TIM_CTRL_CAP_END_DM_NEG       (4 << 8)         /**< DM Negedge */
    #define TIM_CTRL_CAP_END_DM_EDGE      (5 << 8)         /**< DM Edges */
#define TIM_CTRL_CAP_START(x)             BF(x, 3, 11)     /**< <0: DP_POS> DP Posedge<1: DP_NEG> DP Negedge<2: DP_EDGE> DP Edges<3: DM_POS> DM Posedge<4: DM_NEG> DM Negedge<5: DM_EDGE> DM Edges<6: NOW> Enable to start count */
#define TIM_CTRL_CAP_START_MASK           0X00003800
#define TIM_CTRL_CAP_START_SET(m, x)      m->CTRL = (m->CTRL & ~TIM_CTRL_CAP_START_MASK) | (x)
#define TIM_CTRL_CAP_START_GET(m)         (m->CTRL & TIM_CTRL_CAP_START_MASK) >> 11
    #define TIM_CTRL_CAP_START_DP_POS     (0 << 11)        /**< DP Posedge */
    #define TIM_CTRL_CAP_START_DP_NEG     (1 << 11)        /**< DP Negedge */
    #define TIM_CTRL_CAP_START_DP_EDGE    (2 << 11)        /**< DP Edges */
    #define TIM_CTRL_CAP_START_DM_POS     (3 << 11)        /**< DM Posedge */
    #define TIM_CTRL_CAP_START_DM_NEG     (4 << 11)        /**< DM Negedge */
    #define TIM_CTRL_CAP_START_DM_EDGE    (5 << 11)        /**< DM Edges */
    #define TIM_CTRL_CAP_START_NOW        (6 << 11)        /**< Enable to start count */
#define TIM_CTRL_CAP_EN                   BIT(14)          /**< Capture Function enable, will be cleared once capture done */
#define TIM_CTRL_CAP_MODE                 BIT(15)          /**< Capture Mode */
#define TIM_CTRL_IF                       BIT(25)          /**< Timer interrupt flag */
#define TIM_CTRL_IE                       BIT(27)          /**< Timer interrupt enable */
#define TIM_CTRL_CLK_SRC(x)               BF(x, 2, 29)     /**< Timer clock  source select:<0: 375KHz> timer1 clocksource LIRC_CLK 375KHz<1: 12MHz> timer1 clocksource HIRC_CLK 12MHz */
#define TIM_CTRL_CLK_SRC_MASK             0X60000000
#define TIM_CTRL_CLK_SRC_SET(m, x)        m->CTRL = (m->CTRL & ~TIM_CTRL_CLK_SRC_MASK) | (x)
#define TIM_CTRL_CLK_SRC_GET(m)           (m->CTRL & TIM_CTRL_CLK_SRC_MASK) >> 29
    #define TIM_CTRL_CLK_SRC_375KHz       (0 << 29)        /**< timer1 clocksource LIRC_CLK 375KHz */
    #define TIM_CTRL_CLK_SRC_12MHz        (1 << 29)        /**< timer1 clocksource HIRC_CLK 12MHz */
#define TIM_CTRL_EN                       BIT(31)          /**< Timer Enable ctrl */

/// -----------------------------------------------------------------
///                 PWM Registers - V0.1.2
/// -----------------------------------------------------------------
typedef struct {
    __IO uint32_t  CTRL;                  /**< 0X4001F000 */
    __IO uint32_t  CFG;                   /**< 0X4001F004 */
    __IO uint32_t  PERIOD;                /**< 0X4001F008 */
    __IO uint32_t  CH0_RISE;              /**< 0X4001F00C */
    __IO uint32_t  CH0_FALL;              /**< 0X4001F010 */
    __IO uint32_t  CH1_RISE;              /**< 0X4001F014 */
    __IO uint32_t  CH1_FALL;              /**< 0X4001F018 */
    __IO uint32_t  DITHER_VALUE0;         /**< 0X4001F01C */
    __IO uint32_t  DITHER_VALUE1;         /**< 0X4001F020 */
    __IO uint32_t  DITHER_VALUE2;         /**< 0X4001F024 */
    __IO uint32_t  DITHER_VALUE3;         /**< 0X4001F028 */
    __IO uint32_t  IE;                    /**< 0X4001F02C */
    __I  uint32_t  IF;                    /**< 0X4001F030 */
    __O  uint32_t  IC;                    /**< 0X4001F034 */
} PWM_TypeDef;
#define PWM ((PWM_TypeDef *)              0X4001F000)

/// ------ bitmap for <CTRL> register ------
#define PWM_CTRL_REFRESH                  BIT(0)           /**< refresh period、rising/falling point at next period start */
#define PWM_CTRL_REFRESH_DITHER           BIT(1)           /**< refresh dither configuration at next dither period start */
#define PWM_CTRL_LOAD_ST                  BIT(2)           /**< 写周期后拉高，生效后拉低 */
#define PWM_CTRL_DITHER_LOAD_ST           BIT(3)           /**< 写抖频参数后拉高，抖频参数生效后拉低 */
#define PWM_CTRL_FSK_MODE_EN              BIT(8)
#define PWM_CTRL_DITHER_EN                BIT(9)           /**< frequency dither enable */
#define PWM_CTRL_CYCLE(x)                 BF(x, 2, 10)     /**< EPWM refresh cycle:<0: 256><1: 128><2: 64><3: 32> */
#define PWM_CTRL_CYCLE_MASK               0X00000C00
#define PWM_CTRL_CYCLE_SET(x)             PWM->CTRL = (PWM->CTRL & ~PWM_CTRL_CYCLE_MASK) | (x)
#define PWM_CTRL_CYCLE_GET()              (PWM->CTRL & PWM_CTRL_CYCLE_MASK) >> 10
    #define PWM_CTRL_CYCLE_256            (0 << 10)
    #define PWM_CTRL_CYCLE_128            (1 << 10)
    #define PWM_CTRL_CYCLE_64             (2 << 10)
    #define PWM_CTRL_CYCLE_32             (3 << 10)

/// ------ bitmap for <CFG> register ------
#define PWM_CFG_CH0_POLY                  BIT(0)           /**< CH0 output init state:<1: HIGH><0: LOW> */
    #define PWM_CFG_CH0_POLY_HIGH         (1 << 0)
    #define PWM_CFG_CH0_POLY_LOW          (0 << 0)
#define PWM_CFG_CH0_EN                    BIT(1)
#define PWM_CFG_CH0_IO_EN                 BIT(2)
#define PWM_CFG_CH1_POLY                  BIT(4)
#define PWM_CFG_CH1_EN                    BIT(5)
#define PWM_CFG_CH1_IO_EN                 BIT(6)
#define PWM_CFG_CSRC(x)                   BF(x, 2, 29)     /**< EPWM clock  source select:<0: HIRC> <1: XTAL> <2: PLL> <3: NULL> */
#define PWM_CFG_CSRC_MASK                 0X60000000
#define PWM_CFG_CSRC_SET(x)               PWM->CFG = (PWM->CFG & ~PWM_CFG_CSRC_MASK) | (x)
#define PWM_CFG_CSRC_GET()                (PWM->CFG & PWM_CFG_CSRC_MASK) >> 29
    #define PWM_CFG_CSRC_HIRC             (0 << 29)
    #define PWM_CFG_CSRC_XTAL             (1 << 29)
    #define PWM_CFG_CSRC_PLL              (2 << 29)
    #define PWM_CFG_CSRC_NULL             (3 << 29)
#define PWM_CFG_EN                        BIT(31)          /**< EPWM Enable ctrl */

/// ------ bitmap for <DITHER_VALUE0> register ------
#define PWM_DITHER_VALUE0_PERIOD0_VALUE(x) BF(x, 6, 0)      /**< period0 dither value */
#define PWM_DITHER_VALUE0_PERIOD0_VALUE_MASK 0X0000003F
#define PWM_DITHER_VALUE0_PERIOD0_VALUE_SET(x) PWM->DITHER_VALUE0 = (PWM->DITHER_VALUE0 & ~PWM_DITHER_VALUE0_PERIOD0_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE0_PERIOD0_VALUE_GET() (PWM->DITHER_VALUE0 & PWM_DITHER_VALUE0_PERIOD0_VALUE_MASK) >> 0
#define PWM_DITHER_VALUE0_PERIOD1_VALUE(x) BF(x, 6, 8)      /**< period1 dither value */
#define PWM_DITHER_VALUE0_PERIOD1_VALUE_MASK 0X00003F00
#define PWM_DITHER_VALUE0_PERIOD1_VALUE_SET(x) PWM->DITHER_VALUE0 = (PWM->DITHER_VALUE0 & ~PWM_DITHER_VALUE0_PERIOD1_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE0_PERIOD1_VALUE_GET() (PWM->DITHER_VALUE0 & PWM_DITHER_VALUE0_PERIOD1_VALUE_MASK) >> 8
#define PWM_DITHER_VALUE0_PERIOD2_VALUE(x) BF(x, 6, 16)     /**< period2 dither value */
#define PWM_DITHER_VALUE0_PERIOD2_VALUE_MASK 0X003F0000
#define PWM_DITHER_VALUE0_PERIOD2_VALUE_SET(x) PWM->DITHER_VALUE0 = (PWM->DITHER_VALUE0 & ~PWM_DITHER_VALUE0_PERIOD2_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE0_PERIOD2_VALUE_GET() (PWM->DITHER_VALUE0 & PWM_DITHER_VALUE0_PERIOD2_VALUE_MASK) >> 16
#define PWM_DITHER_VALUE0_PERIOD3_VALUE(x) BF(x, 6, 24)     /**< period3 dither value */
#define PWM_DITHER_VALUE0_PERIOD3_VALUE_MASK 0X3F000000
#define PWM_DITHER_VALUE0_PERIOD3_VALUE_SET(x) PWM->DITHER_VALUE0 = (PWM->DITHER_VALUE0 & ~PWM_DITHER_VALUE0_PERIOD3_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE0_PERIOD3_VALUE_GET() (PWM->DITHER_VALUE0 & PWM_DITHER_VALUE0_PERIOD3_VALUE_MASK) >> 24

/// ------ bitmap for <DITHER_VALUE1> register ------
#define PWM_DITHER_VALUE1_PERIOD4_VALUE(x) BF(x, 6, 0)      /**< period4 dither value */
#define PWM_DITHER_VALUE1_PERIOD4_VALUE_MASK 0X0000003F
#define PWM_DITHER_VALUE1_PERIOD4_VALUE_SET(x) PWM->DITHER_VALUE1 = (PWM->DITHER_VALUE1 & ~PWM_DITHER_VALUE1_PERIOD4_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE1_PERIOD4_VALUE_GET() (PWM->DITHER_VALUE1 & PWM_DITHER_VALUE1_PERIOD4_VALUE_MASK) >> 0
#define PWM_DITHER_VALUE1_PERIOD5_VALUE(x) BF(x, 6, 8)      /**< period5 dither value */
#define PWM_DITHER_VALUE1_PERIOD5_VALUE_MASK 0X00003F00
#define PWM_DITHER_VALUE1_PERIOD5_VALUE_SET(x) PWM->DITHER_VALUE1 = (PWM->DITHER_VALUE1 & ~PWM_DITHER_VALUE1_PERIOD5_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE1_PERIOD5_VALUE_GET() (PWM->DITHER_VALUE1 & PWM_DITHER_VALUE1_PERIOD5_VALUE_MASK) >> 8
#define PWM_DITHER_VALUE1_PERIOD6_VALUE(x) BF(x, 6, 16)     /**< period6 dither value */
#define PWM_DITHER_VALUE1_PERIOD6_VALUE_MASK 0X003F0000
#define PWM_DITHER_VALUE1_PERIOD6_VALUE_SET(x) PWM->DITHER_VALUE1 = (PWM->DITHER_VALUE1 & ~PWM_DITHER_VALUE1_PERIOD6_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE1_PERIOD6_VALUE_GET() (PWM->DITHER_VALUE1 & PWM_DITHER_VALUE1_PERIOD6_VALUE_MASK) >> 16
#define PWM_DITHER_VALUE1_PERIOD7_VALUE(x) BF(x, 6, 24)     /**< period7 dither value */
#define PWM_DITHER_VALUE1_PERIOD7_VALUE_MASK 0X3F000000
#define PWM_DITHER_VALUE1_PERIOD7_VALUE_SET(x) PWM->DITHER_VALUE1 = (PWM->DITHER_VALUE1 & ~PWM_DITHER_VALUE1_PERIOD7_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE1_PERIOD7_VALUE_GET() (PWM->DITHER_VALUE1 & PWM_DITHER_VALUE1_PERIOD7_VALUE_MASK) >> 24

/// ------ bitmap for <DITHER_VALUE2> register ------
#define PWM_DITHER_VALUE2_PERIOD8_VALUE(x) BF(x, 6, 0)      /**< period8 dither value */
#define PWM_DITHER_VALUE2_PERIOD8_VALUE_MASK 0X0000003F
#define PWM_DITHER_VALUE2_PERIOD8_VALUE_SET(x) PWM->DITHER_VALUE2 = (PWM->DITHER_VALUE2 & ~PWM_DITHER_VALUE2_PERIOD8_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE2_PERIOD8_VALUE_GET() (PWM->DITHER_VALUE2 & PWM_DITHER_VALUE2_PERIOD8_VALUE_MASK) >> 0
#define PWM_DITHER_VALUE2_PERIOD9_VALUE(x) BF(x, 6, 8)      /**< period9 dither value */
#define PWM_DITHER_VALUE2_PERIOD9_VALUE_MASK 0X00003F00
#define PWM_DITHER_VALUE2_PERIOD9_VALUE_SET(x) PWM->DITHER_VALUE2 = (PWM->DITHER_VALUE2 & ~PWM_DITHER_VALUE2_PERIOD9_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE2_PERIOD9_VALUE_GET() (PWM->DITHER_VALUE2 & PWM_DITHER_VALUE2_PERIOD9_VALUE_MASK) >> 8
#define PWM_DITHER_VALUE2_PERIOD10_VALUE(x) BF(x, 6, 16)     /**< period10 dither value */
#define PWM_DITHER_VALUE2_PERIOD10_VALUE_MASK 0X003F0000
#define PWM_DITHER_VALUE2_PERIOD10_VALUE_SET(x) PWM->DITHER_VALUE2 = (PWM->DITHER_VALUE2 & ~PWM_DITHER_VALUE2_PERIOD10_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE2_PERIOD10_VALUE_GET() (PWM->DITHER_VALUE2 & PWM_DITHER_VALUE2_PERIOD10_VALUE_MASK) >> 16
#define PWM_DITHER_VALUE2_PERIOD11_VALUE(x) BF(x, 6, 24)     /**< period11 dither value */
#define PWM_DITHER_VALUE2_PERIOD11_VALUE_MASK 0X3F000000
#define PWM_DITHER_VALUE2_PERIOD11_VALUE_SET(x) PWM->DITHER_VALUE2 = (PWM->DITHER_VALUE2 & ~PWM_DITHER_VALUE2_PERIOD11_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE2_PERIOD11_VALUE_GET() (PWM->DITHER_VALUE2 & PWM_DITHER_VALUE2_PERIOD11_VALUE_MASK) >> 24

/// ------ bitmap for <DITHER_VALUE3> register ------
#define PWM_DITHER_VALUE3_PERIOD12_VALUE(x) BF(x, 6, 0)      /**< period12 dither value */
#define PWM_DITHER_VALUE3_PERIOD12_VALUE_MASK 0X0000003F
#define PWM_DITHER_VALUE3_PERIOD12_VALUE_SET(x) PWM->DITHER_VALUE3 = (PWM->DITHER_VALUE3 & ~PWM_DITHER_VALUE3_PERIOD12_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE3_PERIOD12_VALUE_GET() (PWM->DITHER_VALUE3 & PWM_DITHER_VALUE3_PERIOD12_VALUE_MASK) >> 0
#define PWM_DITHER_VALUE3_PERIOD13_VALUE(x) BF(x, 6, 8)      /**< period13 dither value */
#define PWM_DITHER_VALUE3_PERIOD13_VALUE_MASK 0X00003F00
#define PWM_DITHER_VALUE3_PERIOD13_VALUE_SET(x) PWM->DITHER_VALUE3 = (PWM->DITHER_VALUE3 & ~PWM_DITHER_VALUE3_PERIOD13_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE3_PERIOD13_VALUE_GET() (PWM->DITHER_VALUE3 & PWM_DITHER_VALUE3_PERIOD13_VALUE_MASK) >> 8
#define PWM_DITHER_VALUE3_PERIOD14_VALUE(x) BF(x, 6, 16)     /**< period14 dither value */
#define PWM_DITHER_VALUE3_PERIOD14_VALUE_MASK 0X003F0000
#define PWM_DITHER_VALUE3_PERIOD14_VALUE_SET(x) PWM->DITHER_VALUE3 = (PWM->DITHER_VALUE3 & ~PWM_DITHER_VALUE3_PERIOD14_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE3_PERIOD14_VALUE_GET() (PWM->DITHER_VALUE3 & PWM_DITHER_VALUE3_PERIOD14_VALUE_MASK) >> 16
#define PWM_DITHER_VALUE3_PERIOD15_VALUE(x) BF(x, 6, 24)     /**< period15 dither value */
#define PWM_DITHER_VALUE3_PERIOD15_VALUE_MASK 0X3F000000
#define PWM_DITHER_VALUE3_PERIOD15_VALUE_SET(x) PWM->DITHER_VALUE3 = (PWM->DITHER_VALUE3 & ~PWM_DITHER_VALUE3_PERIOD15_VALUE_MASK) | (x)
#define PWM_DITHER_VALUE3_PERIOD15_VALUE_GET() (PWM->DITHER_VALUE3 & PWM_DITHER_VALUE3_PERIOD15_VALUE_MASK) >> 24

/// ------ bitmap for <IE> register ------
#define PWM_IE_VAL                        BIT(0)           /**< interrupt enable */

/// ------ bitmap for <IF> register ------
#define PWM_IF_VAL                        BIT(0)           /**< interrupt flag */

/// ------ bitmap for <IC> register ------
#define PWM_IC_VAL                        BIT(0)           /**< interrupt flag clear */

/// -----------------------------------------------------------------
///                 GPIO Registers - V0.1.2
/// -----------------------------------------------------------------
typedef struct {
    __IO uint32_t  IN;                    /**< 0X40006000 */
    __IO uint32_t  OUT;                   /**< 0X40006004 */
    __IO uint32_t  OEN;                   /**< 0X40006008 */
    __IO uint32_t  AEN;                   /**< 0X4000600C */
    __IO uint32_t  RES;                   /**< 0X40006010 */
    __IO uint32_t  RUD;                   /**< 0X40006014 */
    __IO uint32_t  IE;                    /**< 0X40006018 */
    __IO uint32_t  IF;                    /**< 0X4000601C */
    __IO uint32_t  M0;                    /**< 0X40006020 */
    __IO uint32_t  M1;                    /**< 0X40006024 */
    __IO uint32_t  PWR;                   /**< 0X40006028 */
    __IO uint32_t  IC;                    /**< 0X4000602C */
} GPIO_TypeDef;
#define GPIO ((GPIO_TypeDef *)            0X40006000)

/// ------ bitmap for <PWR> register ------
#define GPIO_PWR_GPIO_POWER_EN            BIT(0)           /**< GPIO pullup power enable */

/// -----------------------------------------------------------------
///                 WDT Registers - V0.1.2
/// -----------------------------------------------------------------
typedef struct {
    __IO uint32_t  CNT;                   /**< 0X40007000 */
    __IO uint32_t  CTRL;                  /**< 0X40007004 */
    __IO uint32_t  UNLOCK;                /**< 0X40007008 */
    __IO uint32_t  INIT;                  /**< 0X4000700C */
} WDT_TypeDef;
#define WDT ((WDT_TypeDef *)              0X40007000)

/// ------ bitmap for <CTRL> register ------
#define WDT_CTRL_IE                       BIT(0)           /**< WDT interrupt ctrl */
#define WDT_CTRL_EN                       BIT(1)           /**< WDT Enable ctrl */
#define WDT_CTRL_RSTB_EN                  BIT(2)           /**< WDT reset ctrl */
#define WDT_CTRL_IF                       BIT(8)           /**< WDT interrupt flag */

/// ------ bitmap for <UNLOCK> register ------
#define WDT_UNLOCK_VAL(x)                 BF(x, 32, 0)     /**< WDT unlock ctrl:<0x5F4E585F: UNLOCK> unlock WDT registers operating */
#define WDT_UNLOCK_VAL_MASK               0XFFFFFFFF
#define WDT_UNLOCK_VAL_SET(x)             WDT->UNLOCK = (WDT->UNLOCK & ~WDT_UNLOCK_VAL_MASK) | (x)
#define WDT_UNLOCK_VAL_GET()              (WDT->UNLOCK & WDT_UNLOCK_VAL_MASK) >> 0
    #define WDT_UNLOCK_VAL_UNLOCK         (0x5F4E585F << 0) /**< unlock WDT registers operating */

/// -----------------------------------------------------------------
///                 UART Registers - V0.1.2
/// -----------------------------------------------------------------
typedef struct {
    __IO uint32_t  SBUF;                  /**< 0X40008000 */
    __IO uint32_t  RBUF;                  /**< 0X40008004 */
    __IO uint32_t  CTRL;                  /**< 0X40008008 */
    __I  uint32_t  CAL_BAUD;              /**< 0X4000800C */
    __IO uint32_t  ST;                    /**< 0X40008010 */
    __IO uint32_t  IF;                    /**< 0X40008014 */
    __IO uint32_t  IE;                    /**< 0X40008018 */
    __O  uint32_t  IC;                    /**< 0X4000801C */
    __IO uint32_t  TO;                    /**< 0X40008020 */
} UART_TypeDef;
#define UART0 ((UART_TypeDef *)           0X40008000)
#define UART1 ((UART_TypeDef *)           0X40009000)
#define UART2 ((UART_TypeDef *)           0X4000A000)

/// ------ bitmap for <CTRL> register ------
#define UART_CTRL_BAUDRATE(x)             BF(x, 16, 0)     /**< BAUDRATE set value */
#define UART_CTRL_BAUDRATE_MASK           0X0000FFFF
#define UART_CTRL_BAUDRATE_SET(m, x)      m->CTRL = (m->CTRL & ~UART_CTRL_BAUDRATE_MASK) | (x)
#define UART_CTRL_BAUDRATE_GET(m)         (m->CTRL & UART_CTRL_BAUDRATE_MASK) >> 0
#define UART_CTRL_DPDM_EN                 BIT(16)          /**< UART DPDM transfer data */
#define UART_CTRL_ROLE                    BIT(17)          /**< UART ROLE select1：DP as TX，DM as RX0：DP as RX，DM as TX */
#define UART_CTRL_BAUDARATE_TIMEOUT_SET   BIT(18)          /**< Baudrate timeout time set0：100us1：200us */
#define UART_CTRL_RX_IO_SEL               BIT(19)          /**< UART RX IO select:0:TX from GPIO11:TX from GPIO3 */
#define UART_CTRL_RX_IO_EN                BIT(20)          /**< UART RX IO enable (only UART2) */
#define UART_CTRL_TX_IO_SEL               BIT(22)          /**< UART TX IO select0:TX from GPIO01:TX from GPIO2 */
#define UART_CTRL_TX_IO_EN                BIT(23)          /**< UART TX IO enable (only UART2) */
#define UART_CTRL_RX_BAUDRATE_SEL         BIT(24)          /**< RX BAUDRATE select */
#define UART_CTRL_CAL_EN                  BIT(25)          /**< Auto calculate baudrate */
#define UART_CTRL_TX_BAUDRATE_SEL         BIT(26)          /**< TX baudrate select */
#define UART_CTRL_FAST_CAL_MODE           BIT(27)          /**< Fast calculate mode */
#define UART_CTRL_STOP_BIT                BIT(28)          /**< UART FRAME GAP ENBALE<0: DIS> disbale<1: 1.5> 1.5bit gap time */
    #define UART_CTRL_STOP_BIT_DIS        (0 << 28)        /**< disbale */
    #define UART_CTRL_STOP_BIT_1p5        (1 << 28)        /**< 1.5bit gap time */
#define UART_CTRL_FIFO_CLEAR              BIT(29)          /**< FIFO clear data */
#define UART_CTRL_IE                      BIT(30)          /**< UART INT enable */
#define UART_CTRL_EN                      BIT(31)          /**< UART APB write enable */

/// ------ bitmap for <ST> register ------
#define UART_ST_TX_BUSY                   BIT(0)           /**< TX  transfer busy */
#define UART_ST_CAL_DONE                  BIT(1)           /**< Caculate buadrate done */
#define UART_ST_CAL_EN                    BIT(2)           /**< Caculate buadrate enable */
#define UART_ST_TRAINING_ERR              BIT(3)           /**< RX training byte error */
#define UART_ST_TRAINING_WARNING          BIT(4)           /**< RX Training byte warning status */
#define UART_ST_TX_FIFO_EMPTY             BIT(8)           /**< TX FIFO empty */
#define UART_ST_TX_FIFO_FULL              BIT(9)           /**< TX FIFO full */
#define UART_ST_RX_FIFO_EMPTY             BIT(16)          /**< RX FIFO empty */
#define UART_ST_RX_FIFO_FULL              BIT(17)          /**< RX FIFO full */
#define UART_ST_RX_EDGE_CNT(x)            BF(x, 4, 24)     /**< RX data edge count */
#define UART_ST_RX_EDGE_CNT_MASK          0X0F000000
#define UART_ST_RX_EDGE_CNT_SET(m, x)     m->ST = (m->ST & ~UART_ST_RX_EDGE_CNT_MASK) | (x)
#define UART_ST_RX_EDGE_CNT_GET(m)        (m->ST & UART_ST_RX_EDGE_CNT_MASK) >> 24

/// ------ bitmap for <IF> register ------
#define UART_IF_BD_TIMEOUT                BIT(0)           /**< Baudrate timeout time flag */
#define UART_IF_CAL_DONE                  BIT(1)           /**< Caculate buadrate done flag */
#define UART_IF_TRAINING_ERR              BIT(2)           /**< RX training byte error interrupt flag */
#define UART_IF_TX_FIFO_EMPTY             BIT(8)           /**< TX FIFO empty flag */
#define UART_IF_TX_FIFO_FULL              BIT(9)           /**< TX FIFO full flag */
#define UART_IF_TX_BYTE_DONE              BIT(10)          /**< TX transfer byte done flag */
#define UART_IF_RX_FIFO_EMPTY             BIT(16)          /**< RX FIFO empty flag */
#define UART_IF_RX_FIFO_FULL              BIT(17)          /**< RX FIFO full flag */
#define UART_IF_RX_BYTE_DONE              BIT(18)          /**< RX transfer byte done flag */

/// ------ bitmap for <IE> register ------
#define UART_IE_BD_TIMEOUT                BIT(0)           /**< Baudrate timeout time enable */
#define UART_IE_CAL_DONE                  BIT(1)           /**< Caculate buadrate done enable */
#define UART_IE_TRAINING_ERR              BIT(2)           /**< RX training byte error interrupt enable */
#define UART_IE_TX_FIFO_EMPTY             BIT(8)           /**< TX FIFO empty enableg */
#define UART_IE_TX_FIFO_FULL              BIT(9)           /**< TX FIFO full enable */
#define UART_IE_TX_BYTE_DONE              BIT(10)          /**< TX transfer byte done enable */
#define UART_IE_RX_FIFO_EMPTY             BIT(16)          /**< RX FIFO empty enable */
#define UART_IE_RX_FIFO_FULL              BIT(17)          /**< RX FIFO full enable */
#define UART_IE_RX_BYTE_DONE              BIT(18)          /**< RX transfer byte done enable */

/// ------ bitmap for <IC> register ------
#define UART_IC_BD_TIMEOUT                BIT(0)           /**< Baudrate timeout time clr */
#define UART_IC_CAL_DONE                  BIT(1)           /**< Caculate buadrate done clr */
#define UART_IC_TRAINING_ERR              BIT(2)           /**< RX training byte error interrupt clr */
#define UART_IC_TX_FIFO_EMPTY             BIT(8)           /**< TX FIFO empty clr */
#define UART_IC_TX_FIFO_FULL              BIT(9)           /**< TX FIFO full clr */
#define UART_IC_TX_BYTE_DONE              BIT(10)          /**< TX transfer byte done clr */
#define UART_IC_RX_FIFO_EMPTY             BIT(16)          /**< RX FIFO empty clr */
#define UART_IC_RX_FIFO_FULL              BIT(17)          /**< RX FIFO full clr */
#define UART_IC_RX_BYTE_DONE              BIT(18)          /**< RX transfer byte done clr */

/// ------ bitmap for <TO> register ------
#define UART_TO_RX_TIMEOUT(x)             BF(x, 2, 0)      /**< RX timeout set:<0: 0.6ms><1: 0.68ms><2: 1ms><3: 2.5ms> */
#define UART_TO_RX_TIMEOUT_MASK           0X00000003
#define UART_TO_RX_TIMEOUT_SET(m, x)      m->TO = (m->TO & ~UART_TO_RX_TIMEOUT_MASK) | (x)
#define UART_TO_RX_TIMEOUT_GET(m)         (m->TO & UART_TO_RX_TIMEOUT_MASK) >> 0
    #define UART_TO_RX_TIMEOUT_0p6ms      (0 << 0)
    #define UART_TO_RX_TIMEOUT_0p68ms     (1 << 0)
    #define UART_TO_RX_TIMEOUT_1ms        (2 << 0)
    #define UART_TO_RX_TIMEOUT_2p5ms      (3 << 0)

/// -----------------------------------------------------------------
///                 IIC_S Registers - V0.1.2
/// -----------------------------------------------------------------
typedef struct {
    __IO uint32_t  DEV;                   /**< 0X4000C000 */
    __I  uint32_t  ADDR;                  /**< 0X4000C004 */
    __IO uint32_t  IE;                    /**< 0X4000C008 */
    __I  uint32_t  IF;                    /**< 0X4000C00C */
    __IO uint32_t  IC;                    /**< 0X4000C010 */
    __I  uint32_t  ST;                    /**< 0X4000C014 */
    __IO uint32_t  ACCESS;                /**< 0X4000C018 */
} IIC_S_TypeDef;
#define IIC_S ((IIC_S_TypeDef *)          0X4000C000)

/// ------ bitmap for <ADDR> register ------
#define IIC_S_ADDR_REG_ADDR(x)            BF(x, 16, 0)     /**< AMBA ADDR LOW */
#define IIC_S_ADDR_REG_ADDR_MASK          0X0000FFFF
#define IIC_S_ADDR_REG_ADDR_SET(x)        IIC_S->ADDR = (IIC_S->ADDR & ~IIC_S_ADDR_REG_ADDR_MASK) | (x)
#define IIC_S_ADDR_REG_ADDR_GET()         (IIC_S->ADDR & IIC_S_ADDR_REG_ADDR_MASK) >> 0
#define IIC_S_ADDR_IIC_ADDR_H(x)          BF(x, 16, 16)    /**< AMBA ADDR HIGH */
#define IIC_S_ADDR_IIC_ADDR_H_MASK        0XFFFF0000
#define IIC_S_ADDR_IIC_ADDR_H_SET(x)      IIC_S->ADDR = (IIC_S->ADDR & ~IIC_S_ADDR_IIC_ADDR_H_MASK) | (x)
#define IIC_S_ADDR_IIC_ADDR_H_GET()       (IIC_S->ADDR & IIC_S_ADDR_IIC_ADDR_H_MASK) >> 16

/// ------ bitmap for <IE> register ------
#define IIC_S_IE_IIC_WR_IE                BIT(0)           /**< IIC wr INT enable */
#define IIC_S_IE_IIC_RD_IE                BIT(1)           /**< IIC rd INT enable */
#define IIC_S_IE_DEV_MATCH_IE             BIT(2)           /**< IIC dev_addr match INT enable */

/// ------ bitmap for <IF> register ------
#define IIC_S_IF_IIC_WR_IF                BIT(0)           /**< IIC wr done flag */
#define IIC_S_IF_IIC_RD_IF                BIT(1)           /**< IIC rd done flag */
#define IIC_S_IF_DEV_MATCH_IF             BIT(2)           /**< dev address match flag */

/// ------ bitmap for <IC> register ------
#define IIC_S_IC_IIC_WR_IC                BIT(0)           /**< IIC wr done flag clr */
#define IIC_S_IC_IIC_RD_IC                BIT(1)           /**< IIC rd done flag clr */
#define IIC_S_IC_DEV_MATCH_IC             BIT(2)           /**< IIC dev address match flag clr */

/// ------ bitmap for <ST> register ------
#define IIC_S_ST_READ_NWRITE              BIT(0)           /**< IIC cmd from master */
#define IIC_S_ST_IIC_OP_CNT(x)            BF(x, 8, 8)      /**< IIC operate data num */
#define IIC_S_ST_IIC_OP_CNT_MASK          0X0000FF00
#define IIC_S_ST_IIC_OP_CNT_SET(x)        IIC_S->ST = (IIC_S->ST & ~IIC_S_ST_IIC_OP_CNT_MASK) | (x)
#define IIC_S_ST_IIC_OP_CNT_GET()         (IIC_S->ST & IIC_S_ST_IIC_OP_CNT_MASK) >> 8

/// ------ bitmap for <ACCESS> register ------
#define IIC_S_ACCESS_ACCESS_BADDR(x)      BF(x, 13, 0)     /**< customer access basic address offset in sram */
#define IIC_S_ACCESS_ACCESS_BADDR_MASK    0X00001FFF
#define IIC_S_ACCESS_ACCESS_BADDR_SET(x)  IIC_S->ACCESS = (IIC_S->ACCESS & ~IIC_S_ACCESS_ACCESS_BADDR_MASK) | (x)
#define IIC_S_ACCESS_ACCESS_BADDR_GET()   (IIC_S->ACCESS & IIC_S_ACCESS_ACCESS_BADDR_MASK) >> 0
#define IIC_S_ACCESS_ACCESS_LENGTH(x)     BF(x, 13, 16)    /**< customer access address length in sram */
#define IIC_S_ACCESS_ACCESS_LENGTH_MASK   0X1FFF0000
#define IIC_S_ACCESS_ACCESS_LENGTH_SET(x) IIC_S->ACCESS = (IIC_S->ACCESS & ~IIC_S_ACCESS_ACCESS_LENGTH_MASK) | (x)
#define IIC_S_ACCESS_ACCESS_LENGTH_GET()  (IIC_S->ACCESS & IIC_S_ACCESS_ACCESS_LENGTH_MASK) >> 16

/// -----------------------------------------------------------------
///                 PMU Registers - V0.1.2
/// -----------------------------------------------------------------
typedef struct {
    __IO uint32_t  CTRL;                  /**< 0X4000D000 */
    __IO uint32_t  WAKEUP;                /**< 0X4000D004 */
    __IO uint32_t  CLK;                   /**< 0X4000D008 */
    __IO uint32_t  DUMMY_REG;             /**< 0X4000D00C */
    __I  uint32_t  DUMMY_IF;              /**< 0X4000D010 */
    __IO uint32_t  DUMMY_IC;              /**< 0X4000D014 */
    __IO uint32_t  WAKE_FLAG;             /**< 0X4000D018 */
} PMU_TypeDef;
#define PMU ((PMU_TypeDef *)              0X4000D000)

/// ------ bitmap for <CTRL> register ------
#define PMU_CTRL_DUMM14_IE                BIT(0)           /**< DUMMY14 INTERRUPT ENABLE */
#define PMU_CTRL_DUMMY15_IE               BIT(1)           /**< DUMMY15 INTERRUPT ENABLE */
#define PMU_CTRL_WAKEUP_FLAG_CLR          BIT(8)           /**< clear wakeup flag */

/// ------ bitmap for <WAKEUP> register ------
#define PMU_WAKEUP_TIM0_EN                BIT(0)           /**< timer0 */
#define PMU_WAKEUP_TIM1_EN                BIT(1)           /**< timer1 */
#define PMU_WAKEUP_TIM2_EN                BIT(2)           /**< timer2 */
#define PMU_WAKEUP_WDT_EN                 BIT(4)           /**< wdt */
#define PMU_WAKEUP_PD0_EN                 BIT(5)           /**< pd0 */
#define PMU_WAKEUP_PD1_EN                 BIT(6)           /**< pd1 */
#define PMU_WAKEUP_IIC_S_EN               BIT(7)           /**< s_iic */
#define PMU_WAKEUP_PMU_EN                 BIT(8)           /**< pmu */
#define PMU_WAKEUP_GPIO0_EN               BIT(9)           /**< gpio_wic[0] */
#define PMU_WAKEUP_GPIO1_EN               BIT(10)          /**< gpio_wic[1] */
#define PMU_WAKEUP_GPIO2_EN               BIT(11)          /**< gpio_wic[2] */
#define PMU_WAKEUP_GPIO3_EN               BIT(12)          /**< gpio_wic[3] */
#define PMU_WAKEUP_GPIO4_EN               BIT(13)          /**< gpio_wic[4] */
#define PMU_WAKEUP_GPIO5_EN               BIT(14)          /**< gpio_wic[5] */
#define PMU_WAKEUP_GPIO6_EN               BIT(15)          /**< gpio_wic[6] */
#define PMU_WAKEUP_GPIO7_EN               BIT(16)          /**< gpio_wic[7] */
#define PMU_WAKEUP_ANA_EN                 BIT(17)          /**< ana wic */
#define PMU_WAKEUP_DPDM0_EN               BIT(18)          /**< dpdm0 wic */
#define PMU_WAKEUP_DPDM1_EN               BIT(19)          /**< dpdm1 wic */

/// ------ bitmap for <CLK> register ------
#define PMU_CLK_TIM0_EN                   BIT(0)           /**< TIM0 CLK ctrl */
#define PMU_CLK_TIM1_EN                   BIT(1)           /**< TIM1 CLK ctrl */
#define PMU_CLK_TIM2_EN                   BIT(2)           /**< TIM2 CLK ctrl */
#define PMU_CLK_EPWM_EN                   BIT(3)           /**< EPWM CLK ctrl */
#define PMU_CLK_WDT_EN                    BIT(4)           /**< WDT CLK ctrl */
#define PMU_CLK_UART0_EN                  BIT(5)           /**< UART0 CLK ctrl */
#define PMU_CLK_UART1_EN                  BIT(6)           /**< UART1 CLK ctrl */
#define PMU_CLK_UART2_EN                  BIT(7)           /**< UART2 CLK ctrl */
#define PMU_CLK_IIC_M0_EN                 BIT(8)           /**< MASTER IIC0 CLK ctrl */
#define PMU_CLK_IIC_M1_EN                 BIT(9)           /**< MASTER IIC1 CLK ctrl */
#define PMU_CLK_PD0_EN                    BIT(10)          /**< PD0 CLK ctrl */
#define PMU_CLK_PD1_EN                    BIT(11)          /**< PD1 CLK ctrl */
#define PMU_CLK_AFCP0_EN                  BIT(14)          /**< AFCP0 CLK ctrl */
#define PMU_CLK_AFCP1_EN                  BIT(15)          /**< AFCP1 CLK ctrl */
#define PMU_CLK_PMU_EN                    BIT(16)          /**< PMU_CLK CTRL */
#define PMU_CLK_BIST_EN                   BIT(17)          /**< ROM and SRAM BIST CLK ctrl */
#define PMU_CLK_TRIM_EN                   BIT(18)          /**< TRIM CLK ctrl */
#define PMU_CLK_IIC_ML_EN                 BIT(19)          /**< MASTER IIC LITE CLK ctrl */

/// ------ bitmap for <DUMMY_REG> register ------
#define PMU_DUMMY_REG_DUMMY_OUT(x)        BF(x, 16, 0)     /**< DUMMY output data */
#define PMU_DUMMY_REG_DUMMY_OUT_MASK      0X0000FFFF
#define PMU_DUMMY_REG_DUMMY_OUT_SET(x)    PMU->DUMMY_REG = (PMU->DUMMY_REG & ~PMU_DUMMY_REG_DUMMY_OUT_MASK) | (x)
#define PMU_DUMMY_REG_DUMMY_OUT_GET()     (PMU->DUMMY_REG & PMU_DUMMY_REG_DUMMY_OUT_MASK) >> 0
#define PMU_DUMMY_REG_DUMMY_IN(x)         BF(x, 16, 16)    /**< DUMMY input data */
#define PMU_DUMMY_REG_DUMMY_IN_MASK       0XFFFF0000
#define PMU_DUMMY_REG_DUMMY_IN_SET(x)     PMU->DUMMY_REG = (PMU->DUMMY_REG & ~PMU_DUMMY_REG_DUMMY_IN_MASK) | (x)
#define PMU_DUMMY_REG_DUMMY_IN_GET()      (PMU->DUMMY_REG & PMU_DUMMY_REG_DUMMY_IN_MASK) >> 16

/// ------ bitmap for <DUMMY_IF> register ------
#define PMU_DUMMY_IF_DUMMY14              BIT(0)           /**< DUMMY14 INTERRUPT */
#define PMU_DUMMY_IF_DUMMY15              BIT(1)           /**< DUMMY15 INTERRUPT */

/// ------ bitmap for <DUMMY_IC> register ------
#define PMU_DUMMY_IC_DUMMY14              BIT(0)           /**< DUMMY14 INTERRUPT clr */
#define PMU_DUMMY_IC_DUMMY15              BIT(1)           /**< DUMMY15 INTERRUPT clr */

/// ------ bitmap for <WAKE_FLAG> register ------
#define PMU_WAKE_FLAG_TIM0                BIT(0)           /**< timer0 if */
#define PMU_WAKE_FLAG_TIM1                BIT(1)           /**< timer1 if */
#define PMU_WAKE_FLAG_TIM2                BIT(2)           /**< timer2 if */
#define PMU_WAKE_FLAG_WDT                 BIT(4)           /**< wdt if */
#define PMU_WAKE_FLAG_PD0                 BIT(5)           /**< pd0 if */
#define PMU_WAKE_FLAG_PD1                 BIT(6)           /**< pd1 if */
#define PMU_WAKE_FLAG_IIC_S               BIT(7)           /**< s_iic if */
#define PMU_WAKE_FLAG_PMU                 BIT(8)           /**< pmu if */
#define PMU_WAKE_FLAG_GPIO0               BIT(9)           /**< gpio_if[0] */
#define PMU_WAKE_FLAG_GPIO1               BIT(10)          /**< gpio_if[1] */
#define PMU_WAKE_FLAG_GPIO2               BIT(11)          /**< gpio_if[2] */
#define PMU_WAKE_FLAG_GPIO3               BIT(12)          /**< gpio_if[3] */
#define PMU_WAKE_FLAG_GPIO4               BIT(13)          /**< gpio_if[4] */
#define PMU_WAKE_FLAG_GPIO5               BIT(14)          /**< gpio_if[5] */
#define PMU_WAKE_FLAG_GPIO6               BIT(15)          /**< gpio_if[6] */
#define PMU_WAKE_FLAG_GPIO7               BIT(16)          /**< gpio_if[7] */
#define PMU_WAKE_FLAG_ANA                 BIT(17)          /**< ana if */
#define PMU_WAKE_FLAG_DPDM0               BIT(18)          /**< dpdm0 if */
#define PMU_WAKE_FLAG_DPDM1               BIT(19)          /**< dpdm1 if */

/// -----------------------------------------------------------------
///                 IIC_M Registers - V0.1.2
/// -----------------------------------------------------------------
typedef struct {
    __IO uint32_t  CONF;                  /**< 0X4000E000 */
    __IO uint32_t  CTRL;                  /**< 0X4000E004 */
    __I  uint32_t  ST;                    /**< 0X4000E008 */
    __IO uint32_t  ADDR;                  /**< 0X4000E00C */
    __IO uint32_t  DATA;                  /**< 0X4000E010 */
    __O  uint32_t  IC;                    /**< 0X4000E014 */
} IIC_M_TypeDef;
#define IIC_M0 ((IIC_M_TypeDef *)         0X4000E000)
#define IIC_M1 ((IIC_M_TypeDef *)         0X4000F000)

/// ------ bitmap for <CONF> register ------
#define IIC_M_CONF_TIMEOUT_IE             BIT(0)           /**< 30ms timeout interrupt enable */
#define IIC_M_CONF_RX_ACK_IE              BIT(1)           /**< received ACK interrupt enable */
#define IIC_M_CONF_RX_BYTE_IE             BIT(2)           /**< received Byte data interrupt enbale */
#define IIC_M_CONF_STO_IE                 BIT(3)           /**< detected STOP interrupt enable */
#define IIC_M_CONF_RESTA_IE               BIT(4)           /**< RESTART detected interrupt enable */
#define IIC_M_CONF_EN                     BIT(8)           /**< enable module */
#define IIC_M_CONF_IO_EN                  BIT(9)           /**< I2C IO enable */
#define IIC_M_CONF_SLAVE_MODE             BIT(10)          /**< Master/Slave mode select:<1: SLV> Slave mode<0: MST> Master mode */
    #define IIC_M_CONF_SLAVE_MODE_SLV     (1 << 10)        /**< Slave mode */
    #define IIC_M_CONF_SLAVE_MODE_MST     (0 << 10)        /**< Master mode */
#define IIC_M_CONF_SLV_STRETCH            BIT(11)          /**< SCL strentch function, Slave mode only */
#define IIC_M_CONF_PRESCALE(x)            BF(x, 8, 12)     /**< I2C SCL period config: Master mode only:SCL period = (83.33*prescale[7:0] ns)SCL LOW level time= (83.33*prescale[7:1]+3)ns */
#define IIC_M_CONF_PRESCALE_MASK          0X000FF000
#define IIC_M_CONF_PRESCALE_SET(m, x)     m->CONF = (m->CONF & ~IIC_M_CONF_PRESCALE_MASK) | (x)
#define IIC_M_CONF_PRESCALE_GET(m)        (m->CONF & IIC_M_CONF_PRESCALE_MASK) >> 12
#define IIC_M_CONF_PIN_SEL                BIT(20)          /**< <0: GPIO> m_iic use gpio, gpio4/5 is iic_m0 sda/scl, gpio6/7 is iic_m1 sda/scl<1: DPDM>m_iic don't use gpio,use dpdm */
    #define IIC_M_CONF_PIN_SEL_GPIO       (0 << 20)        /**< m_iic use gpio, gpio4/5 is iic_m0 sda/scl, gpio6/7 is iic_m1 sda/scl */
    #define IIC_M_CONF_PIN_SEL_DPDM       (1 << 20)        /**< m_iic don't use gpio,use dpdm */
#define IIC_M_CONF_TIMEOUST_SEL           BIT(21)          /**< Time out condition select:1:  SCL keeps LOW for 30ms0:  FSM keeps no change for 30ms */
#define IIC_M_CONF_HW_SLV                 BIT(22)          /**< Hardware slave mode */
#define IIC_M_CONF_DPDM_ROLE              BIT(23)          /**< DPDM role0:dp as scl，dm as sda1:dm as scl，dm as sda */

/// ------ bitmap for <CTRL> register ------
#define IIC_M_CTRL_HALT                   BIT(0)           /**< FSM hold flag, be set after RX_BYTE_DONE or RX_ACK_DONE,Clear it to continue FSM next step */
#define IIC_M_CTRL_RST                    BIT(1)           /**< reset I2C */
#define IIC_M_CTRL_STO                    BIT(2)           /**< send STOP,  self-clear */
#define IIC_M_CTRL_STA                    BIT(3)           /**< send START ,self-clear */
#define IIC_M_CTRL_RE_STA                 BIT(4)           /**< send RESTART,self-clear */
#define IIC_M_CTRL_TX_ACK                 BIT(5)           /**< respond select:1: respond ACK 0: respond NACK */
#define IIC_M_CTRL_MST_RW                 BIT(6)           /**< master read/write bit config: master only */

/// ------ bitmap for <ST> register ------
#define IIC_M_ST_TIMEOUT_IF               BIT(0)           /**< 30ms timeout interrupt flag */
#define IIC_M_ST_RX_ACK_IF                BIT(1)           /**< received ACK interrupt flag */
#define IIC_M_ST_RX_BYTE_IF               BIT(2)           /**< received Byte data interrupt flag */
#define IIC_M_ST_STO_IF                   BIT(3)           /**< STOP detected interrupt flag */
#define IIC_M_ST_RESTA_IF                 BIT(4)           /**< RESTART detected interrupt flag */
#define IIC_M_ST_SLV_RW                   BIT(5)           /**< received READ/WRITE bit: slave only0: Write signal from master1: Read signal from master */
#define IIC_M_ST_ADDR_MATCH               BIT(6)           /**< address is match with setting value,slave only,RO */
#define IIC_M_ST_RX_RSP                   BIT(7)           /**< received respond<0: NAK> received NACK<1: ACK> received ACK */
    #define IIC_M_ST_RX_RSP_NAK           (0 << 7)         /**< received NACK */
    #define IIC_M_ST_RX_RSP_ACK           (1 << 7)         /**< received ACK */
#define IIC_M_ST_BUSY                     BIT(8)           /**< I2C is busy status */
#define IIC_M_ST_FSM(x)                   BF(x, 4, 24)     /**< FSM status:<0x00: IDLE><0x01: TX_ADDR><0x02: RX_ADDR_ACK><0x03: RX_ADDR><0x04: TX_ADDR_ACK><0x05: RX_DATA><0x06: TX_DATA_ACK><0x07: TX_DATA><0x08: RX_DATA_ACK><0x09: I2C_STOP> */
#define IIC_M_ST_FSM_MASK                 0X0F000000
#define IIC_M_ST_FSM_SET(m, x)            m->ST = (m->ST & ~IIC_M_ST_FSM_MASK) | (x)
#define IIC_M_ST_FSM_GET(m)               (m->ST & IIC_M_ST_FSM_MASK) >> 24
    #define IIC_M_ST_FSM_IDLE             (0x00 << 24)
    #define IIC_M_ST_FSM_TX_ADDR          (0x01 << 24)
    #define IIC_M_ST_FSM_RX_ADDR_ACK      (0x02 << 24)
    #define IIC_M_ST_FSM_RX_ADDR          (0x03 << 24)
    #define IIC_M_ST_FSM_TX_ADDR_ACK      (0x04 << 24)
    #define IIC_M_ST_FSM_RX_DATA          (0x05 << 24)
    #define IIC_M_ST_FSM_TX_DATA_ACK      (0x06 << 24)
    #define IIC_M_ST_FSM_TX_DATA          (0x07 << 24)
    #define IIC_M_ST_FSM_RX_DATA_ACK      (0x08 << 24)
    #define IIC_M_ST_FSM_I2C_STOP         (0x09 << 24)

/// ------ bitmap for <IC> register ------
#define IIC_M_IC_TIMEOUT                  BIT(0)
#define IIC_M_IC_RX_ACK                   BIT(1)
#define IIC_M_IC_RX_BYTE                  BIT(2)
#define IIC_M_IC_STO                      BIT(3)
#define IIC_M_IC_RESTA                    BIT(4)

#endif
