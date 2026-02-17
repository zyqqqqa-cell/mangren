// plat_tcp.c (The implementation you were missing)
#include "plat_tcp.h"
#include "usart.h" // 假设您有usart.h，其中定义了 USART1_RxBuffer, USART1_RxCounter
#include "delay.h"  // 假设您有delay.h，其中定义了 delay_ms
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

//======================= 外部变量引用 =======================
extern volatile u8  USART1_RxBuffer[256]; // 假设缓冲区大小为256
extern volatile u16 USART1_RxCounter;

//======================= 内部辅助函数 =======================
static void Clear_Buffer(void) {
    memset((void*)USART1_RxBuffer, 0, 256);
    USART1_RxCounter = 0;
}

static bool SendCommand(const char* cmd, const char* ack, u32 timeout_ms) {
    Clear_Buffer();
    printf("%s\r\n", cmd); // printf 应该重定向到USART1
    
    u32 start_time = time_count_ms(); // 使用SDK的时间接口
    while (time_count_ms() - start_time < timeout_ms) {
        if (strstr((const char*)USART1_RxBuffer, ack)) {
            return true;
        }
    }
    // 超时后打印收到的内容，用于调试
    printf("AT TIMEOUT: CMD: %s, Expected: %s, Received: %s\r\n", cmd, ack, (char*)USART1_RxBuffer);
    return false;
}

//======================= 核心接口实现 =======================

/**
 * @brief 建立TCP连接 (实现)
 * @note  这个函数将负责初始化Wi-Fi并连接到服务器
 */
handle_t plat_tcp_connect(const uint8_t *host, uint16_t port, uint32_t timeout_ms)
{
    // 1. 初始化Wi-Fi模块
    if (!SendCommand("ATE0", "OK", 1000)) return -1; // 关闭回显
    if (!SendCommand("AT", "OK", 1000)) return -1;
    
    // 2. 确保进入Station模式
    if (!SendCommand("AT+CWMODE=1", "OK", 2000)) return -1;

    // 3. 检查Wi-Fi连接状态
    if (!SendCommand("AT+CWJAP?", "OK", 5000)) {
        // 如果没有连接，则执行连接
        char cmd_buf[128];
        sprintf(cmd_buf, "AT+CWJAP=\"blind\",\"123456789\"");
        if (!SendCommand(cmd_buf, "WIFI GOT IP", 15000)) return -1;
    }
    
    // 4. 【【【核心】】】设置为TCP透传模式
    if (!SendCommand("AT+CIPMODE=1", "OK", 2000)) return -1;

    // 5. 连接到目标服务器
    char cmd_buf[128];
    sprintf(cmd_buf, "AT+CIPSTART=\"TCP\",\"%s\",%d", host, port);
    if (!SendCommand(cmd_buf, "CONNECT", 8000)) {
         // 兼容某些固件只回OK的情况
        if (!strstr((const char*)USART1_RxBuffer, "OK")) return -1;
    }

    // 6. 准备开始透传
    if (!SendCommand("AT+CIPSEND", ">", 2000)) return -1;
    
    // 清空缓冲区，准备好纯净的数据传输
    Clear_Buffer();

    // 在这个SDK架构中，返回值通常是一个象征性的句柄，比如 1
    // 因为AT指令模式下，我们只有一个TCP连接
    return 1; 
}

/**
 * @brief 发送TCP数据 (实现)
 * @note  在透传模式下，直接发送裸数据
 */
int32_t plat_tcp_send(handle_t handle, void *buf, uint32_t len, uint32_t timeout_ms)
{
    if (handle != 1) return -1;

    // 在透传模式下，直接通过串口发送数据
    for(uint32_t i = 0; i < len; i++) {
        while(!(USART1->SR & USART_SR_TXE));
        USART1->DR = ((uint8_t*)buf)[i];
    }
    
    // AT指令的透传模式，发送后无法得知对方是否收到
    // 这里简单地返回发送的长度，上层协议栈(Paho)会处理ACK
    return len;
}

/**
 * @brief 接收TCP数据 (实现)
 * @note  在透传模式下，直接从串口缓冲区读取
 */
int32_t plat_tcp_recv(handle_t handle, void *buf, uint32_t len, uint32_t timeout_ms)
{
    if (handle != 1) return -1;

    u32 start_time = time_count_ms();
    while (time_count_ms() - start_time < timeout_ms) {
        if (USART1_RxCounter > 0) {
            uint16_t read_len = (USART1_RxCounter < len) ? USART1_RxCounter : len;
            
            memcpy(buf, (void*)USART1_RxBuffer, read_len);
            
            // 重要：更新缓冲区
            // 将未读的数据前移
            memmove((void*)USART1_RxBuffer, (void*)(USART1_RxBuffer + read_len), USART1_RxCounter - read_len);
            USART1_RxCounter -= read_len;
            
            return read_len;
        }
    }
    
    return 0; // 超时
}

/**
 * @brief 断开TCP连接 (实现)
 */
int32_t plat_tcp_disconnect(handle_t handle)
{
    if (handle != 1) return -1;

    // 退出透传模式需要特定的转义序列 "+++"
    delay_ms(500);
    printf("+++");
    delay_ms(500);

    // 发送关闭连接指令
    SendCommand("AT+CIPCLOSE", "OK", 2000);
    
    return 0;
}
