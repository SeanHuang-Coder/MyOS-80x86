#ifndef __KERNEL_BITMAP_H__
#define __KERNEL_BITMAP_H__
#include "stdint.h"
#include "stdbool.h"

#define BITMAP_MASK 1   // 位操作掩码

struct bitmap
{
    // 位图的字节长度
    uint32_t u32BitmapBytesLen;
    // 位图指针
    uint8_t* bits;
};
void bitmap_init(struct bitmap* pBm);
bool bitmap_scan_test(struct bitmap* pBm , uint32_t u32BitIdx);
int32_t bitmap_scan(struct bitmap* pBm, uint32_t u32Cnt);
void bitmap_set(struct bitmap* pBm, uint32_t u32BitIdx, bool bValue);
#endif
