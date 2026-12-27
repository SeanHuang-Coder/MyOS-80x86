#include "init.h"
#include "print.h"
#include "interrupt.h"
#include "timer.h"
#include "memory.h"

/*************************
 * @description 初始化
 * @param none
 * @return void
 * @author hsl2026
 * @date 2026-12-20
 * @details 所有的初始化都在这里调用
 */
void init_all()
{
    put_str("init_all\n");
    idt_init();                 // 中断初始化
    timer_init();               // 定时器初始化
    memory_init();              // 内存初始化
    put_str("init_all done\n");
}