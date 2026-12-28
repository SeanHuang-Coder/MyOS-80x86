#include "memory.h"
#include "stdint.h"
#include "print.h"
#include "string.h"
#include "stdbool.h"
#include "debug.h"


#define PDE_IDX(addr)   ((addr&0xffc00000)>>22)
#define PTE_IDX(addr)   ((addr&0x003ff000)>>12)

#define PG_SIZE 4096

/******************位图地址定义*********************** 
 * 内核主线程栈顶地址是0xc009f000
 * 内核主线程的PCB地址是0xc009e000
 * PCB占用1个4K page，其开头部分存进程/线程相关信息，尾部部分作为栈使用
 * 
 * 
 * 一个4K的page的位图可表示128MB内存，本系统打算支持最大512MB内存
 * 所以需要4个page的位图来表示512MB内存的虚拟地址，故虚拟地址池的起始地址是0xc00a0000
 * [0xc009a000~0xc009b000)
 * [0xc009b000~0xc00c0000)
 * [0xc00c0000~0xc00d0000)
 * [0xc00d0000~0xc00e0000)
*/
#define MEM_BITMAP_BASE 0xc009a000

/* 0xc0000000是内核从虚拟地址3G开始的，而0x100000指的是低端1MB内存，
    虚拟地址池的堆区从1MB之后，所以堆区的起始地址是0xc0100000
    [0xc00e0000~0xc0100000)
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

/*****************************************
 * @descriptioin 在pf表示的虚拟内存池中申请pg_cnt个虚拟页
 * @param pf 内存池标志位
 * @param pg_cnt 要申请的虚拟页数量
 * @return void*，成功返回申请的虚拟地址，失败返回NULL
 * @author hsl2026
 * @date 2026-12-27
 */
static void* vaddr_get(enum pool_flags pf, uint32_t u32PgCnt)
{
    int32_t i32VaddrStart = 0, i32BitIdxStart = -1;
    uint32_t u32Cnt = 0;
    if (pf == PF_KERNEL)
    {
        i32BitIdxStart = bitmap_scan(&kernelVaddr.vaddrBitmap, u32PgCnt);
        if (i32BitIdxStart == -1)
        {
            return NULL;
        }
        while (u32Cnt < u32PgCnt)
        {
            bitmap_set(&kernelVaddr.vaddrBitmap, i32BitIdxStart + u32Cnt++, true);
        }
        i32VaddrStart = kernelVaddr.vaddrStart + i32BitIdxStart * PG_SIZE;
    }
    else
    {
        // TODO
    }
    return (void*)i32VaddrStart;
}

/*****************************************
 * @description 得到虚拟地址vaddr对应的pte指针
 * @param vaddr 虚拟地址
 * @return uint32_t，pte指针(物理地址)
 * @author hsl2026
 * @date 2026-12-27
 */
uint32_t* pte_ptr(uint32_t vaddr)
{
    // 拿到页表项的物理地址
    uint32_t* pte = (uint32_t*)(0xffc00000 + \
                    ((vaddr & 0xffc00000) >> 10) + \
                    PTE_IDX(vaddr) * 4);
    return pte;
}

/******************************************
 * @description 得到虚拟地址vaddr对应的指针(物理地址)
 * @param vaddr 虚拟地址
 * @return void*，pde指针(物理地址)
 * @author hsl2026
 * @date 2026-12-27
 */
uint32_t* pde_ptr(uint32_t vaddr)
{
    uint32_t* pde = (uint32_t*)((0xfffff000) + PDE_IDX(vaddr) * 4);
    return pde;
}


/*******************************************
 * @description 在pPool只想的物理内存池中分配1个物理页
 * @param pPool 物理内存池指针
 * @return void*，成功返回分配的物理地址，失败返回NULL
 * @author hsl2026
 * @date 2026-12-27
 */
static void* pmalloc(struct pool* pPool)
{
    int32_t i32BitIdxStart = bitmap_scan(&pPool->poolBitmap, 1);
    if (i32BitIdxStart == -1)
    {
        return NULL;
    }
    bitmap_set(&pPool->poolBitmap, i32BitIdxStart, true);
    uint32_t u32PagePhyAddr = pPool->phyAddrStart + i32BitIdxStart * PG_SIZE;
    return (void*)u32PagePhyAddr;
}

/*************************************
 * @description 在页表中添加虚拟地址pAddr与物理地址pPageAddr的映射关系
 * @param pAddr 虚拟地址
 * @param pPageAddr 物理地址
 * @return void
 * @author hsl2026
 * @date 2026-12-27
 */
static void page_table_add(void* pAddr, void* pPageAddr)
{
    uint32_t u32Vaddr = (uint32_t)pAddr;
    uint32_t u32Paddr = (uint32_t)pPageAddr;
    uint32_t* pde = pde_ptr(u32Vaddr);
    uint32_t* pte = pte_ptr(u32Vaddr);

    /* 
        执行*pte，会访问到空的pde，故需要确保pde创建完成后才能执行*pte。
        否则会引起page_fault，所以在*pde为0的时候，pte只能出现在else语句块中的*pde后面
    */
    if (*pde & 0x00000001)  // 0x00000001表示的是页表的P位
    {
        // 页目录项在在内存中存在

        // 页表项在在内存中不存在
        ASSERT(!(*pte & 0x00000001));
        
        if (!(*pte & 0x00000001))
        {
            // 构建页表项
            *pte = (u32Paddr | PG_US_U | PG_RW_W | PG_P_1);
        }
        else
        {
            // else分支绝对不会出现，因为上面ASSERT保证else分支不会出现
            PANIC("pte repeat");
            // 页表项重复，需要更新页表项
            //*pte = (u32Paddr | PG_US_U | PG_RW_W | PG_P_1);
        }
    }
    else
    {
        // 页目录项在在内存中不存在，构建页目录项
        uint32_t u32PdePhyAddr = (uint32_t)pmalloc(&kernelPool);
        *pde = (u32PdePhyAddr | PG_US_U | PG_RW_W | PG_P_1);
        memset((void*)(((uint32_t)pte) & 0xfffff000), 0, PG_SIZE);

        ASSERT(!(*pte & 0x00000001));
        *pte = (u32Paddr | PG_US_U | PG_RW_W | PG_P_1);
    }
}

/**************************************************
 * @description 在pf表示的虚拟内存池中申请u32PgCnt个虚拟页
 * @param pf 内存池标志位
 * @param u32PgCnt 要申请的虚拟页数量
 * @return void*，成功返回申请的虚拟地址，失败返回NULL
 * @author hsl2026
 * @date 2026-12-27
 */
void* malloc_page(enum pool_flags pf, uint32_t u32PgCnt)
{
    ASSERT(u32PgCnt > 0 && (pf ==PF_KERNEL||pf ==PF_USER));
    // 申请虚拟地址空间
    void * pVaddrStart = vaddr_get(pf, u32PgCnt);
    if (pVaddrStart == NULL)
    {
        return NULL;
    }
    // 一页一页的申请物理地址空间，并添加页表映射
    uint32_t u32Vaddr = (uint32_t)pVaddrStart;
     struct pool* pPool = pf == PF_KERNEL ? &kernelPool : &userPool;
     // 
     while (u32PgCnt-- > 0)
     {
        void* pPhyPage = pmalloc(pPool);
        if (pPhyPage == NULL)
        {
            return NULL;
        }
        page_table_add((void*)u32Vaddr, pPhyPage);
        u32Vaddr += PG_SIZE;
     }
     return pVaddrStart;

}

/***************************************************
 * @description 申请u32PgCnt个虚拟页
 * @param u32PgCnt 要申请的虚拟页数量
 * @return void*，成功返回申请的虚拟地址，失败返回NULL
 * @author hsl2026
 * @date 2026-12-27
 */
void* get_kernel_pages(uint32_t u32PgCnt)
{
    void* pVaddrStart = malloc_page(PF_KERNEL, u32PgCnt);
    if (pVaddrStart != NULL)
    {
        memset(pVaddrStart, 0, u32PgCnt * PG_SIZE);
    }
    return pVaddrStart;
}



/****************************
 * @description 内存初始化
 * @param none
 * @return void
 * @author hsl2026
 * @date 2026-12-27
 */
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