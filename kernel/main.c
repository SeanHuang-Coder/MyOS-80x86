#include "print.h"
#include "init.h"
#include "debug.h"


int main(void)
{
    put_str("Hello Kernel!\n");
    init_all();
    ASSERT(1==2);
    asm volatile("sti");     // 开启中断
    while (1);
    return 0;
}