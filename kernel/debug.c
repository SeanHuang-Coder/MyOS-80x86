#include "debug.h"
#include "interrupt.h"
#include "print.h"

void panic_spin (char* filename, int line, const char* func, const char*condition)
{
    /**
     * 禁用中断，防止中断处理程序被调用
     */
    intr_disable();

    put_str("\n\n\n!!!ERROR!!!\n");
    put_str("filename: ");
    put_str(filename);
    put_str("\n");

    put_str("line: ");
    put_int(line);
    put_str("\n");

    put_str("func: ");
    put_str(func);
    put_str("\n");

    put_str("condition: ");
    put_str(condition);
    put_str("\n");
    while(1);
}