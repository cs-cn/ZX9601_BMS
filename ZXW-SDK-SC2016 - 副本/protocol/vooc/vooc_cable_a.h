#ifndef __VOOC_CABLE_A_H__
#define __VOOC_CABLE_A_H__

#include "types.h"

/**
 * @brief 使用 BQ2202 芯片进行 USB 线缆鉴权
 *
 * @return uint8_t 返回鉴权结果（非零表示鉴权成功）
 */
uint8_t usb_authen_by_bq2202(void);

#endif
