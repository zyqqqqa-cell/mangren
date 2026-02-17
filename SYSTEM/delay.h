// delay.h (最终兼容版)

#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"

// --- 函数声明 ---

// 初始化一个1ms一次中断的SysTick时钟
void SysTick_Init(void); 

// 获取系统从启动开始的总毫秒数
u32  Get_SysTick_ms(void); 

// 提供一个传统的、阻塞式的毫秒延时
void delay_ms(u16 nms); 

// (新) 恢复一个阻塞式的微秒延时，它会短暂地“借用”SysTick
void delay_us(u32 nus);

#endif
