#include "hcsr04.h"
#include "delay.h" // 需要微秒延时

// --- 引脚定义 (从 kettle_hardware.c 继承，这里不用重复定义) ---
#define HCSR04_TRIG_PORT    GPIOA
#define HCSR04_TRIG_PIN     GPIO_Pin_1

#define HCSR04_ECHO_PORT    GPIOA
#define HCSR04_ECHO_PIN     GPIO_Pin_4

// --- 对外接口函数 ---

// 初始化函数 (只做一件事：开启 TIM2)
void HCSR04_Init(void)
{
    TIM_Cmd(TIM2, ENABLE);
}

// 获取距离 (单位: cm)
float HCSR04_Get_Distance(void)
{
    u32 time_us = 0;
    
    // 1. 发送一个 >10us 的高电平触发脉冲
    GPIO_SetBits(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN);
    delay_us(20);
    GPIO_ResetBits(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN);

    // 2. 等待 ECHO 引脚从低电平变为高电平 (声波已发出)
    // 增加一个超时退出，防止 ECHO 损坏或未连接时程序卡死
    u16 timeout = 10000;
    while(GPIO_ReadInputDataBit(HCSR04_ECHO_PORT, HCSR04_ECHO_PIN) == 0 && timeout > 0)
    {
        timeout--;
    }
    if (timeout == 0) return -1.0; // 超时，返回错误码

    // 3. ECHO 变高后，清零定时器并开始计时
    TIM_SetCounter(TIM2, 0);
    
    // 4. 等待 ECHO 引脚从高电平变为低电平 (声波已返回)
    timeout = 30000; // 测量距离的超时，大约 5 米
    while(GPIO_ReadInputDataBit(HCSR04_ECHO_PORT, HCSR04_ECHO_PIN) == 1 && timeout > 0)
    {
        timeout--;
    }
    if (timeout == 0) return -2.0; // 超时，返回错误码

    // 5. ECHO 变低后，读取定时器的计数值 (单位: us)
    time_us = TIM_GetCounter(TIM2);
    
    // 6. 计算距离: 距离(cm) = 时间(us) / 58.0
    // 我们做一个简单的有效值判断
    if (time_us > 30000) return -3.0; // 值异常，返回错误码

    return (float)time_us / 58.0;
}
