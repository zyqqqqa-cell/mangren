#include "delay.h"

static u8 fac_us = 0;
static u16 fac_ms = 0;

// 初始化延时函数
// 当HCLK为72MHz时，fac_us=72, fac_ms=72000
void delay_Init(void)
{
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8); // 选择外部时钟  HCLK/8
    fac_us = SystemCoreClock / 8000000; // 为系统时钟的1/8
    fac_ms = (u16)fac_us * 1000;
}

// 微秒延时
void delay_us(u32 nus)
{
    u32 temp;
    SysTick->LOAD = nus * fac_us; // 时间加载
    SysTick->VAL = 0x00; // 清空计数器
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk; // 开始倒数
    do
    {
        temp = SysTick->CTRL;
    } while ((temp & 0x01) && !(temp & (1 << 16))); // 等待时间到达
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 关闭计数器
    SysTick->VAL = 0x00; // 清空计数器
}

// 毫秒延时
void delay_ms(u16 nms)
{
    u32 temp;
    SysTick->LOAD = (u32)nms * fac_ms; // 时间加载(SysTick->LOAD为24bit)
    SysTick->VAL = 0x00; // 清空计数器
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk; // 开始倒数
    do
    {
        temp = SysTick->CTRL;
    } while ((temp & 0x01) && !(temp & (1 << 16))); // 等待时间到达
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 关闭计数器
    SysTick->VAL = 0x00; // 清空计数器
}
