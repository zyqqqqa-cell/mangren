// stm32f10x_it.c (最终纯净版)

#include "stm32f10x_it.h"
#include "key.h"
#include "usart.h"
#include "delay.h" 




// --- TIM3 中断：只负责扫描按键，然后设置 key_val ---
void TIM3_IRQHandler(void) {
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET) {
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
        KEY_Scan_ISR();
    }
}

// --- USART2 中断：只负责接收语音指令，然后设置 USART2_ReceiveOK ---
void USART2_IRQHandler(void) {
    extern volatile u8 USART2_RxBuffer[], USART2_RxCounter, USART2_ReceiveOK;
    if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) {
        u8 res = USART_ReceiveData(USART2);
        if (USART2_ReceiveOK == 0) {
            USART2_RxBuffer[0] = res; // 只接收单字节 ID
            USART2_RxCounter = 1;
            USART2_ReceiveOK = 1;
        }
    }
}

// --- 只保留 HardFault 作为“保险丝” ---
void HardFault_Handler(void) {
  while (1) {}
}

// --- 其他所有用不到的中断，都应该是空的或被删除 ---
void NMI_Handler(void) {}
void MemManage_Handler(void) { while (1) {} }
void BusFault_Handler(void) { while (1) {} }
void UsageFault_Handler(void) { while (1) {} }
void SVC_Handler(void) {}
void DebugMon_Handler(void) {}
void PendSV_Handler(void) {}
	
	


// --- 新增：实现 USART1 的中断服务函数 ---
void USART1_IRQHandler(void)
{
    u8 res;
    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        res = USART_ReceiveData(USART1);
        
        // 如果缓冲区没满，就把数据放进去
        if (USART1_RxCounter < RX1_BUFFER_SIZE)
        {
            USART1_RxBuffer[USART1_RxCounter++] = res;
        }
        // 注意：我们不再在这里设置 ReceiveOK 标志
        // 而是通过 SysTick 的超时来判断一帧结束
    }
}

