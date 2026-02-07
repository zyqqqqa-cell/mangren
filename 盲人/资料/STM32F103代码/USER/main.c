/************************************************************************************
							本例程提供自以下店铺：
								Ilovemcu.taobao.com
							实验相关外围扩展模块均来自以上店铺
							作者：神秘藏宝室		

	功能：MOSFET_PIN控制引脚定义的是PC13，控制PC13高低电平控制MOSFET开关
*************************************************************************************/

#include "stm32f10x.h"
#include "delay.h"
#include "MOSFET.h"
#include "usart.h"
#include "rtc.h" 

int main(void)
{	
	delay_init();
	
	NVIC_Configuration(); 	 //设置NVIC中断分组2:2位抢占优先级，2位响应优先级
	uart_init(9600);	 //串口初始化为9600
	
	Init_MOSFET_pin();
	
while(1)
	{
		MOSFET_PIN = 0;			//关闭
		delay_ms(200);delay_ms(200);delay_ms(200);delay_ms(200);delay_ms(200);
		MOSFET_PIN = 1;			//打开
		delay_ms(200);delay_ms(200);delay_ms(200);delay_ms(200);delay_ms(200);
	}
}






