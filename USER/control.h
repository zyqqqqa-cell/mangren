#ifndef __CONTROL_H
#define __CONTROL_H

#include "stm32f10x.h"

// 定义系统运行模式
#define MODE_MANUAL 0
#define MODE_AUTO   1

// 定义页面
#define PAGE_HOME       0
#define PAGE_SET_TEMP   1
#define PAGE_SET_WATER  2
#define KETTLE_FULL_HEIGHT_CM  20
typedef struct {
    float current_temp;      // 当前温度
    float current_distance;  // 当前水位
    int target_temp;         // 【需要云端控制】目标温度
    int target_water_dist;   // 【需要云端控制】目标水位距离
    u8 is_heating;           // 加热状态
    u8 is_pumping;           // 加水状态
    u8 current_page;
    u8 run_mode;
} Kettle_Status;

// 声明全局变量，让main.c能访问
extern Kettle_Status kettle; 

void Control_Logic_Init(void);
void Command_Handler(void);
void Auto_Control_Handler(void);
void Hardware_Sync(void);
void UI_Refresh(void);
void Voice_Report_Temperature(float temp); // 确保声明了这个
void Voice_Report_Water_Level(void);       // 确保声明了这个

#endif
