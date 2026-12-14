#include "interrupt.h"
#include "stdint.h"
#include "global.h"
#include "io.h"
#include "print.h"


#define IDT_DESC_CNT 0x21           // 目前总共支持的中断数 33

#define PIC_M_CTRL 0x20             // 主PIC控制端口
#define PIC_M_DATA 0x21             // 主PIC数据端口
#define PIC_S_CTRL 0xA0             // 从PIC控制端口
#define PIC_S_DATA 0xA1             // 从PIC数据端口



/* 中断门描述符结构体 */
struct gate_desc {
    uint16_t func_offset_low_word;      // 中断处理程序在目标代码内的偏移量低16位
    uint16_t selector;                  // 中断处理程序目标代码段选择子
    uint8_t dcount;                     // 双字计数字段，固定值
    uint8_t attribute;                  // 中断门描述符的属性字段
    uint16_t func_offset_high_word;     // 中断处理程序在目标代码内的偏移量高16位
};



// 中断描述符表
static struct gate_desc idt[IDT_DESC_CNT];

extern intr_handler intr_entry_table[IDT_DESC_CNT];

// 初始化中断门描述符
static void make_idt_desc(struct gate_desc* p_gdesc, uint8_t u8Attr, intr_handler function);
// 初始化中断描述符表
static void idt_desc_init(void);





static void make_idt_desc(struct gate_desc* p_stdesc, uint8_t u8Attr, intr_handler function)
{
    p_stdesc->func_offset_low_word = ((uint32_t)function) & 0x0000FFFF;
    p_stdesc->selector = SELECTOR_K_CODE;
    p_stdesc->dcount = 0;
    p_stdesc->attribute = u8Attr;
    p_stdesc->func_offset_high_word = ((uint32_t)function >> 16) & 0xFFFF;
}

static void idt_desc_init(void)
{
    for ( uint8_t i = 0; i < IDT_DESC_CNT; i++)
    {
        make_idt_desc(&idt[i], IDT_DESC_ATTR_DPL0, intr_entry_table[i]);
    }
    put_str("idt_init done\n");
}

/* 初始化可编程中断控制器8259A */
static void pic_init(void)
{
/* ICW初始化 */
    /* 初始化主片 */
    outb(PIC_M_CTRL, 0x11);     // ICW1，00010001b，级联、边沿触发，需要ICW4
    outb(PIC_M_DATA, 0x20);     // ICW2，起始中断向量0x20
    outb(PIC_M_DATA, 0x04);     // ICW3，设置主片哪个IRQx与从片相连，此处只有IRQ2，00000100b
    outb(PIC_M_DATA, 0x01);     // ICW4，00000001b，主片工作模式为8位 普通嵌套模式，非缓冲模式，手动结束，微处理器类型x86架构

    /* 初始化从片 */
    outb(PIC_S_CTRL, 0x11);     // ICW1，00010001b，级联、边沿触发，需要ICW4
    outb(PIC_S_DATA, 0x28);     // ICW2，起始中断向量0x28
    outb(PIC_S_DATA, 0x02);     // ICW3，设置从片与主片哪个IRQx相连，此处是从与主的IRQ2相连
    outb(PIC_S_DATA, 0x01);     // ICW4，00010001b，从片工作模式为8位 普通嵌套模式，非缓冲模式，手动结束，微处理器类型x86架构

/* OCW设置 */
    /* 屏蔽除时钟中断外的所有中断 */
    outb(PIC_M_DATA, 0xFE);     // 主片OCW1，11111110b，屏蔽所有中断，只保留时钟中断
    outb(PIC_S_DATA, 0xFF);     // 从片OCW1，11111111b，屏蔽所有中断
    put_str("pic_init done\n");
}




void idt_init(void)
{
    put_str("idt_init\n");
    idt_desc_init();    // 初始化中断描述符表
    pic_init();         // 可编程中断控制器初始化

    /* 加载idt */
    uint64_t u64IdtOperand = ((sizeof(idt)-1)|((uint64_t)((uint32_t)idt)<<16));
    asm volatile("lidt %0"::"m"(u64IdtOperand):);
    put_str("idt_init done\n");
}