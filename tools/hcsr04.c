#include "hcsr04.h"
#include "delay.h"

// 初始化HC-SR04的GPIO
void HCSR04_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOA的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 配置Trig引脚 (PA2) 为推挽输出
    GPIO_InitStructure.GPIO_Pin = HCSR04_TRIG_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(HCSR04_TRIG_PORT, &GPIO_InitStructure);
    GPIO_ResetBits(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN); // 初始拉低

    // 配置Echo引脚 (PA3) 为浮空输入
    GPIO_InitStructure.GPIO_Pin = HCSR04_ECHO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(HCSR04_ECHO_PORT, &GPIO_InitStructure);
}

// 获取距离，单位：厘米(cm)
float HCSR04_GetDistance(void)
{
    u32 echo_time = 0;
    float distance = 0;

    // 1. 发送一个10us以上的高电平触发信号
    GPIO_SetBits(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN);
    delay_us(20);
    GPIO_ResetBits(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN);

    // 2. 等待Echo引脚变为高电平 (开始接收回波)
    //    增加一个超时退出，防止程序卡死
    while(GPIO_ReadInputDataBit(HCSR04_ECHO_PORT, HCSR04_ECHO_PIN) == 0)
    {
        echo_time++;
        delay_us(1);
        if(echo_time > 10000) return -1.0f; // 超时返回-1
    }
    
    echo_time = 0; // 清零计时器

    // 3. Echo变为高电平后，开始计时
    while(GPIO_ReadInputDataBit(HCSR04_ECHO_PORT, HCSR04_ECHO_PIN) == 1)
    {
        echo_time++;
        delay_us(1); // 每次计时1us
        if(echo_time > 30000) return -2.0f; // 超时返回-2，对应约5米
    }

    // 4. 计算距离
    // 距离(cm) = (高电平时间(us) * 声速(340m/s)) / 2
    //          = (echo_time * 340 * 100 cm) / (1000000 us * 2)
    //          = echo_time * 0.017
    distance = (float)echo_time * 0.017f;

    return distance;
}

