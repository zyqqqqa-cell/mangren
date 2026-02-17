// usart.h (最终支持双串口接收版)

#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"
#include <stdio.h>

// --- 串口1 的接收缓冲区声明 ---
// --- 新增：为 USART1 (WiFi) 定义一个足够大的缓冲区 ---
#define RX1_BUFFER_SIZE 256 // 256字节，通常足够应付AT指令返回
extern volatile u8  USART1_RxBuffer[RX1_BUFFER_SIZE];
extern volatile u16 USART1_RxCounter;
extern volatile u8  USART1_ReceiveOK;
// --- 串口2 的接收缓冲区声明 ---
#define RX2_BUFFER_SIZE 32
extern volatile u8 USART2_RxBuffer[RX2_BUFFER_SIZE];
extern volatile u8 USART2_RxCounter;
extern volatile u8 USART2_ReceiveOK;


// --- 函数声明 ---
void USART1_Init(u32 bound);
void USART2_Init(u32 bound);
void USART2_SendByte(u8 byte);

#endif
