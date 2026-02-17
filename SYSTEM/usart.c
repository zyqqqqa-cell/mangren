#include "usart.h"

#pragma import(__use_no_semihosting)
struct __FILE { int handle; };
FILE __stdout;
void _sys_exit(int x) { x = x; }
int fputc(int ch, FILE *f) {
    while((USART1->SR & 0x40) == 0);
    USART1->DR = (u8) ch;
    return ch;
}

// --- 新增：定义 USART1 (WiFi) 的全局缓冲区变量 ---
volatile u8  USART1_RxBuffer[RX1_BUFFER_SIZE];
volatile u16 USART1_RxCounter = 0;
volatile u8  USART1_ReceiveOK = 0; // 0:未接收完, 1:接收到一帧数据
// --- 串口2 缓冲区定义 ---
volatile u8 USART2_RxBuffer[RX2_BUFFER_SIZE];
volatile u8 USART2_RxCounter = 0;
volatile u8 USART2_ReceiveOK = 0;


// usart.c -> 替换成这个最终的、带中断的 USART1_Init

// 您可以把这段代码，放到您的 usart.c 文件里

#include "usart.h" // 假设 usart.h 里有函数声明

void USART1_Init(u32 bound)
{
    // --- 1. 定义所需的所有结构体变量 ---
    GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // --- 2. 开启硬件时钟 ---
    // a. 开启 GPIOA 的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    // b. 开启 USART1 的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    // c. 开启 AFIO (复用功能) 的时钟，对于串口是必须的
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	
    // --- 3. 配置 GPIO 引脚 ---
    
    // a. 配置 PA9, 作为 USART1 的发送引脚 (TX)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    // 模式必须是“复用推挽输出”
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
   
    // b. 配置 PA10, 作为 USART1 的接收引脚 (RX)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    // 模式必须是“浮空输入”或“上拉输入”
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // --- 4. 配置 USART1 外设参数 ---
	USART_InitStructure.USART_BaudRate = bound; // 设置波特率
	USART_InitStructure.USART_WordLength = USART_WordLength_8b; // 8位数据
	USART_InitStructure.USART_StopBits = USART_StopBits_1; // 1位停止位
	USART_InitStructure.USART_Parity = USART_Parity_No; // 无校验
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 无硬件流控
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx; // 同时开启接收和发送
    USART_Init(USART1, &USART_InitStructure);
	
    // --- 5. 配置并开启 USART1 的接收中断 ---
    // 当硬件接收到一个字节的数据时，触发中断
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    // --- 6. 配置 NVIC (中断控制器) ---
    // 设置中断优先级分组。在整个程序中，这句只应执行一次！
    // 最好把它放在 main 函数的最开头。
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); 
    
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn; // 选择 USART1 的中断通道
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1; // 响应优先级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; // 使能这个中断通道
    NVIC_Init(&NVIC_InitStructure);
	
    // --- 7. 使能 USART1 外设 ---
    // 完成所有配置后，最后再启动串口
    USART_Cmd(USART1, ENABLE);
}


void USART2_Init(u32 bound) {
     GPIO_InitTypeDef GPIO_InitStructure;
		USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 1. 开启所有需要的时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);

    // 2. 明确地、独立地配置 PA2 (TX2) 为复用推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 3. 明确地、独立地配置 PA3 (RX2) 为浮空输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	// 4. 配置 USART2 外设 (不变)
    USART_InitStructure.USART_BaudRate = bound;
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		USART_InitStructure.USART_StopBits = USART_StopBits_1;
		USART_InitStructure.USART_Parity = USART_Parity_No;
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART2, &USART_InitStructure);
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
	
    USART_Cmd(USART2, ENABLE);
}

void USART2_SendByte(u8 byte) {
    while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
    USART_SendData(USART2, byte);
}


