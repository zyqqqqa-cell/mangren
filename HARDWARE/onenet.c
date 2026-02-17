#include "onenet.h"
#include "esp8266.h"
#include "usart.h"
#include "control.h"
#include "delay.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MQTT_CLIENT_ID  "water"
#define MQTT_USERNAME   "Ef21J3UlCn"
#define MQTT_PASSWORD   "version=2018-10-31&res=products%2FEf21J3UlCn%2Fdevices%2Fwater&et=1924819200&method=sha256&sign=vdIXHplAP4x48jlIQTtmNl7%2BDtHBCQIbHkoxREmzisw%3D"

// 数据上传 Topic
#define TOPIC_DP_POST   "$sys/Ef21J3UlCn/water/dp/post/json"

// 【修正】命令下发订阅 Topic
// 格式: $sys/{pid}/{device-name}/cmd/request/+  (+是通配符，表示接收任意cmdId)
#define TOPIC_CMD_SUB   "$sys/Ef21J3UlCn/water/cmd/request/+"

extern volatile u8  USART1_RxBuffer[256];
extern volatile u16 USART1_RxCounter;

// 辅助：编码长度
static int MQTT_EncodeLength(u8* buf, int length) {
    int pos = 0;
    u8 digit;
    do {
        digit = length % 128;
        length /= 128;
        if (length > 0) digit |= 0x80;
        buf[pos++] = digit;
    } while (length > 0);
    return pos;
}

// 1. 连接OneNet
bool OneNet_DevLink(void) {
    char cmd[128];
    // 连接WiFi
    sprintf(cmd, "AT+CWJAP=\"%s\",\"%s\"", WIFI_SSID, WIFI_PASS);
    if(!ESP8266_SendCmd(cmd, "OK", 15000)) return false;
    
    // 连接TCP
    sprintf(cmd, "AT+CIPSTART=\"TCP\",\"%s\",%d", ONENET_IP, ONENET_PORT);
    ESP8266_SendCmd(cmd, "CONNECT", 5000);
    
    // 构造MQTT Connect包
    u8 packet[256];
    int idx = 0;
    int client_len = strlen(MQTT_CLIENT_ID);
    int user_len = strlen(MQTT_USERNAME);
    int pass_len = strlen(MQTT_PASSWORD);
    int remain_len = 10 + (2+client_len) + (2+user_len) + (2+pass_len);
    
    packet[idx++] = 0x10; 
    idx += MQTT_EncodeLength(&packet[idx], remain_len);
    
    u8 header[] = {0x00,0x04,'M','Q','T','T',0x04,0xC2,0x00,0x64};
    memcpy(&packet[idx], header, 10); idx += 10;
    
    packet[idx++] = client_len >> 8; packet[idx++] = client_len & 0xFF;
    memcpy(&packet[idx], MQTT_CLIENT_ID, client_len); idx += client_len;
    
    packet[idx++] = user_len >> 8; packet[idx++] = user_len & 0xFF;
    memcpy(&packet[idx], MQTT_USERNAME, user_len); idx += user_len;
    
    packet[idx++] = pass_len >> 8; packet[idx++] = pass_len & 0xFF;
    memcpy(&packet[idx], MQTT_PASSWORD, pass_len); idx += pass_len;
    
    sprintf(cmd, "AT+CIPSEND=%d", idx);
    ESP8266_SendCmd(cmd, ">", 500);
    ESP8266_Clear();
    ESP8266_SendRaw(packet, idx);
    
    delay_ms(1000);
    for(int i=0; i<USART1_RxCounter-3; i++) {
        if(USART1_RxBuffer[i]==0x20 && USART1_RxBuffer[i+1]==0x02) return true;
    }
    return false;
}

// 2. 订阅命令 (无参数版本)
void OneNet_Subscribe(void) {
    u8 packet[256];
    int idx = 0;
    int topic_len = strlen(TOPIC_CMD_SUB);
    int remain_len = 2 + 2 + topic_len + 1;
    
    packet[idx++] = 0x82; // SUBSCRIBE
    idx += MQTT_EncodeLength(&packet[idx], remain_len);
    
    packet[idx++] = 0x00; packet[idx++] = 0x01; // Packet ID
    
    packet[idx++] = topic_len >> 8; packet[idx++] = topic_len & 0xFF;
    memcpy(&packet[idx], TOPIC_CMD_SUB, topic_len); idx += topic_len;
    
    packet[idx++] = 0x00; // QoS 0
    
    char cmd[32];
    sprintf(cmd, "AT+CIPSEND=%d", idx);
    ESP8266_SendCmd(cmd, ">", 500); 
    ESP8266_SendRaw(packet, idx);
    
    printf("Sub Sent to %s\r\n", TOPIC_CMD_SUB);
}

// 3. 上传数据 (使用您提供的正确JSON格式)
void OneNet_SendData(void) {
    u8 packet[512];
    char payload[384]; 
    int idx = 0;
    
    // 获取当前状态
    float temp = kettle.current_temp;
    int level = (int)kettle.current_distance;
    int heat_status = kettle.is_heating ? 1 : 0;
    int pump_status = kettle.is_pumping ? 1 : 0;
    int set_temp = kettle.target_temp;
    int set_level = kettle.target_water_dist;

    // 【修正】完全匹配您提供的JSON格式
    sprintf(payload, 
        "{\"id\":123,\"dp\":{"
        "\"temp\":[{\"v\":%.1f}],"
        "\"water\":[{\"v\":%d}],"
        "\"heating\":[{\"v\":%d}],"
        "\"biting\":[{\"v\":%d}],"
        "\"temp_yuzhi\":[{\"v\":%d}],"
        "\"water_yuzhi\":[{\"v\":%d}]"
        "}}", 
        temp, level, heat_status, pump_status, set_temp, set_level
    );
    
    int payload_len = strlen(payload);
    int topic_len = strlen(TOPIC_DP_POST);
    int remain_len = 2 + topic_len + payload_len;
    
    packet[idx++] = 0x30; 
    idx += MQTT_EncodeLength(&packet[idx], remain_len);
    packet[idx++] = topic_len >> 8; packet[idx++] = topic_len & 0xFF;
    memcpy(&packet[idx], TOPIC_DP_POST, topic_len); idx += topic_len;
    memcpy(&packet[idx], payload, payload_len); idx += payload_len;
    
    char cmd[32];
    sprintf(cmd, "AT+CIPSEND=%d", idx);
    ESP8266_SendCmd(cmd, ">", 200); 
    ESP8266_SendRaw(packet, idx);
    printf("Data Sent: T=%.1f, L=%d\r\n", temp, level);
}

// 4. 检查命令 (解析 temp_yuzhi 和 water_yuzhi)
void OneNet_Check_Cmd(void) {
    if(USART1_RxCounter == 0) return;
    
    // 在接收缓冲区查找您定义的键名
    char* p_temp = strstr((char*)USART1_RxBuffer, "\"temp_yuzhi\":");
    char* p_water = strstr((char*)USART1_RxBuffer, "\"water_yuzhi\":");
    
    bool updated = false;
    
    if(p_temp) {
        char* p_val = strchr(p_temp, ':');
        if(p_val) {
            int val = atoi(p_val + 1);
            if(val > 0 && val <= 100) {
                kettle.target_temp = val;
                updated = true;
                printf("Remote Set Temp: %d\r\n", val);
            }
        }
    }
    
    if(p_water) {
        char* p_val = strchr(p_water, ':');
        if(p_val) {
            int val = atoi(p_val + 1);
            if(val > 0 && val <= 100) {
                kettle.target_water_dist = val;
                updated = true;
                printf("Remote Set Water: %d\r\n", val);
            }
        }
    }
    
    if(updated || USART1_RxCounter > 200) {
        ESP8266_Clear();
    }
}
