#include "stm32f10x.h"
#include "delay.h"
#include "usart.h" 
#include "ds18b20.h"
#include "hcsr04.h"
#include <stdio.h> 
#include "oled.h"

// 1. 定义所有按键的引脚
#define BUTTON1_PORT    GPIOB
#define BUTTON1_PIN     GPIO_Pin_0

#define BUTTON2_PORT    GPIOB
#define BUTTON2_PIN     GPIO_Pin_1

#define BUTTON3_PORT    GPIOB
#define BUTTON3_PIN     GPIO_Pin_5

#define BUTTON4_PORT    GPIOB
#define BUTTON4_PIN     GPIO_Pin_6

#define BUTTON5_PORT    GPIOB
#define BUTTON5_PIN     GPIO_Pin_7

#define BUTTON6_PORT    GPIOB
#define BUTTON6_PIN     GPIO_Pin_8

// 1. 定义水泵MOSFET控制引脚
#define PUMP_MOSFET_PORT    GPIOB
#define PUMP_MOSFET_PIN     GPIO_Pin_9

// --- 1. 定义系统运行模式 ---
typedef enum {
    MODE_NORMAL,      // 正常待机模式
    MODE_SET_TEMP,    // 设置温度模式
    MODE_SET_LEVEL    // 设置水量模式
} SystemMode;


// 确保您的项目中，Button_Init, Pump_MOSFET_Init, is_button_pressed 这几个函数
// 都有完整的、正确的实现。
void Button_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = BUTTON1_PIN | BUTTON3_PIN | BUTTON4_PIN | BUTTON5_PIN | BUTTON6_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void Pump_MOSFET_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = PUMP_MOSFET_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    GPIO_SetBits(GPIOB, PUMP_MOSFET_PIN);
}

u8 is_button_pressed(u16 GPIO_Pin)
{
    if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin) == 0) return 1;
    return 0;
}



int main(void)
{
    // --- 1. 初始化所有状态变量 (和之前一样) ---
    float current_temp = 0.0;
    float current_dist = 0.0;
    SystemMode current_mode = MODE_NORMAL;
    float target_temp = 85.0;
    float target_dist = 5.0;
    char buffer[20]; // 用于格式化字符串
    
    u8 btn1_pressed = 0, btn4_pressed = 0, btn5_pressed = 0, btn6_pressed = 0;
    
    // --- 2. 初始化所有硬件模块 ---
    delay_Init();
    OLED_Init();      // 初始化OLED
    DS18B20_Init();
    HCSR04_Init();
    Button_Init();
    Pump_MOSFET_Init();

    // --- 3. 开机画面 ---
    OLED_Clear();
    OLED_ShowString(4, 16, (u8*)"Smart Kettle", 16);
    OLED_ShowString(28, 40, (u8*)"V2.0", 16);
    delay_ms(1500);
    OLED_Clear();
    
    while(1)
    {
        // --- 4. 传感器数据读取 ---
        current_temp = DS18B20_Read_Temperature();
        current_dist = HCSR04_GetDistance();

        // --- 5. OLED 显示界面 (替代所有printf) ---
        // 第一行：显示当前温度
        sprintf(buffer, "Temp: %.1f C", current_temp);
        OLED_ShowString(0, 0, (u8*)buffer, 16);

        // 第二行：显示当前水位(距离)
        sprintf(buffer, "Dist: %.1f cm", current_dist);
        OLED_ShowString(0, 16, (u8*)buffer, 16);
        
        // 第三行：显示当前模式
        if(current_mode == MODE_NORMAL)    OLED_ShowString(0, 32, (u8*)"Mode: Normal ", 16); // 加空格防止残留
        if(current_mode == MODE_SET_TEMP)  OLED_ShowString(0, 32, (u8*)"Mode: Set Temp", 16);
        if(current_mode == MODE_SET_LEVEL) OLED_ShowString(0, 32, (u8*)"Mode: Set Level", 16);
        
        // 第四行：显示目标值
        sprintf(buffer, "Tgt: %.0fC, %.0fcm", target_temp, target_dist);
        OLED_ShowString(0, 48, (u8*)buffer, 16);

        // --- 6. 按键逻辑 (和之前一样，只是把printf换成了OLED显示) ---

        // == 按钮6: 切换模式 (单击) ==
        if(is_button_pressed(BUTTON6_PIN) && !btn6_pressed)
        {
            btn6_pressed = 1;
            current_mode = (SystemMode)((current_mode + 1) % 3);
            // 模式的显示已经在上面的UI刷新部分完成了，这里无需额外操作
        }
        else if(!is_button_pressed(BUTTON6_PIN))
        {
            btn6_pressed = 0;
        }

        // == 按钮4: 增加 (连发) ==
        if(is_button_pressed(BUTTON4_PIN))
        {
            if(current_mode == MODE_SET_TEMP) { target_temp += 0.5f; }
            if(current_mode == MODE_SET_LEVEL){ target_dist -= 0.2f; if(target_dist < 0) target_dist = 0; }
            delay_ms(100); // 控制连发速度
        }

        // == 按钮5: 减少 (连发) ==
        if(is_button_pressed(BUTTON5_PIN))
        {
            if(current_mode == MODE_SET_TEMP) { target_temp -= 0.5f; }
            if(current_mode == MODE_SET_LEVEL){ target_dist += 0.2f; }
            delay_ms(100);
        }
        
        // == 按钮1: 播报状态 (我们用OLED闪烁一下作为“播报”提示) ==
        if(is_button_pressed(BUTTON1_PIN) && !btn1_pressed)
        {
            btn1_pressed = 1;
            // 闪烁屏幕，代替printf
            OLED_Clear();
            OLED_ShowString(20, 24, (u8*)"Reporting...", 16);
            delay_ms(500);
            OLED_Clear();
        }
        else if(!is_button_pressed(BUTTON1_PIN))
        {
            btn1_pressed = 0;
        }

        // == 按钮3: 手动加水 (直接控制) ==
        if(is_button_pressed(BUTTON3_PIN))
        {
            GPIO_ResetBits(GPIOB, PUMP_MOSFET_PIN); // 开启水泵
        }
        else
        {
            GPIO_SetBits(GPIOB, PUMP_MOSFET_PIN); // 关闭水泵
        }
    }
}
