#ifndef __ESP8266_H
#define __ESP8266_H

#include "stm32f10x.h"
#include <stdbool.h>

void ESP8266_Clear(void);
bool ESP8266_SendCmd(char *cmd, char *res, u32 timeout_ms);
void ESP8266_SendRaw(u8 *data, u16 len);
bool ESP8266_Init(void);

#endif
