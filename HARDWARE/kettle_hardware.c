// kettle_hardware.c -> 替换成这个“完全体”

#include "kettle_hardware.h"

void Kettle_Hardware_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
	 TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure; // <<< 新增 TIM 初始化结构体


    // 开启所有用到的时钟：A, B, C, 和 AFIO
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);
	
	 RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE); // <<< 新增 TIM2 时钟


    // ==========================================
    //           统一配置 GPIOA
    // ==========================================
    // -- 串口引脚 --
    // PA9 (TX) -> 复用推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // PA10 (RX) -> 浮空输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // -- 传感器 & 执行器引脚 --
    // PA0, PA1, PA5, PA6
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // PA4 (Echo) -> 上拉输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
		
		// --- 新增：语音模块的引脚 ---
    // PA2 (USART2_TX) -> 配置为复用推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
		
		// PA3 (USART2_RX) -> 配置为浮空输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);


    // ==========================================
    //           统一配置 GPIOB (按键和OLED)
    // ==========================================
    // -- 按键 --
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_5 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

  
    
    // ==========================================
    //           统一配置 GPIOC (LED)
    // ==========================================
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
		
		
		// --- 新增：继电器引脚 ---
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8; // <<< PB8
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
		
		// ==========================================
    //           3. 统一配置外设 (TIM2)
    // ==========================================
    TIM_TimeBaseStructure.TIM_Period = 65535;
    TIM_TimeBaseStructure.TIM_Prescaler = 71; // 72MHz / 72 = 1MHz
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    // 注意：这里我们先不 TIM_Cmd(TIM2, ENABLE)，在需要用的时候再开
    

    // ==========================================
    //           设置引脚初始状态
    // ==========================================
    RELAY_OFF; 
    PUMP_OFF;
    GPIO_SetBits(GPIOC, GPIO_Pin_13); // LED OFF
		GPIO_SetBits(GPIOB, GPIO_Pin_8);
}
