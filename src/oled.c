#include "oled.h"
#include "oled_font.h"
#include <string.h>
#include <stdlib.h>

// 显存全局缓冲区 (128x64像素 / 8位 = 1024字节)
static uint8_t oled_buffer[1024];

/**
  * @brief 向 SSD1306 发送命令
  */
static void OLED_WriteCmd(uint8_t cmd) {
    HAL_I2C_Mem_Write(&hi2c1, OLED_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT, &cmd, 1, 100);
}

/**
  * @brief SSD1306 初始化命令序列
  */
void OLED_Init(void) {
    // 等待上电稳定
    HAL_Delay(100);

    OLED_WriteCmd(0xAE); // 关闭显示
    OLED_WriteCmd(0x20); OLED_WriteCmd(0x00); // 水平寻址模式
    OLED_WriteCmd(0xB0); // 页起始地址 = 0
    OLED_WriteCmd(0xC8); // COM 扫描方向：从下到上
    OLED_WriteCmd(0x00); // 列低地址 = 0
    OLED_WriteCmd(0x10); // 列高地址 = 0
    OLED_WriteCmd(0x40); // 起始行 = 0
    OLED_WriteCmd(0x81); OLED_WriteCmd(0xFF); // 对比度最大
    OLED_WriteCmd(0xA1); // 段重映射：列地址 127 映射到 SEG0
    OLED_WriteCmd(0xA6); // 正常显示（非反色）
    OLED_WriteCmd(0xA8); OLED_WriteCmd(0x3F); // 多路复用比 = 64
    OLED_WriteCmd(0xA4); // 输出跟随 RAM
    OLED_WriteCmd(0xD3); OLED_WriteCmd(0x00); // 显示偏移 = 0
    OLED_WriteCmd(0xD5); OLED_WriteCmd(0x80); // 时钟分频 / 振荡频率
    OLED_WriteCmd(0xD9); OLED_WriteCmd(0xF1); // 预充电周期
    OLED_WriteCmd(0xDA); OLED_WriteCmd(0x12); // COM 引脚配置（交替）
    OLED_WriteCmd(0xDB); OLED_WriteCmd(0x40); // VCOMH 电压
    OLED_WriteCmd(0x8D); OLED_WriteCmd(0x14); // 使能电荷泵
    OLED_WriteCmd(0xAF); // 开启显示

    OLED_Clear();
    OLED_Display();
}

/**
  * @brief 清除显存缓冲区
  */
void OLED_Clear(void) {
    memset(oled_buffer, 0, sizeof(oled_buffer));
}

/**
  * @brief 将显存缓冲区内容刷新到屏幕
  */
void OLED_Display(void) {
    // 每次刷新都重置页和列地址，确保从 (0,0) 开始显示
    OLED_WriteCmd(0x21); OLED_WriteCmd(0); OLED_WriteCmd(127); // 设置列范围
    OLED_WriteCmd(0x22); OLED_WriteCmd(0); OLED_WriteCmd(7);   // 设置页范围
    
    HAL_I2C_Mem_Write(&hi2c1, OLED_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT, oled_buffer, 1024, 1000);
}

/**
  * @brief 画点
  */
void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t color) {
    if (x >= 128 || y >= 64) return;
    
    if (color)
        oled_buffer[x + (y / 8) * 128] |= (1 << (y % 8));
    else
        oled_buffer[x + (y / 8) * 128] &= ~(1 << (y % 8));
}

/**
  * @brief 画线 (Bresenham 算法简版)
  */
void OLED_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy, e2;

    while (1) {
        OLED_DrawPixel(x0, y0, 1);
        if (x0 == x1 && y0 == y1) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

/**
  * @brief 显示单个字符 (6x8)
  */
void OLED_DrawChar(uint8_t x, uint8_t y, char ch) {
    if (ch < 32 || ch > 126) ch = ' ';
    uint8_t offset = ch - 32;
    for (uint8_t i = 0; i < 6; i++) {
        uint8_t line = Font6x8[offset][i];
        for (uint8_t j = 0; j < 8; j++) {
            if (line & (1 << j)) 
                OLED_DrawPixel(x + i, y + j, 1);
            else
                OLED_DrawPixel(x + i, y + j, 0);
        }
    }
}

/**
  * @brief 显示字符串
  */
void OLED_DrawString(uint8_t x, uint8_t y, const char *str) {
    while (*str) {
        OLED_DrawChar(x, y, *str++);
        x += 6;
        if (x > 122) break;
    }
}

/**
  * @brief 显示数字
  */
void OLED_DrawNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len) {
    char buf[12];
    itoa(num, buf, 10);
    size_t actual_len = strlen(buf);
    
    // 前导零补齐
    if (actual_len < len) {
        for (uint8_t i = 0; i < len - actual_len; i++) {
            OLED_DrawChar(x, y, '0');
            x += 6;
        }
    }
    OLED_DrawString(x, y, buf);
}
