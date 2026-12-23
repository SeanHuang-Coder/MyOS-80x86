#ifndef __KERNEL_DEBUG_H__
#define __KERNEL_DEBUG_H__

void panic_spin (char* filename, int line, const char* func, const char*condition);
/***********************
 * __VA_ARGS__代表的是所有与...相关的参数
 */
#define PANIC(...) panic_spin(__FILE__, __LINE__, __func__, __VA_ARGS__)

#ifdef NDEBUG
    #define ASSERT(CONDITION) ((void)(0))
#else
/*********************
 * #CONDITION告诉编译器将CONDITION转换为字符串常量
 */
    #define ASSERT(CONDITION) if(CONDITION){}\
                                else { PANIC(#CONDITION); }
#endif
#endif