#ifndef __KERNEL_IO_H__
#define __KERNEL_IO_H__
#include "stdint.h"
/**
 * 在头文件中实现 static inline 函数的目的，为了减少函数调用的开销
 * static的作用是每个include该头文件的文件都会复制一份该函数的代码
 * inline的作用是将函数体展开到调用点，避免函数调用的开销
 * 
 * 这么做的缺点：增加程序大小
 */
// 将u8Data写入端口u16Port
static inline void outb(uint16_t u16Port, uint8_t u8Data)
{
    /*
     a：表示寄存器eax/ax/al
     N：表示范围0~255
     d：表示寄存器edx/dx/dl
        Nd：表示取u16Port的低8位作为端口号
    */
    asm volatile ("outb %b0, %w1" :: "a"(u8Data), "Nd"(u16Port):);
}

// 将pAddr处起始的u32WordCnt个字写入端口u16Port
static inline void outsw(uint16_t u16Port, void* pAddr, uint32_t u32WordCnt)
{
    /* outsw：将ds:esi中的内容写入port端口，loader.S中ds已经初始化完毕，这里只需要指定esi即可 */
    asm volatile ("cld; rep outsw" : "+S"(pAddr), "+c"(u32WordCnt) : "d"(u16Port) :);
}

// 从端口u16Port读取1字节数据并返回
static inline uint8_t inb(uint16_t u16Port)
{
    uint8_t u8Data;
    asm volatile ("inb %w1, %b0" : "=a"(u8Data) : "Nd"(u16Port) :);
    return u8Data;
}

// 从端口u16Port读取u32WordCnt个字数据并写入pAddr
static inline void insw(uint16_t u16Port, void* pAddr, uint32_t u32WordCnt)
{
    /**
     * insw：将port端口中的内容读取ds:edi中，loader.S中es已经初始化完毕，这里只需要指定edi即可
     */
    asm volatile ("cld; rep insw" : "+D"(pAddr), "+c"(u32WordCnt) : "d"(u16Port) : "memory");
}

#endif