// ds18b20.h (最终标准库版)
#ifndef __DS18B20_H
#define __DS18B20_H

#include "stm32f10x.h"

// 函数声明
void DS18B20_Init(void);
float DS18B20_Get_Temp(void);

#endif
