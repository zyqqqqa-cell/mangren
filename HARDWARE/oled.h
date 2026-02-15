#ifndef __OLED_H
#define __OLED_H

#include "stm32f10x.h"

// --- 修改这里的引脚定义 ---
#define OLED_SCLK_PORT  GPIOA       // SCL 时钟线接在 A 口
#define OLED_SCLK_PIN   GPIO_Pin_5  // 具体是 PA5

#define OLED_SDIN_PORT  GPIOA       // SDA 数据线接在 A 口
#define OLED_SDIN_PIN   GPIO_Pin_7  // 具体是 PA7

// 这些宏的名字，要和你示例代码里的完全一致！
#define OLED_SCLK_Clr() GPIO_ResetBits(OLED_SCLK_PORT, OLED_SCLK_PIN)
#define OLED_SCLK_Set() GPIO_SetBits(OLED_SCLK_PORT, OLED_SCLK_PIN)

#define OLED_SDIN_Clr() GPIO_ResetBits(OLED_SDIN_PORT, OLED_SDIN_PIN)
#define OLED_SDIN_Set() GPIO_SetBits(OLED_SDIN_PORT, OLED_SDIN_PIN)

// --- OLED_WR_Byte 函数的模式宏 ---
#define OLED_CMD  0	// 写命令
#define OLED_DATA 1	// 写数据

// --- 函数声明 ---
// 把你示例代码里的所有函数声明都拿过来
void OLED_Init(void);
void OLED_Clear(void);
void OLED_Refresh(void);
void OLED_WR_Byte(u8 dat,u8 mode);
void OLED_ShowString(u8 x,u8 y,u8 *chr,u8 size1);	
	

#endif
