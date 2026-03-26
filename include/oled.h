#ifndef __OLED_H
#define __OLED_H

#include "main.h"

// SSD1306 I2C 地址 (0x3C << 1)
#define OLED_ADDR   0x78

void OLED_Init(void);
void OLED_Clear(void);
void OLED_Display(void);
void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t color);
void OLED_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);
void OLED_DrawChar(uint8_t x, uint8_t y, char ch);
void OLED_DrawString(uint8_t x, uint8_t y, const char *str);
void OLED_DrawNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len);

#endif
