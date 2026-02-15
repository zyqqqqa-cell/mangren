#ifndef __HCSR04_H
#define __HCSR04_H

#include "stm32f10x.h"

// 函数声明
void HCSR04_Init(void); // 我们依然保留一个 Init 函数，用来开启定时器
float HCSR04_Get_Distance(void);

#endif
