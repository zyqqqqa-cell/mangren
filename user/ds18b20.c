#include "ds18b20.h"
#include "delay.h" // 使用我们新的延时模块

// DS18B20 GPIO配置为输出
static void DS18B20_Mode_Out(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = DS18B20_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DS18B20_PORT, &GPIO_InitStructure);
}

// DS18B20 GPIO配置为输入
static void DS18B20_Mode_In(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = DS18B20_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(DS18B20_PORT, &GPIO_InitStructure);
}

// 复位DS18B20
static uint8_t DS18B20_Reset(void)
{
    uint8_t presence;
    DS18B20_Mode_Out();
    GPIO_ResetBits(DS18B20_PORT, DS18B20_PIN);
    delay_us(500);
    DS18B20_Mode_In();
    delay_us(60);
    presence = GPIO_ReadInputDataBit(DS18B20_PORT, DS18B20_PIN);
    delay_us(420);
    return presence;
}

// 省略 Read_Byte 和 Write_Byte (它们不需要改动)
// ... (为了简洁，这里省略，请保留您原有的 Read_Byte 和 Write_Byte 函数)
// 写一个字节
static void DS18B20_Write_Byte(uint8_t data)
{
    uint8_t i;
    DS18B20_Mode_Out();
    for (i = 0; i < 8; i++)
    {
        if (data & 0x01)
        {
            GPIO_ResetBits(DS18B20_PORT, DS18B20_PIN);
            delay_us(2);
            GPIO_SetBits(DS18B20_PORT, DS18B20_PIN);
            delay_us(60);
        }
        else
        {
            GPIO_ResetBits(DS18B20_PORT, DS18B20_PIN);
            delay_us(60);
            GPIO_SetBits(DS18B20_PORT, DS18B20_PIN);
            delay_us(2);
        }
        data >>= 1;
    }
}

// 读一个字节
static uint8_t DS18B20_Read_Byte(void)
{
    uint8_t i, data = 0;
    for (i = 0; i < 8; i++)
    {
        DS18B20_Mode_Out();
        GPIO_ResetBits(DS18B20_PORT, DS18B20_PIN);
        delay_us(2);
        DS18B20_Mode_In();
        data >>= 1;
        if (GPIO_ReadInputDataBit(DS18B20_PORT, DS18B20_PIN))
        {
            data |= 0x80;
        }
        delay_us(60);
    }
    return data;
}

// 初始化DS18B20
void DS18B20_Init(void)
{
    RCC_APB2PeriphClockCmd(DS18B20_CLK, ENABLE);
    DS18B20_Reset();
}

// 读取温度
float DS18B20_Read_Temperature(void)
{
    uint8_t low, high;
    int16_t temp_raw;
    float temp_f;

    if (DS18B20_Reset() != 0) return 0.0f; 

    DS18B20_Write_Byte(0xCC); 
    DS18B20_Write_Byte(0x44);

    delay_ms(750); // 750ms的延时，现在是可靠的了

    if (DS18B20_Reset() != 0) return 0.0f;

    DS18B20_Write_Byte(0xCC);
    DS18B20_Write_Byte(0xBE); 

    low = DS18B20_Read_Byte();  
    high = DS18B20_Read_Byte(); 

    temp_raw = (high << 8) | low;
    temp_f = (float)temp_raw * 0.0625f;

    return temp_f;
}
