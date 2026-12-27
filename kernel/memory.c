#include "memory.h"
#include "stdint.h"
#include "print.h"

#define PG_SIZE 4096

/******************位图地址定义*********************** 
 * 内核主线程栈顶地址是0xc009f000
 * 内核主线程的PCB地址是0xc009e000
 * PCB占用1个4K page，其开头部分存进程/线程相关信息，尾部部分作为栈使用
 * 
 * 
 * 一个4K的page的位图可表示128MB内存，本系统打算支持最大512MB内存
 * 所以需要4个page的位图来表示512MB内存的虚拟地址，故虚拟地址池的起始地址是0xc00a0000
*/
#define MEM_BITMAP_BASE 0xc009a000

/* 0xc0000000是内核从虚拟地址3G开始的，而0x100000指的是低端1MB内存，
    虚拟地址池的堆区从1MB之后，所以堆区的起始地址是0xc0100000
*/
#define K_HEAP_START 0xc0100000

/* 内存池结构， */
struct pool
{
    struct bitmap poolBitmap;       // 内存池的位图，管理物理内存的占用情况
    uint32_t phyAddrStart;          // 内存池的物理地址起始地址
    uint32_t phySize;               // 内存池大小，单位是byte
};

struct pool kernelPool, userPool;   // 内核内存池和用户内存池
struct virtual_addr kernelVaddr;    // 内核虚拟地址池，用户虚拟地址池在用户自己的进程中定义


/***************************************
 * @description 初始化内存池
 * @return void
 * @author hsl2026
 * @date 2026-12-27
 */
static void memory_pool_init(uint32_t u32AllMem)
{
    put_str("memory_init start\n");
    uint32_t u32PageTableSize = PG_SIZE * 256;                                  // 页目录表(1个) + 页表(255个) 的大小
    uint32_t u32UsedMem = 0x100000 + u32PageTableSize;                          // 已占用的内存大小，单位是byte = 低端1MB空间 + 页表占用空间
    uint32_t u32FreeMem = u32AllMem - u32UsedMem;                               // 可用内存大小，单位是byte

    // 空闲page数量
    uint16_t u16AllFreePages = u32FreeMem / PG_SIZE;                            // 可用内存的page数量
    uint16_t u16KernelFreePages = u16AllFreePages / 2;                          // 内核可用内存的page数量
    uint16_t u16UserFreePages = u16AllFreePages - u16KernelFreePages;           // 用户可用内存的page数量

    // 位图长度
    uint32_t u32KernelBitmapLength = u16KernelFreePages / 8;                    // 内核可用内存的page bitmap的长度，单位是byte
    uint32_t u32UserBitmapLength = u16UserFreePages / 8;                        // 用户可用内存的page bitmap的长度，单位是byte

    // 物理起始地址
    uint32_t u32KernelPhyAddrStart = u32UsedMem;                                // 内核可用内存的物理地址起始地址
    uint32_t u32UserPhyAddrStart = u32UsedMem + u16KernelFreePages * PG_SIZE;   // 用户可用内存的物理地址起始地址

    // 内存池变量重赋值
    kernelPool.phyAddrStart = u32KernelPhyAddrStart;
    userPool.phyAddrStart = u32UserPhyAddrStart;

    kernelPool.phySize = u16KernelFreePages * PG_SIZE;
    userPool.phySize = u16UserFreePages * PG_SIZE;

    kernelPool.poolBitmap.u32BitmapBytesLen = u32KernelBitmapLength;
    userPool.poolBitmap.u32BitmapBytesLen = u32UserBitmapLength;

    kernelPool.poolBitmap.bits = (uint8_t*)MEM_BITMAP_BASE;
    userPool.poolBitmap.bits = (uint8_t*)(MEM_BITMAP_BASE + u32KernelBitmapLength);

    /******************** 输出内存池信息 **********************/
    put_str("kernelPoolBitmapStart: ");
    put_int((uint32_t)kernelPool.poolBitmap.bits);
    put_str("  kernelPoolPhyAddrStart: ");
    put_int(kernelPool.phyAddrStart);
    put_str("\n");

    put_str("userPoolBitmapStart:");
    put_int((uint32_t)userPool.poolBitmap.bits);
    put_str("  userPoolPhyAddrStart: ");
    put_int(userPool.phyAddrStart);
    put_str("\n");

    /* 位图初始化 */
    bitmap_init(&kernelPool.poolBitmap);
    bitmap_init(&userPool.poolBitmap);

    /* 内核虚拟地址池初始化 */
    // 内核虚拟地址池的位图长度
    kernelVaddr.vaddrBitmap.u32BitmapBytesLen = u32KernelBitmapLength;
    // 内核虚拟地址池的位图指针
    kernelVaddr.vaddrBitmap.bits = (uint8_t*)(MEM_BITMAP_BASE + u32KernelBitmapLength + u32UserBitmapLength);
    // 内核虚拟地址池的起始地址
    kernelVaddr.vaddrStart = K_HEAP_START;

    bitmap_init(&kernelVaddr.vaddrBitmap);
    put_str("memory_pool_init end\n");
}


void memory_init(void)
{
    put_str("memory_init start\n");
    uint32_t u32TotalMem = (*(uint32_t*)0xB03);
    put_str("total_mem: ");
    put_int(u32TotalMem);
    put_str("\n");
    memory_pool_init(u32TotalMem);
    put_str("memory_init end\n");
}