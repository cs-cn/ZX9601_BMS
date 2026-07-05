#ifndef __CONFIG_H__
#define __CONFIG_H__

//V2.2.6
#define VERSION_HARD     0XAA
#define VERSION_BYTE0    2
#define VERSION_BYTE1    2
#define VERSION_BYTE2    6
#define VERSION_BYTE3    0

#define PB603_2006_8815_3C_100W            0
#define PB601_2006_8911_3C_30W            0
#define PB631_2017_2C2A_22W            1
#define PB621_2016_2C2A_30W            0
#define PB612_2007_8911_2C1A_30W            0
#define PB603_2006_8815_3C_140W_TEST            0
#define SC2167_8002_2C1A_100W            0
#define PB603_2006_8808_1C_140W   0

#define SC2016_REG_MODE             (0)
#define SC2016_SC2017_3C1A             (0)//2016/2017的CCB的两个CC分开使用，此宏关闭的话，不会影响正常的应用。
//默认是CC1_B留在C2那里；CC2_B可以放在A1或A2那里，让其变成L线。2：CC2_B放在A1(PORT2)，3：CC2_B放在A2(PORT3)
//注意“.port_type” “.is_typec” “.emarker_en = 0” “.insert_vbus_high” 按C口配置回来。.charge[3]或.charge[2]也要配置好
#define CC2_PORT             (3)

#define USER_2016                  (1)

//串口和I2C从机会冲突，只能二选一

#define ENABLE_ONE_MOS             (1)      
#define ENABLE_USER_UART           (0)
#define ENABLE_USER_I2C_SOFT       (0)
#define ENABLE_DCDC_SELF_TEST      (0)
#define ENABLE_PORT_SELF_INSERTION (0)
#define ENABLE_DEBUG_MODE          (1)
#define ENABLE_PORT_BYPASS         (1)
#define ENABLE_SOFT_PROJECT        (1)
#define ENABLE_POWER_ALLOCATION    (1)
#define ENABLE_USER_CAPACITY       (1)
#define ENABLE_USER_NTC            (1)
#define ENABLE_USER_DISPLAY        (1)
#define ENABLE_IICS_APP            (0)
#define ENABLE_MANUAL_SHUTDOWN     (1)
#define ENABLE_PORT_LIGHT_LOAD     (1)     
#define ENABLE_2016_INIT           (0)     
#define ENABLE_USER_WIRELESS       (1)  //开启无线充
#define ENABLE_USER_TFT_UART       (0)
#define ENABLE_USER_KEY            (1)
#define ENABLE_USER_ASSERT         (1) 
#define ENABLE_USER_TFT_IIC        (0) 
#define ENABLE_USER_PWM_LED        (0) 
#define ENABLE_8570_BMS            (0)  // 8570BMS
#define ENABLE_8580_BMS            (0)  // 8580BMS
#define ENABLE_DPDM_IICS           (0)  // DPDM做IICS接口
#define ENABLE_DPDM_UART           (0)  // DPDM做UART接口
#define ENABLE_USER_NFC            (0)  

#define ENABLE_DCDC_SC8815 (1)//加密的时候需要把没用到的给注释掉
#define ENABLE_DCDC_SC8911 (1)
#define ENABLE_DCDC_SC8910 (1)
#define ENABLE_DCDC_SC8933 (1)
#define ENABLE_DCDC_SC2016 (1)
#define ENABLE_DCDC_SC8808 (1)

// LOG输出
//***********************************************************************//
#define LOG_EN                      (0)     // 是否打开LOG输出
#define IO_LOG_EN                   (0)     // 是否使用IO软件模拟UART
#define IO_LOG_PIN                  (GPIO0) // 软件UART使用的IO
#define IO_DEBUG                    (0)
#define LOG_ENABLE_LEVEL            (INFO | DEBUG | ERR)
#define LOG_ENABLE_MODULE           ( LOG_APP \
                                    | LOG_TYPEC \
                                    | LOG_PD \
                                    | LOG_DPDM \
                                    | LOG_AFCP \
                                    | LOG_UFCS \
                                    | LOG_DRIVER \
                                    | LOG_PORT \
                                    | LOG_PROTECT \
                                    | LOG_POWER \
                                    | LOG_SLEEP \
                                    | LOG_SETTINGS \
                                    | LOG_IICM \
                                    | LOG_KEY \
                                    | LOG_IICS \
                                    )
#define LOG_ALL_OFF               (0)


// SLEEP
//***********************************************************************//
#define SLEEP_ENABLE                1     // 休眠开关 0：不休眠  1：休眠
#define SLEEP_MODE                  0     // 休眠模式 0：Sleep, 1: Idle,  2.Standby
#define SLEEP_SHORT_PERIOD          10    // ms
#define SLEEP_SHORT_COUNT           10    // SLEEP_TIME = SLEEP_SHORT_PERIOD * SLEEP_SHORT_COUNT
#define SLEEP_LOOP_PERIOD           3     // ms 需要 >= ADC_DUTY
#define SLEEP_DEBUG                 0     // GPIO电平指示SLEEP状态
#define SLEEP_DEBUG_PIN             GPIO5 // 指示状态的GPIO
//***********************************************************************//

// HARDWARE PROTECT
// 硬件保护开关使能
//***********************************************************************//
#define ENABLE_PROTECT              (0)
#define ENABLE_HARDWARE_OCP         (0) // 硬件OCP的量程太小，用5mohm采样电阻的情况下阈值只有3A/3.6A两种
#define ENABLE_HARDWARE_SCP         (1 && ENABLE_PROTECT)
#define ENABLE_HARDWARE_UVP         (0 && ENABLE_PROTECT)
#define ENABLE_HARDWARE_OVP         (1 && ENABLE_PROTECT)
#define ENABLE_HARDWARE_DPDMOVP     (0 && ENABLE_PROTECT)
#define ENABLE_HARDWARE_CCOVP       (0 && ENABLE_PROTECT)
#define ENABLE_SOFTWARE_LPS         (0 && ENABLE_PROTECT)
#define ENABLE_SOFTWARE_LPS_MOS_OFF (0 && ENABLE_SOFTWARE_LPS)
//***********************************************************************//

#define PORT_NUM             4
#define NTC_NUM              2
#define NTC_LEVEL            7

#define PORT_NONE            0
#define PORT_SOURCE          1
#define PORT_SINK            2
#define PORT_DRP             3
#define PORT_TRYSRC          4
#define PORT_TRYSNK          5

#define BYPASS_EN            0
#define SCP_INTEGRATED_CABLE_EN            0

// SENSE
// SENSE电阻配置，采样电阻/放大倍数
//***********************************************************************//
#define OPTO_DEF_VOL         (5000) // mV, OPTO默认输出电压
#define RSENSE               (5)    // 5mohm
#define RATIO_ADC_TO_VOLTAGE (11) // gain * (2248 / 2048)                   : gain(10 or 15)*2.2mV; 11对应的gain为x10
#define RATIO_ADC_TO_CURRENT (11) // (2248 / 2048) * 1000 / (gain * RSENSE) : gain(40 or 20)*5*2.2mA; 11对应的gain为x20, 5mΩ
//***********************************************************************//

// WDT
//***********************************************************************//
#define WDT_ENABLE                  1
#define WDT_TIME                    1500 // mS
//***********************************************************************//


// DPDM OUT Protocol Enable
#define DPDM_OUT                    (1)
#define APPLE_OUT                   (1)
#define QC2_OUT                     (1)
#define QC3_OUT                     (1)
#define AFC_OUT                     (1)
#define FCP_OUT                     (1)
#define SCP_OUT                     (1)
#define UFCS_OUT                    (1)
#define XIAOMI_TYPEC_CABLE          (0)
#define XIAOMI_OUT                  (0)
#define VOOC_OUT                    (0)
#define VOOC_CABLE                  (0)
#define VOOC_ID_PIN                 (4) // GPIO4
#define TFCP_OUT                    (0)
#define VFCP_OUT                    (0)

// DPDM OUT Protocol Parameter
#define DPDM_DEF_VOL                (5000)
#define DPDM_DEF_CUR                (3000)


// DPDM IN Protocol Enable
#define DPDM_IN                     (1)
#define QC2_IN                      (1)
#define QC3_IN                      (1)
#define AFC_IN                      (1)
#define FCP_IN                      (1)
#define SCP_IN                      (0)
#define UFCS_IN                     (1)
#define VOOC_IN                     (0)
#define TFCP_IN                     (0)
#define VFCP_IN                     (0)


#define FSCP_OUT                    (FCP_OUT || SCP_OUT)
#define AFCP_OUT                    (AFC_OUT || FCP_OUT || SCP_OUT)
#define FSCP_IN                     (FCP_IN || SCP_IN)
#define AFCP_IN                     (AFC_IN || FCP_IN || SCP_IN)

#if 0//SC2006 and SC2016 have been defined in the compiler. If you need to distinguish them in the editor, turn on this switch.
#if PB603_2006_8815_3C_100W\
| PB601_2006_8911_3C_30W\
| PB612_2007_8911_2C1A_30W
#define SC2006  1
// #define SC2016  0
#endif

#if PB621_2016_2C2A_30W\
| PB631_2017_2C2A_22W
// #define SC2006  0
#define SC2016  1
#endif
#endif

#if defined(SC2006)
#define PORT_SOURCE_SAFE_5V_TIME   40
#define PORT_POWER_PSTOP_TIME   10
#define PROTECT_SCP_ID_NUM   2
#endif

#if defined(SC2016)
#define PORT_SOURCE_SAFE_5V_TIME   60
#define PORT_POWER_PSTOP_TIME   50
#define PROTECT_SCP_ID_NUM   4
#endif

#endif
