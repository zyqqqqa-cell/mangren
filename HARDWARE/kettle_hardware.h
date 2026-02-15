#ifndef __KETTLE_HARDWARE_H
#define __KETTLE_HARDWARE_H
#include "stm32f10x.h"

// 定义引脚，以后改线只改这里，不用翻代码！
#define PIN_RELAY    GPIO_Pin_5  // PA5
#define PIN_PUMP     GPIO_Pin_6  // PA6
#define PIN_TRIG     GPIO_Pin_1  // PA1
#define PIN_DS18B20  GPIO_Pin_0  // PA0
#define PIN_ECHO     GPIO_Pin_4  // PA4

// 宏定义控制开关
#define RELAY_ON     GPIO_ResetBits(GPIOA, PIN_RELAY) // 低电平触发
#define RELAY_OFF    GPIO_SetBits(GPIOA, PIN_RELAY)
#define PUMP_ON      GPIO_SetBits(GPIOA, PIN_PUMP)    // 高电平触发
#define PUMP_OFF     GPIO_ResetBits(GPIOA, PIN_PUMP)

void Kettle_Hardware_Init(void); // 初始化总入口

#endif
