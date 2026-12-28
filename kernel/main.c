#include "print.h"
#include "init.h"
#include "debug.h"
#include "memory.h"

int main(void)
{
    put_str("Hello Kernel!\n");
    init_all();
    void* addr = get_kernel_pages(3);
    put_str("vaddr = ");
    put_int((uint32_t)addr);
    put_str("\n");
    
    while (1);
    return 0;
}