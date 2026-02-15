// control.h (最终函数声明完整版)

#ifndef __CONTROL_H
#define __CONTROL_H

#include "stm32f10x.h"
#define KETTLE_FULL_HEIGHT_CM 10.0f // 水壶总高度 (cm)
// --- 1. 页面状态枚举 ---
typedef enum {
    PAGE_HOME,
    PAGE_SET_TEMP,
    PAGE_SET_WATER
} Page_State;

// --- 2. 运行模式枚举 ---
typedef enum {
    MODE_MANUAL,
    MODE_AUTO
} Run_Mode;

// --- 3. 烧水壶全局状态结构体 ---
typedef struct {
    float current_temp;
    float current_distance;
    int target_temp;
    int target_water_dist;
    u8 is_heating;
    u8 is_pumping;
    Page_State current_page;
    Run_Mode run_mode;
} Kettle_Status;

// --- 4. 声明全局变量 ---
extern Kettle_Status kettle;

// --- 5. 声明所有全局函数 ---
void Control_Logic_Init(void);
void Auto_Control_Handler(void);
void Hardware_Sync(void);
void UI_Refresh(void);
void Voice_Report_Water_Level(void);
void Voice_Report_Temperature(float temp);
		

#endif
