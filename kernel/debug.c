#include "debug.h"
#include "interrupt.h"
#include "print.h"

/****************************
 * @descritption: 挂起系统，打印错误信息
 * @param filename: 错误发生文件名
 * @param line: 错误发生行号
 * @param func: 错误发生函数名
 * @param condition: 错误条件
 * @return void
 * @author hsl2026
 * @date 2026-12-24
 * @details 挂起系统，打印错误信息，等待用户按键
 */
void panic_spin (char* pFilename, int32_t i32Line, const char* pFunc, const char* pCondition)
{
    /**
     * 禁用中断，防止中断处理程序被调用
     */
    intr_disable();

    put_str("\n\n\n!!!ERROR!!!\n");
    put_str("filename: ");
    put_str(pFilename);
    put_str("\n");

    put_str("line: ");
    put_int(i32Line);
    put_str("\n");

    put_str("func: ");
    put_str(pFunc);
    put_str("\n");

    put_str("condition: ");
    put_str(pCondition);
    put_str("\n");
    while(1);
}