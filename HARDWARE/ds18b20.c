// ds18b20.c (雁翎电子逻辑 + 标准库实现 最终版)

#include "DS18B20.h"
#include "delay.h"

// --- 1. 硬件定义 (标准库方式) ---
#define DS18B20_PORT    GPIOA
#define DS18B20_PIN     GPIO_Pin_0

// --- 2. 内部函数 (GPIO 模式切换) ---
static void DS18B20_IO_OUT(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = DS18B20_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DS18B20_PORT, &GPIO_InitStructure);
}

static void DS18B20_IO_IN(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = DS18B20_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(DS18B20_PORT, &GPIO_InitStructure);
}

// --- 3. 核心驱动函数 (逻辑不变，实现方式改变) ---

// 复位并检测
static u8 DS18B20_Check(void) {
    u8 retry = 0;
    DS18B20_IO_OUT();
    GPIO_ResetBits(DS18B20_PORT, DS18B20_PIN); // 拉低
    delay_us(750);
    GPIO_SetBits(DS18B20_PORT, DS18B20_PIN);   // 拉高
    DS18B20_IO_IN();
    delay_us(15);
    while(GPIO_ReadInputDataBit(DS18B20_PORT, DS18B20_PIN) && retry < 200) {
        retry++;
        delay_us(1);
    }
    if(retry >= 200) return 1;
    
    retry = 0;
    while(!GPIO_ReadInputDataBit(DS18B20_PORT, DS18B20_PIN) && retry < 240) {
        retry++;
        delay_us(1);
    }
    if(retry >= 240) return 2;
    
    return 0;
}

// 写一个字节
static void DS18B20_WriteByte(u8 dat) {
    u8 i;
    DS18B20_IO_OUT();
    for(i=0; i<8; i++) {
        GPIO_ResetBits(DS18B20_PORT, DS18B20_PIN);
        delay_us(2);
        if(dat & 0x01) GPIO_SetBits(DS18B20_PORT, DS18B20_PIN);
        else GPIO_ResetBits(DS18B20_PORT, DS18B20_PIN);
        delay_us(60);
        GPIO_SetBits(DS18B20_PORT, DS18B20_PIN);
        dat >>= 1;
        delay_us(2);
    }
}

// 读一个字节
static u8 DS18B20_ReadByte(void) {
    u8 i, data = 0;
    for(i=0; i<8; i++) {
        DS18B20_IO_OUT();
        GPIO_ResetBits(DS18B20_PORT, DS18B20_PIN);
        delay_us(2);
        GPIO_SetBits(DS18B20_PORT, DS18B20_PIN);
        DS18B20_IO_IN();
        delay_us(10);
        data >>= 1;
        if(GPIO_ReadInputDataBit(DS18B20_PORT, DS18B20_PIN)) data |= 0x80;
        delay_us(50);
    }
    return data;
}

// --- 4. 对外接口 ---

void DS18B20_Init(void) {
    // 确保 PA0 的时钟已开启 (kettle_hardware.c 会做)
}

		float DS18B20_Get_Temp(void) {
			u16 temp_raw;
			float temperature;
			
			if(DS18B20_Check() != 0) return -200.0;
			DS18B20_WriteByte(0xCC);
			DS18B20_WriteByte(0x44);
			
			// 使用专业的“主动查询”等待
		while(DS18B20_ReadByte() != 0xFF);
			
			if(DS18B20_Check() != 0) return -200.0;
			DS18B20_WriteByte(0xCC);
			DS18B20_WriteByte(0xBE);
			
			temp_raw = DS18B20_ReadByte();
			temp_raw |= (u16)DS18B20_ReadByte() << 8;
			
			temperature = (float)((short)temp_raw) * 0.0625;
			
			return temperature;
		}

