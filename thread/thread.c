#include "thread.h"
#include "stdint.h"
#include "string.h"
#include "global.h"
#include "memory.h"
#include "debug.h"


#define PG_SIZE 4096

struct task_struct* main_thread;        // 主线程PCB
struct list thread_ready_list;          // 线程就绪队列
struct list thread_all_list;            // 所有线程队列
static struct list_elem* thread_tga;    // 保存队列中的线程结点

extern void switch_to(struct task_struct* cur, struct task_struct* next);

/***********************************
 * @description 获取当前线程的PCB地址
 * @return struct task_struct* 当前线程的PCB地址
 * @author hsl2027
 * @date 2027-01-02
 */
struct task_struct* running_thread()
{
    uint32_t esp;
    asm volatile("mov %%esp, %0" : "=g"(esp) ::);
    return (struct task_struct*)(esp & 0xFFFFF000);
}


/******************************
 * @description 线程要执行函数的启动函数
 * @param func 
 * @param arg 
 * @return void
 * @author hsl2027
 * @date 2027-01-01
 */
static void kernel_thread(thread_func func, void* arg)
{
    func(arg);
}

/*********************************
 * @description 初始化线程栈thread_stack
 * @param pthread 线程栈的起始地址
 * @param func 线程要执行的函数
 * @param func_arg 线程要执行的函数的参数
 * @return void
 * @author hsl2027
 * @date 2027-01-01
 */
void thread_create(struct task_struct* pthread, thread_func func, void* func_arg)
{
    /* 先预留中断使用的栈的空间，可见thread.h定义的结构 */
    pthread->self_kstack -= sizeof(struct intr_task);

    /* 再流出线程栈空间，可见thread.h中定义 */
    pthread->self_kstack -= sizeof(struct thread_stack);
    struct thread_stack* kthread_stack = (struct thread_stack*)pthread->self_kstack;
    kthread_stack->eip = kernel_thread;
    kthread_stack->function = func;
    kthread_stack->func_arg = func_arg;
    kthread_stack->ebp = kthread_stack->ebx = \
    kthread_stack->esi = kthread_stack->edi = 0;
}


/**********************************
 * @description 初始化线程
 * @param pthread 线程的PCB地址
 * @param name 线程的名称
 * @param priority 线程的优先级
 * @return void
 * @author hsl2027
 * @date 2027-01-02
 */
void init_thread(struct task_struct* pthread, char* name, int priority)
{
    memset(pthread, 0, sizeof(struct task_struct));
    strcpy(pthread->name, name);


    if (pthread == main_thread)
    {
        /* 主线程已经初始化，状态为运行中 */
        pthread->status = TASK_RUNNING;
    }
    else
    {
        pthread->status = TASK_READY;
    }
    pthread->priority = priority;
    pthread->self_kstack = (uint32_t*)((uint32_t)pthread + PG_SIZE);
    pthread->stack_magic = THREAD_STACK_MAGIC;   // 魔数
    pthread->ticks = priority;
    pthread->elapsed_ticks = 0;
    pthread->pgdir = NULL;
}


/************************************
 * @description 创建线程
 * @param name 线程的名称
 * @param priority 线程的优先级
 * @param function 线程要执行的函数
 * @param func_arg 线程要执行的函数的参数
 * @return struct task_struct* 线程的PCB地址
 * @author hsl2027
 * @date 2027-01-02
 */
struct task_struct* thread_start(char* name, int priority, \
                            thread_func function, void* func_arg)
{
    /* PCB位于内核空间 */
    struct task_struct* thread = get_kernel_pages(1);       // 申请1个page的内存

    init_thread(thread, name, priority);
    thread_create(thread, function, func_arg);

    // 加入就绪队列
    ASSERT(!elem_find(&thread_ready_list, &thread->general_tag));
    list_append(&thread_ready_list, &thread->general_tag);

    // 加入所有线程队列
    ASSERT(!elem_find(&thread_all_list, &thread->all_list_tag));
    list_append(&thread_all_list, &thread->all_list_tag);


    // asm volatile("movl %0, %%esp; \
    //                 pop %%ebp; pop %%ebx; \
    //                 pop %%edi; pop %%esi; \
    //                 ret"::"g"(thread->self_kstack):"memory");
    return thread;
}