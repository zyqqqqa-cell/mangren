#include "delay.h"

// 全局毫秒计数器
static volatile u32 g_sysTick_ms = 0;

// 初始化 SysTick，每1ms中断一次
void SysTick_Init(void)
{
    // SystemCoreClock / 1000 表示1秒钟触发1000次，即1ms一次
    if (SysTick_Config(SystemCoreClock / 1000))
    {
        // 初始化失败，卡死
        while (1);
    }
}

// 获取系统当前时间（毫秒）
u32 Get_SysTick_ms(void)
{
    return g_sysTick_ms;
}

// 毫秒延时（非阻塞逻辑，依赖中断）
void delay_ms(u16 nms)
{
    u32 start_time = Get_SysTick_ms();
    // 循环等待直到时间差达到 nms
    while((Get_SysTick_ms() - start_time) < nms);
}

// --- vvv 【【【重点修改：改为软件循环延时】】】 vvv ---
// 微秒延时 (粗略延时，不占用SysTick硬件)
void delay_us(u32 nus)
{
    u32 i;
    // STM32F103 @ 72MHz
    // 简单的估算：72MHz下，一个简单的空循环大约需要耗费数个时钟周期
    // 乘数 10 是一个经验值，您可以根据实际情况微调 (8~12之间)
    // 这种写法虽然不绝对精准，但对于OLED、DHT11等驱动完全足够，且绝对安全
    for(i = 0; i < nus * 10; i++)
    {
        __NOP(); // 空指令，防止编译器把循环优化掉
    }
}
// --- ^^^ 【【【重点修改：改为软件循环延时】】】 ^^^ ---

// 中断服务函数
void SysTick_Handler(void)
{
    g_sysTick_ms++;
}
