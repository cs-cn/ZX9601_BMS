#ifndef __TYPES_CC_H__
#define __TYPES_CC_H__

#include "types.h"

// SOP' and SOP" Timing Parameters
#define tVconnStable                        50    //ms, valid range: 0-50

// Vbus and Vconn Timing Parameters
#define tVbusON                             200   //ms, valid range: 0-275
#define tVbusOFF                            500   //ms, valid range: 0-650
#define tVCONNSourceOn                      40    //ms, <=50
#define tVCONNSourceOFF                     20    //ms, <=25
#define tSinkAdj                            50    //ms, valid range: tRpValueChange-60

// DRP Timing Parameters
#define tDRP                                80    //ms, valid range: 50-100
#define dcSRCDRP                            (1/2) //1%, valid range: 30%-70%
#define tdcSRC_DRP                          40    //ms,
#define tDRPTransition                      0     //ms, valid range: 0-1
#define tDRPTry                             130   //ms, valid range: 75-150
#define tDRPTryWait                         500   //ms, valid range: 400-800
#define tTryTimeout                         700   //ms, valid range: 550-1100

// CC Timing Parameters
#define tCCDebounce                         (settings_in_ram.typec.comm.cc_debounce_time)   //ms, valid range: 100-200
#define tPDDebounce                         17    //ms, valid range: 10-20
#define tTryCCDebounce                      15    //ms, valid range: 10-20
#define tErrorRecovery                      240   //ms, valid range: 25-infinite
#define tRpValueChangeBusy                  15    //ms, valid range: 10-20
#define tRpValueChangeIdle                  5     //ms, valid range: 0-5
#define tSRCDisconnect                      (settings_in_ram.typec.comm.unattached_src_time)//2    //ms, valid range: 0-20
#define tVconnDischarge                     100
#define tCCDeglich                          5     //ms, valid range: 0-20
#define tSNKVbusPresent                     50    //ms
#define tSinkDisconnect                     (settings_in_ram.typec.comm.unattached_snk_time)    //ms
// Voltage Parameters
#define vSafe0VMax                          2000   //mV, <= 800
#define vSafe5VMin                          4000  //mV, >= 4750
#define vSafe5VMax                          6000  //mV, <= 5500
#define vVbusPresent                        3700  //mV, valid range: 3600-3600
#define vSinkDisconnect                     3400  //800 ~3670  pps_min_volt * 0.95

#define T_TIMER_DISABLE                     0xffff
#define T_TIMER_TIMEOUT                     0x0

enum cc_rp {
    CCRpNone = 0,
    CCRp80UA,
    CCRp180UA,
    CCRp330UA
};

enum cc_tg_prd {
    CC_TG_PRD_55ms,
    CC_TG_PRD_66ms,
    CC_TG_PRD_75ms,
    CC_TG_PRD_85ms,
    CC_TG_PRD_95ms
};

enum cc_tg_duty {
    CC_TG_DUTY_35, // tRP / tPRD = 35%
    CC_TG_DUTY_50, // tRP / tPRD = 50%
    CC_TG_DUTY_65  // tRP / tPRD = 65%
};

enum bmc_pin {
    PIN_NONE = 0,
    PIN_CC1,
    PIN_CC2,
    PIN_ALL
};

enum cc_state {
    CC_OPEN = 0,
    CC_RA,
    CC_RD,
    CC_RP_USB,
    CC_RP_1P5,
    CC_RP_3P0,
    CC_UNKNOWN
};

enum cc_role {
    CC_ROLE_DIS = 0,
    CC_ROLE_SRC,
    CC_ROLE_SNK,
    CC_ROLE_DRP,
    CC_ROLE_TRYSRC,
    CC_ROLE_TRYSNK,
};


#endif
