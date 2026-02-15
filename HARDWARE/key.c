#include "key.h"
#include "stm32f10x_tim.h"

// --- 1. 把这些全局变量定义在 .c 文件里 ---
volatile u8 key_val = 0;   // 保存最终的键值 (volatile 关键字防止被优化)

static u8 key_state[6] = {0}; // 保存每个按键的当前状态 (0:松开, 1:按下)s

// --- 定义按键引脚，方便修改 ---
#define KEY1_PORT   GPIOB
#define KEY1_PIN    GPIO_Pin_0

#define KEY2_PORT   GPIOB
#define KEY2_PIN    GPIO_Pin_1

#define KEY3_PORT   GPIOB
#define KEY3_PIN    GPIO_Pin_5

#define KEY4_PORT   GPIOB
#define KEY4_PIN    GPIO_Pin_12

#define KEY5_PORT   GPIOB
#define KEY5_PIN    GPIO_Pin_13 //

#define KEY6_PORT   GPIOB
#define KEY6_PIN    GPIO_Pin_14

#define KEY_LONG_PRESS_TIME 200 // 长按时间，200 * 10ms = 2 秒

// --- KEY_Init() 函数 (初始化 TIM3) ---
void KEY_Init(void) {
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;


    // a. 开启 TIM3 时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    // b. 配置 TIM3 (不变)
    TIM_TimeBaseStructure.TIM_Period = 999;
    TIM_TimeBaseStructure.TIM_Prescaler = 7199;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    // c. 开启 TIM3 的更新中断
    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
    

    // e. 启动 TIM3
    TIM_Cmd(TIM3, ENABLE);
}
// --- 真正的按键扫描函数，将在中断里被调用 ---
void KEY_Scan_ISR(void) {
    u8 i;
    u8 current_key_state[6];
  static u8 key_down[6] = {0}; // 为 6 个按键分别创建按下计数器
static u8 key_up[6] = {0};   // 为 6 个按键分别创建松手计数器

    // --- 依次读取每个按键的当前物理状态 ---
    current_key_state[0] = (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) == 0);
    current_key_state[1] = (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0);
    current_key_state[2] = (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_5) == 0);
    current_key_state[3] = (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0);
    current_key_state[4] = (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0);
    current_key_state[5] = (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0);

    // --- 状态机消抖 ---
    for(i=0; i<6; i++) {
        if (current_key_state[i] == 1) { // 物理按下
            key_down[i]++;
            key_up[i] = 0;
            if (key_down[i] >= 2) { // 连续 20ms 按下
                key_state[i] = 1;
            }
        } else { // 物理松开
            key_up[i]++;
            key_down[i] = 0;
            if (key_up[i] >= 2) { // 连续 20ms 松开
                if (key_state[i] == 1) {
                    key_val = i + 1; // 产生一次“单击”事件
                }
                key_state[i] = 0;
            }
        }
    }
		 
		
		
}


