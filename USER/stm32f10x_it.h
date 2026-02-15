// stm32f10x_it.h

#ifndef __STM32F10x_IT_H
#define __STM32F10x_IT_H

#include "stm32f10x.h"

// --- 函数声明 ---
// 这是几个系统默认会用到的中断，即使是空的也要声明
void NMI_Handler(void);
void HardFault_Handler(void);
void MemManage_Handler(void);
void BusFault_Handler(void);
void UsageFault_Handler(void);
void SVC_Handler(void);
void DebugMon_Handler(void);
void PendSV_Handler(void);

// 这是我们的 SysTick 和 TIM3 中断
void SysTick_Handler(void);
void TIM3_IRQHandler(void);

#endif /* __STM32F10x_IT_H */
