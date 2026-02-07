#ifndef __DS18B20_H
#define __DS18B20_H

#include "stm32f10x.h"

// 定义DS18B20连接的GPIO端口和引脚
#define DS18B20_PORT    GPIOA
#define DS18B20_PIN     GPIO_Pin_0
#define DS18B20_CLK     RCC_APB2Periph_GPIOA

// 函数声明
void DS18B20_Init(void);
float DS18B20_Read_Temperature(void);

#endif
