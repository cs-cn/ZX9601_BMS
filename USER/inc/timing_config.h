#ifndef __TIMING_CONFIG_H
#define __TIMING_CONFIG_H

#define KEY_PROG_PORT_LONG_MS      5000U
#define KEY_RESET_LONG_MS          10000U
#define PROG_PORT_ACTIVE_MS        30000U
#define PROG_PORT_BLINK_MS         1000U

#define HOST_COMM_CLICK_COUNT      4U
#define HOST_COMM_CLICK_WINDOW_MS  2000U
#define HOST_COMM_IDLE_TIMEOUT_MS  30000U
#define HOST_COMM_USB_PERIOD_MS    200U
#define HOST_COMM_USB_OFFSET_MS    50U

#define HSIOSC_DIV                 SYSCTRL_HSIOSC_DIV4
#define CPU_Freq                   12000000U
#define C_OT_SLEEP_MS              3000U
#define RTC_WAKE_POLL_PERIOD_S     1U

#endif /* __TIMING_CONFIG_H */
