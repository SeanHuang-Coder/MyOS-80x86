#include "string.h"
#include "debug.h"

// TODO 实现如下相关函数

// 内存操作相关函数
/********************************
 * @description 设定内存区域为指定值
 * @param pDst 目标内存区域指针
 * @param u08Val 设定值
 * @param u32Size 设定大小
 * @return void
 * @author hsl2026
 * @date 2026-12-25
 */
void memset(void* pDst, uint8_t u08Val, uint32_t u32Size)
{
    ASSERT(pDst != NULL);
    uint8_t* p08Dst = (uint8_t*)pDst;
    while(u32Size--)
    {
        *p08Dst++ = (uint8_t)u08Val;
    }
}

/*******************************
 * @description 复制内存区域
 * @param pDst 目标内存区域指针
 * @param pSrc 源内存区域指针
 * @param u32Size 复制大小
 * @return void
 * @author hsl2026
 * @date 2026-12-25
 */
void memcpy(void* pDst, const void* pSrc, uint32_t u32Size)
{
    ASSERT(pDst != NULL && pSrc != NULL);
    uint8_t* p08Dst = (uint8_t*)pDst;
    uint8_t* p08Src = (uint8_t*)pSrc;
    while(u32Size--)
    {
        *p08Dst++ = *p08Src++;
    }
}

/*******************************
 * @description 对比内存区域
 * @param p1 内存区域1指针
 * @param p2 内存区域2指针
 * @param u32Size 对比大小
 * @return int
 * @author hsl2026
 * @date 2026-12-25
 */
int memcmp(const void* p1, const void* p2, uint32_t u32Size)
{
    ASSERT(p1 != NULL && p2 != NULL);
    uint8_t* p081 = (uint8_t*)p1;
    uint8_t* p082 = (uint8_t*)p2;
    while(u32Size--)
    {
        if(*p081++ != *p082++)
        {
            return (*p081 > *p082)? 1: -1;
        }
    }
    return 0;
}

// 字符串操作相关函数
/*******************************
 * @description 复制字符串
 * @param pDst 目标字符串指针
 * @param pSrc 源字符串指针
 * @return char* 目标字符串指针
 * @author hsl2026
 * @date 2026-12-25
 */
char* strcpy(char* pDst, const char* pSrc)
{
    ASSERT(pDst != NULL && pSrc != NULL);
    char* pCh = pDst;
    while((*pCh++ = *pSrc++));
    return pDst;
}

/*******************************
 * @description 计算字符串长度
 * @param pStr 字符串指针
 * @return uint32_t 字符串长度
 * @author hsl2026
 * @date 2026-12-25
 */
uint32_t strlen(const char* pStr)
{
    ASSERT(pStr != NULL);
    uint32_t u32Len = 0;
    while(*pStr++ != '\0')
    {
        u32Len++;
    }
    return u32Len;
}

/*******************************
 * @description 对比字符串
 * @param pStr1 字符串1指针
 * @param pStr2 字符串2指针
 * @return int 对比结果，0表示相等，1表示pStr1大于pStr2，-1表示pStr1小于pStr2
 * @author hsl2026
 * @date 2026-12-25
 */
int8_t strcmp(const char* pStr1, const char* pStr2)
{
    ASSERT(pStr1 != NULL && pStr2 != NULL);
    while (*pStr1 != 0 && *pStr1 == *pStr2)
    {
        pStr1++;
        pStr2++;
    }

    return (*pStr1 < *pStr2)? -1: (*pStr1 > *pStr2);
}

/******************************
 * @description 查找字符
 * @param pStr 字符串指针
 * @param u08Ch 字符
 * @return char* 字符指针
 * @author hsl2026
 * @date 2026-12-25
 */
char* strchr(const char* pStr, const uint8_t u08Ch)
{
    ASSERT(pStr != NULL);
    while(*pStr != 0)
    {
        if (*pStr == u08Ch)
        {
            return pStr;
        }
        pStr++;
    }
    return NULL;
}

/******************************
 * @description 查找字符（从后往前）
 * @param pStr 字符串指针
 * @param u08Ch 字符
 * @return char* 字符指针
 * @author hsl2026
 * @date 2026-12-25
 */
char* strrchr(const char* pStr, const uint8_t u08Ch)
{
    ASSERT(pStr != NULL);
    char* pCh = NULL;
    while (*pStr != 0)
    {
        if (*pStr == u08Ch)
        {
            pCh = (char*)pStr;
        }
        pStr++;
    }
    return pCh;
}

/*****************************
 * @description 连接字符串
 * @param pDst 目标字符串指针
 * @param pSrc 源字符串指针
 * @return char* 目标字符串指针
 * @author hsl2026
 * @date 2026-12-25
 */
char* strcat(char* pDst, const char* pSrc)
{
    ASSERT(pDst != NULL && pSrc != NULL);
    char* pCh = pDst;
    while(*pCh != 0)
    {
        pCh++;
    }
    while((*pCh++ = *pSrc++));
    return pDst;
}

/*****************************
 * @description 查找字符（从后往前）
 * @param pStr 字符串指针
 * @param u08Ch 字符
 * @return uint32_t 字符数量
 * @author hsl2026
 * @date 2026-12-25
 */
uint32_t strchrs(const char* pStr, const uint8_t u08Ch)
{
    ASSERT(pStr != NULL);
    uint32_t u32Cnt = 0;
    while (*pStr != 0)
    {
        if (*pStr == u08Ch)
        {
            u32Cnt++;
        }
        pStr++;
    }
    return u32Cnt;
}