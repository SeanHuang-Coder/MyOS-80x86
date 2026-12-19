#include "timer.h"
#include "io.h"
#include "print.h"


#define IRQ0_FREQUENCY          100                                     // IRQ0的频率，单位Hz
#define INPUT_FREQUENCY         1193180                                 // 计数器CLK引脚的输入频率，单位Hz
#define COUNTER0_VALUE          (INPUT_FREQUENCY / IRQ0_FREQUENCY)      // 计数器0的初始值，分频值
#define COUNTER0_PORT           0x40                                    // 计数器0的端口号
#define COUNTER_NO              0                                       // 计数器0
#define COUNTER_MODE            2                                       // 计数器0的模式，模式2：是重复计数(本质就是分频)
#define READ_WRITE_LATCH        3                                       // 读写模式
#define PIT_CONTROL_PORT        0x43                                    // PIT控制字端口号

/***********************************
 * @description 设置定时器0的频率
 * @param u08CounterPort 计数器端口号
 * @param u08CounterNo 计数器编号
 * @param u08Rwl 读写模式
 * @param u08CounterMode 计数器工作模式
 * @param u08CounterValue 计数器初始值
 * @return void
 * @author hsl2026
 * @date 2026-12-20
 ***********************************/
static void frequency_set(uint8_t u08CounterPort, uint8_t u08CounterNo, \
                            uint8_t u08Rwl, uint8_t u08CounterMode, \
                            uint16_t u016CounterValue)
{
    // 写入控制字
    outb(PIT_CONTROL_PORT, (uint8_t)(u08CounterNo << 6 | u08Rwl << 4 | u08CounterMode << 1));
    // 向控制字中写入的寄存器的端口写入初始计数值
        // 先写低8位
    outb(u08CounterPort, (uint8_t)(u016CounterValue & 0xFF));
        // 再写高8位
    outb(u08CounterPort, (uint8_t)(u016CounterValue >> 8 & 0xFF));
}

/***********************************
 * @description 定时器初始化
 * @param none
 * @return void
 * @author hsl2026
 * @date 2026-12-20
 * @details 初始化定时器0，设置频率为100Hz，模式为重复计数
 ***********************************/
void timer_init()
{
    put_str("timer_init\n");
    frequency_set(COUNTER0_PORT, COUNTER_NO, \
                    READ_WRITE_LATCH, COUNTER_MODE, \
                    COUNTER0_VALUE);
    put_str("timer_init done\n");
}