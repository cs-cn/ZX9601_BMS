#ifndef __SC2016_H
#define __SC2016_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
#define SC2016_ADDR_7BIT       0x42U
#define SC2016_CMD_PACKET_LEN  10U
void SC2016_Init(void);
void SC2016_Task1ms(void);
uint8_t SC2016_RefreshNow(void);
uint8_t SC2016_GetSourceMask(void);
uint8_t SC2016_GetSinkMask(void);
uint8_t SC2016_GetReleaseMask(void);
uint8_t SC2016_GetErrorFlags(void);
uint8_t SC2016_PowerSceneIsActive(void);
uint8_t SC2016_IsBusy(void);
#ifdef __cplusplus
}
#endif
#endif /* __SC2016_H */
