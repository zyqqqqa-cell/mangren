
// main.c (最终安全架构版)
#include "stm32f10x.h"
#include "delay.h"
#include "usart.h"
#include "oled.h"
#include "kettle_hardware.h"
#include "control.h"
#include "ds18b20.h"
#include "hcsr04.h"
#include "key.h"
#include <stdio.h>


// --- 新增：中央中断配置函数 ---
void All_NVIC_Configuration(void)
	{
			NVIC_InitTypeDef NVIC_InitStructure;
			// 1. 关键：设置中断优先级分组，整个程序只此一次！
			NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

			// 2. 配置 TIM3 中断 (按键)
			NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
			NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
			NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
			NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
			NVIC_Init(&NVIC_InitStructure);

			// 3. 配置 USART2 中断 (语音/WiFi)
			NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
			NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2; // 优先级比按键低
			NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
			NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
			NVIC_Init(&NVIC_InitStructure);
	}

int main(void)
{
  
		delay_init();
    All_NVIC_Configuration();
    
    Kettle_Hardware_Init();
    USART1_Init(115200);
    USART2_Init(9600);
    
    DS18B20_Init();
    HCSR04_Init();
    KEY_Init();
    Control_Logic_Init();
    OLED_Init();


		while(1) {
			
			 
				
			 
				Command_Handler();

				// 2. “数据”：采集环境信息 (降频)
				
					
				kettle.current_temp = DS18B20_Get_Temp();
				kettle.current_distance = HCSR04_Get_Distance();
				
				
				// 3. “思考”：执行自动控制逻辑
				Auto_Control_Handler();

				// 4. “执行”：将软件状态同步到硬件
				Hardware_Sync();

				// 5. “显示”：刷新 OLED
				UI_Refresh();
				
				// 主循环延时
				delay_ms(100);
								
								
		}
}