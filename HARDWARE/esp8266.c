#include "esp8266.h"
#include "usart.h"
#include "delay.h"
#include <string.h>
#include <stdio.h>

extern volatile u8  USART1_RxBuffer[256];
extern volatile u16 USART1_RxCounter;

// 清空缓存
void ESP8266_Clear(void) {
    memset((void*)USART1_RxBuffer, 0, 256);
    USART1_RxCounter = 0;
}

// 查找字符串
static bool Find_Str(const char* target, u32 timeout_ms) {
    u32 loop_cnt = timeout_ms / 10;
    while(loop_cnt--) {
        if(strstr((const char*)USART1_RxBuffer, target)) return true;
        delay_ms(10);
    }
    return false;
}

// 发送AT指令并等待响应
bool ESP8266_SendCmd(char *cmd, char *res, u32 timeout_ms) {
    ESP8266_Clear();
    printf("%s\r\n", cmd);
    return Find_Str(res, timeout_ms);
}

// 发送原始数据
void ESP8266_SendRaw(u8 *data, u16 len) {
    for(int i=0; i<len; i++) {
        while((USART1->SR & 0X40) == 0);
        USART1->DR = data[i];
    }
}

// 初始化
bool ESP8266_Init(void) {
    ESP8266_SendCmd("AT+RST", "ready", 3000);
    ESP8266_SendCmd("ATE0", "OK", 500);
    return ESP8266_SendCmd("AT+CWMODE=1", "OK", 500);
}
