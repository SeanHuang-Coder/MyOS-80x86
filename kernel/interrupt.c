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

#define EFLAGS_IF  0x00000200       // eflags寄存器中的IF位
#define GET_EFLAGS(EFLAG_VAR)   asm volatile("pushfl; popl %0" : "=g"(EFLAG_VAR))   // 获取eflags寄存器的值并保存到EFLAG_VAR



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
char* intr_name[IDT_DESC_CNT];          // 保存异常名称
intr_handler idt_table[IDT_DESC_CNT];   // 中断处理函数中具体的处理函数

// 初始化中断门描述符
static void make_idt_desc(struct gate_desc* p_gdesc, uint8_t u08Attr, intr_handler function);
// 初始化中断描述符表
static void idt_desc_init(void);
// 通用中断处理函数，一般用于处理异常中断
static void general_intr_handler(uint8_t u08IntVecNum);
// 初始化异常中断处理函数
static void exception_init(void);



static void make_idt_desc(struct gate_desc* p_stdesc, uint8_t u08Attr, intr_handler function)
{
    p_stdesc->func_offset_low_word = ((uint32_t)function) & 0x0000FFFF;
    p_stdesc->selector = SELECTOR_K_CODE;
    p_stdesc->dcount = 0;
    p_stdesc->attribute = u08Attr;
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

/******************************************
 * @description: 初始化可编程中断控制器8259A
 * @param none
 * @return void
 * @author hsl2026
 * @date 2026-12-20
 * @details 初始化可编程中断控制器8259A，设置主片和从片的中断向量、工作模式、触发方式等
 */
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


/****************************************
 * @description: 通用中断处理函数，一般用于处理异常中断
 * @param u08IntVecNum: 中断向量号
 * @return void
 * @author hsl2026
 * @date 2026-12-20
 * @details 通用中断处理函数，一般用于处理异常中断
 */
static void general_intr_handler(uint8_t u08IntVecNum)
{
    if (u08IntVecNum == 0x27 || u08IntVecNum == 0x2f)
    {
        /* 
            IRQ7 和IRQ15 会产生伪中断，无需处理
            产生伪中断的原因有许多，比如中断线路上电气信号异常、中断请求本身有问题...
            在本虚拟机的接口中，IRQ7 和IRQ15 分别接的是并口1和保留，他们两个无法通过IMR寄存器屏蔽，所以这里单独处理
        */
        return;
    }
    put_str("int vector: 0x");
    put_int(u08IntVecNum);
    put_char('\n');
}

/**********************************
 * @description: 初始化异常中断处理函数
 * @param none
 * @return void
 * @author hsl2026
 * @date 2026-12-20
 * @details 初始化异常中断处理函数，将所有异常中断处理函数统一设置为general_intr_handler，后续根据需要修改
 */
static void exception_init(void)
{
    for ( uint8_t i = 0; i < IDT_DESC_CNT; i++)
    {
        idt_table[i] = general_intr_handler;    // 中断处理函数统一设置为general_intr_handler，后续根据需要修改
        intr_name[i] = "unknown";               // 先统一将中断处理函数名称设置为"unknown"
    }
    // 对异常名称进行一个一个的初始化
    intr_name[0] = "#DE Divide Error";
    intr_name[1] = "#DB Debug Exception";
    intr_name[2] = "NMI Interrupt";
    intr_name[3] = "#BP Breakpoint Exception";
    intr_name[4] = "#OF Overflow Exception";
    intr_name[5] = "#BR BOUND Range Exceeded Exception";
    intr_name[6] = "#UD Invalid Opcode Exception";
    intr_name[7] = "#NM Device Not Available Exception";
    intr_name[8] = "#DF Double Fault Exception";
    intr_name[9] = "Coprocessor Segment Overrun";
    intr_name[10] = "#TS Invalid TSS Exception";
    intr_name[11] = "#NP Segment Not Present";
    intr_name[12] = "#SS Stack Fault Exception";
    intr_name[13] = "#GP General Protection Exception";
    intr_name[14] = "#PF Page-Fault Exception";
    // intr_name[15] 第15项是intel保留项，未使用
    intr_name[16] = "#MF x87 FPU Floating-Point Error";
    intr_name[17] = "#AC Alignment Check Exception";
    intr_name[18] = "#MC Machine-Check Exception";
    intr_name[19] = "#XF SIMD Floating-Point Exception";
}


/****************************************
 * @description: 获取当前eflags IF的状态
 * @param none
 * @return enum intr_status
 * @author hsl2026
 * @date 2026-12-23
 * @details 获取当前eflags IF的状态，用于判断中断是否开启
 */
enum intr_status intr_get_status()
{
    uint32_t eflags = 0;
    GET_EFLAGS(eflags);
    return (eflags & EFLAGS_IF) ? INTR_ON : INTR_OFF;
}


/***************************************
 * @description: 设置中断状态
 * @param status: 中断状态
 * @return enum intr_status
 * @author hsl2026
 * @date 2026-12-23
 * @details 设置中断状态，返回旧中断状态
 */
enum intr_status intr_set_status(enum intr_status status)
{
    return (status & INTR_ON) ? intr_enable() : intr_disable();
}

/***************************************
 * @description: 开启中断
 * @param none
 * @return enum intr_status
 * @author hsl2026
 * @date 2026-12-23
 * @details 开启中断，返回旧中断状态
 */
enum intr_status intr_enable()
{
    enum intr_status old_status;
    if (INTR_OFF == intr_get_status())
    {
        old_status = INTR_OFF;
        asm volatile("sti" :::"memory");
        return old_status;
    }
    else
    {
        old_status = INTR_ON;
        return old_status;
    }
}

/**************************************
 * @description: 关闭中断
 * @param none
 * @return enum intr_status
 * @author hsl2026
 * @date 2026-12-23
 * @details 关闭中断，返回旧中断状态
 */
enum intr_status intr_disable()
{
    enum intr_status old_status;
    if (INTR_OFF == intr_get_status())
    {
        old_status = INTR_OFF;
        return old_status;
    }
    else
    {
        old_status = INTR_ON;
        asm volatile("cli" :::"memory");
        return old_status;
    }
}





/********************************
 * @description: 初始化中断描述符表IDT
 * @param none
 * @return void
 * @author hsl2026
 * @date 2026-12-20
 * @details 初始化中断描述符表IDT，将所有中断门描述符初始化为general_intr_handler，后续根据需要修改
 */
void idt_init(void)
{
    put_str("idt_init\n");
    idt_desc_init();    // 初始化中断描述符表
    exception_init();   // 初始化异常中断处理函数
    pic_init();         // 可编程中断控制器初始化

    /* 加载idt */
    uint64_t u64IdtOperand = ((sizeof(idt)-1)|((uint64_t)((uint32_t)idt)<<16));
    asm volatile("lidt %0"::"m"(u64IdtOperand):);
    put_str("idt_init done\n");
}