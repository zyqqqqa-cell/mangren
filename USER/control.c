/**
  ******************************************************************************
  * @file    control.c
  * @author  Your Name
  * @version V1.1
  * @date    2026-xx-xx
  * @brief   Main control logic for the Smart Kettle.
  ******************************************************************************
  */

#include "control.h"
#include "key.h"
#include "usart.h"
#include "delay.h"
#include "oled.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/* Private variables ---------------------------------------------------------*/
// --- 全局状态结构体 ---
Kettle_Status kettle;

// --- 引入来自其他文件的全局“事件”标志 ---
extern volatile u8 key_val;
extern volatile u8 USART2_ReceiveOK;
extern volatile u8 USART2_RxBuffer[];
extern volatile u8 USART2_RxCounter;


void Control_Logic_Init(void) {
    kettle.current_temp = 0.0;
    kettle.current_distance = 99.0;
    kettle.target_temp = 95;
    kettle.target_water_dist = 5;
    kettle.is_heating = 0;
    kettle.is_pumping = 0;
    kettle.current_page = PAGE_HOME;
    kettle.run_mode = MODE_MANUAL;
}


// --- 统一指令处理器 ---
void Command_Handler(void) {
    // --- Part A: 处理语音事件 ---
    if (USART2_ReceiveOK) {
        u8 cmd_id = USART2_RxBuffer[0];
				u8 shi1, ge1;
				int dist_threshold = kettle.target_water_dist;
        printf("[Handler]: Voice CMD ID Received: 0x%X\n", cmd_id);
        
        switch(cmd_id) {
            case 0x15: // “播报温度”
										Voice_Report_Temperature(kettle.current_temp);
										printf("[Handler]: Matched 0x15! Preparing to report...\n");
                break;
            case 0x0B: // “打开/关闭继电器”
                printf("[Handler]: Matched 0x0B! Toggling heater...\n");
                kettle.is_heating = !kettle.is_heating;
                break;
            
            // --- 播报请求 ---
            case 0x16: // 播报实时水量
                Voice_Report_Water_Level();
                break;
            case 0x17: // 播报温度阈值
                Voice_Report_Temperature((float)kettle.target_temp);
                break;
            case 0x18: // 播报水量阈值
                
								
								shi1 = dist_threshold / 10;
								ge1 = dist_threshold % 10;
								
								if (shi1 > 0) 
										{ USART2_SendByte(shi1); delay_ms(200); USART2_SendByte(0x0A); delay_ms(200);}
								USART2_SendByte(ge1); delay_ms(200);
								USART2_SendByte(0x0E); delay_ms(200);
                break;

            // --- 控制指令 (注意：这些码值小于15，在十六进制里是单字母) ---
            case 0x0C: // 停止烧水 (对应继电器 OFF)
                kettle.is_heating = 0;
                printf("Voice: Heating OFF\n");
                break;
            case 0x0D: // 开始加水 (对应水泵 ON)
                kettle.is_pumping = 1;
                printf("Voice: Pump ON\n");
                break;
            case 0x0E: // 停止加水
                kettle.is_pumping = 0;
                printf("Voice: Pump OFF\n");
                break;
            
            // --- 阈值控制 (注意：10在十六进制里是0x0A，15是0x0F) ---
            case 0x0F: // 温度阈值 +1
                kettle.target_temp += 1;
                printf("Voice: Target Temp +1 -> %d\n", kettle.target_temp);
                break;
            case 0x10: // 温度阈值 +5
                kettle.target_temp += 5;
                printf("Voice: Target Temp +5 -> %d\n", kettle.target_temp);
                break;
        }
        USART2_RxCounter = 0;
        USART2_ReceiveOK = 0;
    }
    
    // --- Part B: 处理按键事件 ---
	
    
    if (key_val == 0) return;
    printf("Key Event: %d\n", key_val);

    if (key_val == KEY_6_PRES) {
        kettle.current_page++;
        if (kettle.current_page > PAGE_SET_WATER) kettle.current_page = PAGE_HOME;
    }
    
    if (kettle.current_page == PAGE_SET_TEMP) {
        if (key_val == KEY_4_PRES) kettle.target_temp++;
        if (key_val == KEY_5_PRES) kettle.target_temp--;
    } else if (kettle.current_page == PAGE_SET_WATER) {
        if (key_val == KEY_4_PRES) kettle.target_water_dist--;
        if (key_val == KEY_5_PRES) kettle.target_water_dist++;
    }
    
    if (kettle.current_page == PAGE_HOME) {
        if (kettle.run_mode == MODE_MANUAL) { // 手动模式下才响应
            switch (key_val) {
                case KEY_1_PRES:
									
									 
               
                    Voice_Report_Temperature(kettle.current_temp);
										USART2_SendByte(0x18);
										Voice_Report_Water_Level();
										USART2_SendByte(0x19);
								
                    
								break;
                case KEY_2_PRES: kettle.is_heating = !kettle.is_heating; break;
                case KEY_3_PRES: kettle.is_pumping = !kettle.is_pumping; break;
            }
        }
    }
    key_val = 0;
		
	
}

/**
  * @brief  Handles the automatic control logic based on current status.
  * @param  None
  * @retval None
  */
void Auto_Control_Handler(void) {
    if (kettle.run_mode != MODE_AUTO) {
        return; // 手动模式下，自动逻辑不生效
    }

    // --- 自动加水逻辑 ---
    if (kettle.is_pumping && kettle.current_distance > kettle.target_water_dist) {
        // 任务开启，且水不够，保持加水状态
    } else {
        // 水满了，或者任务被关闭，则停止加水
        kettle.is_pumping = 0;
    }

    // --- 自动加热逻辑 ---
    if (kettle.is_pumping == 0) { // 必须在不加水的前提下
        if (kettle.is_heating && kettle.current_temp < kettle.target_temp) {
            // 任务开启，且温度不够，保持加热状态
        } else {
            // 温度达到，或者任务被关闭，则停止加热
            if (kettle.is_heating && kettle.current_temp >= kettle.target_temp) {
                printf("目标温度已达到，自动停止加热！\n");
            }
            kettle.is_heating = 0;
        }
    } else {
        // 正在加水，为了安全，强制停止加热
        kettle.is_heating = 0;
    }
}


/**
  * @brief  Synchronizes the hardware GPIO state with the software status.
  * @param  None
  * @retval None
  */
void Hardware_Sync(void) {
    // 同步加热继电器 (PB8)
    if (kettle.is_heating) {
        GPIO_ResetBits(GPIOB, GPIO_Pin_8);
    } else {
        GPIO_SetBits(GPIOB, GPIO_Pin_8);
    }

    // 同步水泵 (PA6)
    if (kettle.is_pumping) {
        GPIO_SetBits(GPIOA, GPIO_Pin_6);
    } else {
        GPIO_ResetBits(GPIOA, GPIO_Pin_6);
    }
}


/**
  * @brief  Refreshes the OLED display with the current kettle status.
  * @param  None
  * @retval None
  */
void UI_Refresh(void) {
    char buf[22];
    OLED_Clear();
    switch(kettle.current_page) {
        case PAGE_HOME:
            if (kettle.current_temp <= -100) sprintf(buf, "Temp: ERROR");
            else sprintf(buf, "Temp: %.1f C", kettle.current_temp);
            OLED_ShowString(0, 0, (u8*)buf, 16);
            if (kettle.current_distance < 0) sprintf(buf, "Dist: ERROR");
            else sprintf(buf, "Dist: %.1f cm", kettle.current_distance);
            OLED_ShowString(0, 20, (u8*)buf, 16);
            sprintf(buf, "M:%s H:%s P:%s", 
                    kettle.run_mode == MODE_AUTO ? "AUTO" : "MANU", 
                    kettle.is_heating ? "ON" : "OFF", 
                    kettle.is_pumping ? "ON" : "OFF");
            OLED_ShowString(0, 40, (u8*)buf, 12);
            break;
        case PAGE_SET_TEMP:
            OLED_ShowString(10, 0, (u8*)"--SET TEMP--", 16);
            sprintf(buf, "%d C", kettle.target_temp);
            OLED_ShowString(40, 20, (u8*)buf, 16);
            break;
        case PAGE_SET_WATER:
            OLED_ShowString(0, 0, (u8*)"--SET WATER(cm)--", 12);
            sprintf(buf, "Dist: %d cm", kettle.target_water_dist);
            OLED_ShowString(20, 20, (u8*)buf, 16);
            break;
    }
    OLED_Refresh();
}

/* Private functions ---------------------------------------------------------*/


/**
  * @brief  Sends temperature data to ASR module for broadcasting.
  * @param  None
  * @retval None
  */
// --- 核心修改：真正的、播报实时温度的函数 ---
void Voice_Report_Temperature(float temp) {
    u8 s, g, d1;


    // --- 1. 在串口1打印，让我们自己看到 ---
    printf("\n------ Reporting REAL-TIME Temp via USART2 ------\n");
    printf("Current Temp Value: %.1f C\n", temp);
    
    // --- 2. 分解数字 ---
    if (temp < 0) { temp = 0; } // 暂时不处理负数
    s = ((int)temp % 100) / 10;
    g = (int)temp % 10;
    d1 = (int)(temp * 10) % 10;
		
    if(d1 == 0){d1 = 1 ;}
		
    // --- 3. 依次、有间隔地发送每一个“语音零件” ---
     // --- 发送整数部分 ---
    // 只有当温度大于等于10度时，才需要播报十位数
    if (temp >= 10.0) {
        // 如果十位数是0（比如10.x度），我们不播报
        if (s > 0) {
             printf("Sending -> 0x%02X ('%d')\n", s, s);
             USART2_SendByte(s);
             delay_ms(200);
					
					USART2_SendByte(0x0A);
					delay_ms(200);
        }
    }

    // 发送个位数
    if (g == 0 && temp < 10.0) { // 如果温度是 0.x 度，我们播报“零”
        printf("Sending -> 0x00 ('0')\n");
        USART2_SendByte(0x90);
    } else {
        printf("Sending -> 0x%02X ('%d')\n", g, g);
        USART2_SendByte(g);
    }
    delay_ms(200);

    // --- 发送小数部分 ---
    // 只要有小数，就播报“点”
    if (d1 > 0 || (int)temp != temp) { // 第二个条件是为了处理 x.0 的情况
        printf("Sending -> 0x0A ('点')\n");
        USART2_SendByte(0x0B);
        delay_ms(200);
        
        // 发送小数第一位
        // 按照您的要求，如果小数是0，我们发送1
        u8 d1_to_send = (d1 == 0) ? 1 : d1;
        printf("Sending -> 0x%02X ('%d')\n", d1_to_send, d1);
        USART2_SendByte(d1_to_send);
        delay_ms(200);
    }

    // 发送“度” (ID: 12, Hex: 0x0C)
    printf("Sending -> 0x0C ('度')\n");
    USART2_SendByte(0x0C);
  
    
    printf("------ Real-time Report Finished ------\n\n");
}
// --- 新增：播报水量百分比的函数 ---
void Voice_Report_Water_Level(void) {
    u8 percent; // 水量百分比 (0-100)
    u8 shi, ge; // 百分比的十位数和个位数

    // --- 1. 计算百分比 ---
    if (kettle.current_distance >= KETTLE_FULL_HEIGHT_CM) {
        percent = 0;
    } else if (kettle.current_distance < 0) {
        percent = 0; // 距离错误，也算 0%
    } else {
        percent = (u8)( (KETTLE_FULL_HEIGHT_CM - kettle.current_distance) / KETTLE_FULL_HEIGHT_CM * 100.0f );
    }
    
    // --- 2. 分解百分比为十位和个位 ---
    // 这是正确的分解方法
    shi = percent / 10;
    ge = percent % 10;

    // --- 3. 在串口1打印，方便我们监控 ---
    printf("\n------ Reporting Water Level via USART2 ------\n");
    printf("Current Distance: %.1f cm\n", kettle.current_distance);
    printf("Calculated Percent: %d%% (shi=%d, ge=%d)\n", percent, shi, ge);

    // --- 4. 依次、有间隔地发送播报码 ---
    
    // 发送“当前水量为”的前缀 (假设 ID 是 0x10)
  
    USART2_SendByte(0x0D);
    delay_ms(300);

    // 如果百分比大于等于 10，才播报十位数
    if (shi > 0) {
        printf("Sending -> 0x%02X ('%d')\n", shi, shi);
        USART2_SendByte(shi);
        delay_ms(200);
				USART2_SendByte(0x0A);
        delay_ms(200);
    }

    // 播报个位数
    // 只有在“0%”这种特殊情况下，才需要单独播报“0”
    if (percent == 0) {
        printf("Sending -> 0x00 ('0')\n");
        USART2_SendByte(0x0F);
    } else {
        // 其他情况下，如果个位是0（比如10%，20%），就不播报
        if (ge > 0) {
            printf("Sending -> 0x%02X ('%d')\n", ge, ge);
            USART2_SendByte(ge);
        }
    }
    delay_ms(200);

    

    printf("------ Water Report Task Finished ------\n\n");
}


