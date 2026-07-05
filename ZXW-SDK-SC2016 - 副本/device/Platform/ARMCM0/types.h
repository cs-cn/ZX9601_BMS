#ifndef __TYPES_H__
#define __TYPES_H__

#include <stdint.h>

#define ATTRIBUTE_ISR
#define ATTRIBUTE_WEAK                   __attribute__((weak))

#define bool                             _Bool
#define false                            0
#define true                             1
#define BOOL                             _Bool
#define FALSE                            0
#define TRUE                             1

#define __I                              volatile const /**< permissions: read only */
#define __O                              volatile       /**< permissions: write only */
#define __IO                             volatile       /**< permissions: read / write */

#define MAX(a, b)                        ((a)>(b) ? (a) : (b))
#define MIN(a, b)                        ((a)<(b) ? (a) : (b))
#define ABS1(a)                          (((a) >= 0) ? (a) : (-(a)))
#define ABS2(a, b)                       ((a) > (b) ? ((a) - (b)) : ((b) - (a)))

#define BIT(x)                           (1UL << (x))
#define GET_BIT(x, bit)                  ((x) >> (bit) & 1UL)
#define CLR_BIT(x, bit)                  ((x) &= ~BIT(bit))
#define MASK(x)                          ((1 << (x)) - 1)
#define BF(x, m, s)                      (((x) & MASK(m)) << (s)) /**< bit field */
#define GB(x, m, s)                      (((x) >> (s)) & MASK(m)) /**< get bits field */

#define IN_RANGE_U8(x, min, max)         (((uint8_t)((x) - (min))) <= ((uint8_t)((max) - (min))))
#define IN_RANGE_U16(x, min, max)        (((uint16_t)((x) - (min))) <= ((uint16_t)((max) - (min))))
#define IN_RANGE_U32(x, min, max)        (((uint32_t)((x) - (min))) <= ((uint32_t)((max) - (min))))

#define UNUSED(expr)                     do { (void)(expr); } while(0)
#define ARRAY_SIZE(A)                    (sizeof(A) / sizeof(A[0]))
#define DELAY(x)                         do { \
                                            for(volatile uint32_t i = 0; i < x; i++) \
                                                __NOP(); \
                                         } while(0)

#define GENERATE_ENUM(state)             state,
#define GENERATE_HANDLER(state)          state##_State,
#define GENERATE_STRING(state)           #state,

#define COMPILE_TIME_ASSERT(pred) \
    typedef char compile_time_assertion[(!!(pred)) * 2 - 1]
    
#define SWAP16(val) \
    ((((val) & 0xff00) >> 8) | \
     (((val) & 0x00ff) << 8))

#define SWAP32(val) \
    ((((val) & 0xff000000) >> 24) | \
     (((val) & 0x00ff0000) >>  8) | \
     (((val) & 0x0000ff00) <<  8) | \
     (((val) & 0x000000ff) << 24))

#define SWAP64(val) \
    ((((val) & 0xff00000000000000) >> 56) | \
     (((val) & 0x00ff000000000000) >> 40) | \
     (((val) & 0x0000ff0000000000) >> 24) | \
     (((val) & 0x000000ff00000000) >>  8) | \
     (((val) & 0x00000000ff000000) <<  8) | \
     (((val) & 0x0000000000ff0000) << 24) | \
     (((val) & 0x000000000000ff00) << 40) | \
     (((val) & 0x00000000000000ff) << 56))

typedef enum {
    DISABLE  = 0,
    ENABLE  = !DISABLE
} STATE;

typedef enum {
    STATUS_OK,
    STATUS_ERR,
    STATUS_BUSY,
    STATUS_DONE,
    STATUS_TIMEOUT
} STATUS_E;

#ifndef NULL
#define NULL ((void*)0)
#endif

#define CLR_CTIM()

typedef void (*pFunc)(void);
typedef void (*pFuncId)(uint8_t id);
typedef void (*pEventFunc) (uint8_t id, uint8_t event, uint32_t value);

#endif
