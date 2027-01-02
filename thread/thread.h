#ifndef __THREAD_THREAD_H__
#define __THREAD_THREAD_H__
#include "stdint.h"
#include "list.h"


// 自定义通用函数类型，它将在很多线程函数中作为形参类型
typedef void (*thread_func)(void*);

/* 进程或线程的状态 */
enum task_status
{
    TASK_RUNNING,   // 运行态
    TASK_READY,     // 就绪态
    TASK_BLOCKED,   // 阻塞态
    TASK_WAITING,   // 等待态
    TASK_HANGING,   // 挂起态
    TASK_DIED       // 死亡态
};


/************** 中断栈intr_stack ***********
 * 此结构体用于存储中断时的现场信息：
 * 进程或者线程被外部中断打断时，就会按照此结构以依次压入上下文、寄存器。
 * intr_exit中的出栈操作是此结构体的逆操作，此栈在线程自己的内核栈中位置固定，所以在页的最顶端
 */
struct intr_task
{
    uint32_t vec_no;     // 中断向量号
    uint32_t edi;
    uint32_t esi;
    uint32_t ebp;
    uint32_t esp_dummy;  // pushad把esp也压入，但 sp不断变化，所以会被popad忽略
    uint32_t ebx;
    uint32_t edx;
    uint32_t ecx;
    uint32_t eax;
    uint32_t gs;
    uint32_t fs;
    uint32_t es;
    uint32_t ds;
    /* 以下由CPU从低特权级进入高特权级时压入 */
    uint32_t err_code;         // err_code 会被压入在 eip 之后
    void (*eip)(void);
    uint32_t cs;
    uint32_t eflags;
    void* esp;
    uint32_t ss;
};

/****************** 线程栈 thread_stack *******************
 * 线程自己的栈，用于存储线程中待执行的函数
 * 此结构在线程自己的内核栈中位置不固定，
 * 仅用在 switch_to 时保存线程环境
 * 实际位置取决于实际运行情况
 */
struct thread_stack
{
    uint32_t ebp;
    uint32_t ebx;
    uint32_t edi;
    uint32_t esi;
    /** 线程第一次执行时，eip 指向待调用的函数kernel_thread，其他时候，
     * eip指向switch_to的返回地址
     * 
     * 本质就是线程启动时执行的函数入口，其在内部调用kernel_thread函数
    */
    void (*eip)(thread_func func, void* arg);
    /**** 以下仅供第一次被调度上 cpu 时使用 ****/
    /** 给 kernel_thread 伪造一个「返回地址」的占位，让参数寻址符合调用约定。 */
    void (*unused_retaddr);

    thread_func function;       // 由kernel_thread所调用的函数名
    void* func_arg;             // 由kernel_thread所调用的函数所需要的参数
};

/* 进程和线程的PCB */
struct task_struct
{
    uint32_t* self_kstack;                      // 线程自己的内核栈
    enum task_status status;                    // 线程状态
    char name[16];                              // 线程名称
    uint8_t priority;                           // 线程优先级
    
    uint8_t ticks;                              // 线程在处理器上运行的嘀嗒数
    uint32_t elapsed_ticks;                     // 当前任务在上CPU运行至今占用的CPU嘀嗒数
    
    struct list_elem general_tag;               // 线程在一般的队列中的节点
    struct list_elem all_list_tag;              // 用于线程队列thread_all_list中的节点
    
    uint32_t* pgdir;                            // 进程页表的虚拟地址


    uint32_t stack_magic;                       // 栈的边界标志位，用于检测栈溢出
};

void init_thread(struct task_struct* pthread, char* name, int priority);
struct task_struct* thread_start(char* name, int priority, \
                            thread_func function, void* func_arg);
void thread_create(struct task_struct* pthread, thread_func func, void* func_arg);

#endif