#ifndef __BLUETOOTH_H
#define __BLUETOOTH_H

#include "main.h"

void Bluetooth_Init(void);
void Bluetooth_SendString(const char *str);
void Bluetooth_SendFormat(const char *fmt, ...);
uint8_t Bluetooth_HasData(void);
char* Bluetooth_GetLine(void);
void Bluetooth_ClearBuffer(void);

#endif
