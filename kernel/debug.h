#ifndef __KERNEL_DEBUG_H__
#define __KERNEL_DEBUG_H__
#include "stdint.h"

void panic_spin (char* pFilename, int32_t i32Line, const char* pFunc, const char* pCondition);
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