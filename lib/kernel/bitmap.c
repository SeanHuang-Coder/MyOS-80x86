#include "bitmap.h"
#include "string.h"
#include "debug.h"



/*************************************
 * @description 初始化位图
 * @param pBm 位图指针，指向位图结构体的地址
 * @return void
 * @author hsl2026
 * @date 2026-12-26
 */
void bitmap_init(struct bitmap* pBm)
{
    memset(pBm->bits, 0, pBm->u32BitmapBytesLen);
}

/*************************************
 * @description 测试位图的第bit_idx位是否为1
 * @param pBm 位图指针，指向位图结构体的地址
 * @param u32BitIdx 位图的索引，从0开始
 * @return bool 位图的第u32BitIdx位为1返回true，否则返回false
 * @author hsl2026
 * @date 2026-12-26
 */
bool bitmap_scan_test(struct bitmap* pBm , uint32_t u32BitIdx)
{
    uint32_t byte_idx = u32BitIdx / 8;
    return (pBm->bits[byte_idx] & (BITMAP_MASK << (u32BitIdx % 8))) != 0;
}

/*************************************
 * @description 在位图中申请连续cnt个位，成功则返回其下表，失败，返回-1
 * @param pBm 位图指针，指向位图结构体的地址
 * @param u32Cnt 要申请的位数
 * @return int32_t 第一个申请位的索引，从0开始，失败返回-1
 * @author hsl2026
 * @date 2026-12-26
 */
int32_t bitmap_scan(struct bitmap* pBm, uint32_t u32Cnt)
{
    uint32_t u32ByteIdx = 0;
    int32_t i32BitIdx;
    int32_t i32BitIdxStart;
    uint32_t u32BitLeft;
    uint32_t u32NextBit;
    uint32_t u32Cnt4KBlock;
    // 首先进行字节扫描，查找第一个为0的字节
    while ((0xFF == pBm->bits[u32ByteIdx]) && (u32ByteIdx < pBm->u32BitmapBytesLen))
    {
        u32ByteIdx++;
    }

    // 在内存池中没有连续的u32Cnt个0位
    if (u32ByteIdx >= pBm->u32BitmapBytesLen)
    {
        return -1;
    }
    i32BitIdx = 0;
    /* 若在位图数组范围内的某个字节内找到空闲位，在该字节内逐位比对，返回空闲位的起始索引 */
    while (((uint8_t)(BITMAP_MASK << i32BitIdx)) & pBm->bits[u32ByteIdx])
    {
        i32BitIdx++;
    }
    i32BitIdxStart = u32ByteIdx * 8 + i32BitIdx;
    if (u32Cnt == 1)    // 只申请1个位，直接返回起始索引
    {
        return i32BitIdxStart;
    }
    // 申请多个位，需要判断是否有足够的连续0位
    u32BitLeft = pBm->u32BitmapBytesLen * 8 - i32BitIdxStart;
    u32NextBit = i32BitIdxStart + 1;
    u32Cnt4KBlock = 1;

    i32BitIdxStart = -1;        // 先初始化为-1，表示没有找到连续的0位
    while (u32BitLeft-- >0)
    {
        if (!bitmap_scan_test(pBm, u32NextBit))
        {
            u32Cnt4KBlock++;
        }
        else
        {
            u32Cnt4KBlock = 0;
        }
        if (u32Cnt4KBlock == u32Cnt)
        {
            i32BitIdxStart = u32NextBit - u32Cnt4KBlock + 1;
            break;
        }
        u32NextBit++;
    }

    return i32BitIdxStart;
}

/***************************************
 * @description 设置位图的第bit_idx位为value
 * @param pBm 位图指针，指向位图结构体的地址
 * @param u32BitIdx 位图的索引，从0开始
 * @param bValue 要设置的值，true表示设置为1，false表示设置为0
 * @return void
 * @author hsl2026
 * @date 2026-12-26
 */
void bitmap_set(struct bitmap* pBm, uint32_t u32BitIdx, bool bValue)
{
    ASSERT(((bValue == true) || (bValue == false)) && (pBm != NULL));
    uint32_t u32ByteIdx = u32BitIdx / 8;
    uint32_t u32BitOdd = u32BitIdx % 8;
    if (bValue)
    {
        pBm->bits[u32ByteIdx] |= (BITMAP_MASK << u32BitOdd);
    }
    else
    {
        pBm->bits[u32ByteIdx] &= ~(BITMAP_MASK << u32BitOdd);
    }
}