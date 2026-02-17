#include "stm32f10x.h"
#include "delay.h"
#include "usart.h"
#include "oled.h"
#include "kettle_hardware.h"
#include "control.h"
#include "ds18b20.h"
#include "hcsr04.h"
#include "key.h"
#include "esp8266.h"
#include "onenet.h"

// 上传计时器
static uint16_t timeCount = 0;

void All_NVIC_Configuration(void) {
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_InitTypeDef NVIC_InitStructure;
    
    // 串口1 (WiFi/调试)
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    // 其他中断 (按键、语音)... 保持您原来的配置
    NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

int main(void)
{
    SysTick_Init();
    All_NVIC_Configuration();
    
    USART1_Init(115200);
    USART2_Init(9600);
    
    OLED_Init();
    Kettle_Hardware_Init();
    DS18B20_Init();
    HCSR04_Init();
    KEY_Init();
    Control_Logic_Init();

    // 1. 初始化界面
    OLED_Clear();
    OLED_ShowString(0, 0, "System Init...", 16);
    
    // 2. 联网
    ESP8266_Init();
    
    // 循环尝试连接，直到成功
    while(1) {
        OLED_ShowString(0, 2, "Connecting...", 16);
        if(OneNet_DevLink()) {
            OLED_ShowString(0, 2, "OneNet OK!    ", 16);
            break; // 连接成功，跳出循环
        }
        delay_ms(2000);
    }
    
    // 3. 订阅命令 (只需一次)
    OneNet_Subscribe(); // 参数目前没用到，填NULL即可
    
    OLED_Clear();

    // 4. 主循环
    while(1) {
        
        // --- 业务逻辑 ---
        Command_Handler(); // 按键和语音
        Auto_Control_Handler(); // 自动加热/加水
        Hardware_Sync(); // 继电器动作
        UI_Refresh();    // 屏幕刷新
        
        // --- 传感器读取 ---
        kettle.current_temp = DS18B20_Get_Temp();
        
        // --- 定时上传数据 (每3秒) ---
        // 主循环延时100ms，所以计数30次就是3秒
        if(++timeCount >= 30) {
            
            // 读取距离 (比较耗时，放在上传周期里读)
            kettle.current_distance = HCSR04_Get_Distance();
            
            printf("OneNet_SendData\r\n");
            OneNet_SendData(); // 发送所有数据！
            
            timeCount = 0;
        }
        
        // --- 接收处理 (待添加) ---
        // if(USART1_RxCounter > 0) OneNet_RevPro(...);
        
        delay_ms(100); 
    }
}
