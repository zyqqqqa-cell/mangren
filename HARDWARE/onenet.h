#ifndef __ONENET_H
#define __ONENET_H

#include "stm32f10x.h"
#include <stdbool.h>

// 配置您的OneNet信息
#define WIFI_SSID       "blind"
#define WIFI_PASS       "123456789"
#define ONENET_IP       "183.230.40.96"
#define ONENET_PORT     1883

bool OneNet_DevLink(void);
void OneNet_Subscribe(void); // <--- 新增这一行
void OneNet_Upload_Data(float temp, int level, int heat_status, int pump_status, int set_temp, int set_level);
void OneNet_Check_Cmd(void); // 检查云端下发的阈值
void OneNet_SendData(void);

#endif
