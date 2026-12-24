#ifndef __LIB_STRING_H__
#define __LIB_STRING_H__
#include "stdint.h"

#define NULL ((void*)0)


// 内存操作相关函数
void memset(void* pDst, uint8_t u08Val, uint32_t u32Size);
void memcpy(void* pDst, const void* pSrc, uint32_t u32Size);
int memcmp(const void* p1, const void* p2, uint32_t u32Size);

// 字符串操作相关函数
char* strcpy(char* pDst, const char* pSrc);
uint32_t strlen(const char* pStr);
int8_t strcmp(const char* pStr1, const char* pStr2);
char* strchr(const char* pStr, const uint8_t u08Ch);
char* strrchr(const char* pStr, const uint8_t u08Ch);
char* strcat(char* pDst, const char* pSrc);
uint32_t strchrs(const char* pStr, const uint8_t u08Ch);



#endif
