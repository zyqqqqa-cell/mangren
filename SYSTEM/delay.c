// delay.c (请使用这个最终确认版)

#include "delay.h"

static u8  fac_us = 0;
static u16 fac_ms = 0;


// 初始化 SysTick, HCLK为72MHz
void delay_init()
{
    // 1. 设置 SysTick 时钟源为 HCLK/8 = 9MHz
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
	fac_us = SystemCoreClock / 8000000; // 72/8 = 9, fac_us = 9
	fac_ms = (u16)fac_us * 1000;        // fac_ms = 9000
}

// nus: 要延时的微秒数
void delay_us(u32 nus)
{
	u32 temp;
	SysTick->LOAD = nus * fac_us; // 时间加载
	SysTick->VAL = 0x00;          // 清空计数器
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk ; // 开始倒数
	do
	{
		temp = SysTick->CTRL;
	}
	while((temp & 0x01) && !(temp & (1<<16))); // 等待时间到达
	SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 关闭计数器
	SysTick->VAL = 0X00;      // 清空计数器
}

// nms: 要延时的毫秒数
void delay_ms(u16 nms)
{
	u32 temp;
	SysTick->LOAD = (u32)nms * fac_ms; // 时间加载
	SysTick->VAL = 0x00;           // 清空计数器
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk ; // 开始倒数
	do
	{
		temp = SysTick->CTRL;
	}
	while((temp & 0x01) && !(temp & (1<<16))); // 等待时间到达
	SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 关闭计数器
	SysTick->VAL = 0X00;       // 清空计数器
}
