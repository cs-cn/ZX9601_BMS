#include "all.h"  

#if  ENABLE_USER_ASSERT
static inline void custom_assert_fail(const char *expr, const char *file, int line)
{
    PRINT((LOG_APP | INFO), "ASSERT: %s @ %s:%d" NEWLINE, expr, file, line);
    while (1); // 或 NVIC_SystemReset();
}


void assert_test(void)
{
    static int16_t a =10;
    
    a--;
    USER_ASSERT(a>0);  // 如果a>0  程序继续运行 如果a出现了小于0的情况，就会报错
}
#endif
