#ifndef __KERNEL_MEMORY_H__
#define __KERNEL_MEMORY_H__
#include "stdint.h"
#include "bitmap.h"

/* 虚拟地址池，用于虚拟地址管理 */
struct virtual_addr
{
    struct bitmap vaddrBitmap;         // 虚拟地址使用的位图，记录虚拟地址是否被使用
    uint32_t vaddrStart;               // 虚拟地址池的起始地址
};

extern struct pool kernelPool, userPool;
void memory_init(void);

#endif