#include "print.h"
#include "init.h"


int main(void)
{
    put_str("Hello Kernel!\n");
    init_all();
    asm volatile("sti");     // 开启中断
    while (1);
    return 0;
}