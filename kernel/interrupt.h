#ifndef __KERNEL_INTERRUPT_H__
#define __KERNEL_INTERRUPT_H__

typedef void* intr_handler;

void idt_init(void);

/*
    定义中断的两种状态：
        INTR_OFF: 中断关闭
        INTR_ON: 中断开启
*/
enum intr_status {
    INTR_OFF,       // 中断关闭
    INTR_ON         // 中断开启
};

enum intr_status intr_get_status(void);
enum intr_status intr_set_status(enum intr_status status);
enum intr_status intr_enable(void);
enum intr_status intr_disable(void);


#endif