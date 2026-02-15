#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

// --- 定义按键的 ID ---
// 你可以把所有按键都在这里定义好
#define KEY_1_PRES 	1
#define KEY_2_PRES 	2
#define KEY_3_PRES 	3
#define KEY_4_PRES 	4
#define KEY_5_PRES 	5
#define KEY_6_PRES 	6

// --- 函数声明 ---
void KEY_Init(void); // 按键和定时器的初始化
u8   KEY_Scan(u8 mode); // 读取按键值的函数
void KEY_Scan_ISR(void); // <<< 我们需要从外部调用它

#endif
