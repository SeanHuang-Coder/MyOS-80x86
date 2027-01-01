#include "print.h"
#include "init.h"
#include "debug.h"
#include "memory.h"
#include "thread.h"

void k_thread_a(void* arg);


int main(void)
{
    put_str("Hello Kernel!\n");
    init_all();
    thread_start("k_thread_a", 31, k_thread_a, "helloHSL ");
    
    while (1);
    return 0;
}

/****************************
 * @description 
 */
void k_thread_a(void* arg)
{
    /* 用void* 表示通用参数，被调用的函数直到自己需要什么类型的参数，自己转换后再使用 */
    char* para = (char*)arg;
    while(1)
    {
        put_str(para);
    }
}