#ifndef __HCSR04_H
#define __HCSR04_H

#include "stm32f10x.h"

// 定义Trig和Echo连接的引脚
#define HCSR04_TRIG_PORT    GPIOA
#define HCSR04_TRIG_PIN     GPIO_Pin_2
#define HCSR04_ECHO_PORT    GPIOA
#define HCSR04_ECHO_PIN     GPIO_Pin_3

void HCSR04_Init(void);
float HCSR04_GetDistance(void);

#endif
