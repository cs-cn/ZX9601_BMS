#ifndef _USER_ASSERT_H__
#define _USER_ASSERT_H__


#if ENABLE_USER_ASSERT

#define USER_ASSERT(expr) \
    do { \
        if (!(expr)) { \
            custom_assert_fail(#expr, __FILE__, __LINE__); \
        } \
    } while(0)
    void assert_test(void);
#else
// 禁用断言：空操作，编译器会优化掉
#define CUSTOM_ASSERT(expr) ((void)0)
#endif
    
    
    
    
#endif
