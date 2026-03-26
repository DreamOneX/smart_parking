#include "parking_ui.h"
#include "oled.h"
#include <stdio.h>

/**
  * @brief 绘制 3x4 初始网格
  */
void ParkingUI_Init(void) {
    OLED_Clear();
    
    // 绘制 4 条纵线 (x=0, 43, 86, 127)
    OLED_DrawLine(0, 0, 0, 63);
    OLED_DrawLine(43, 0, 43, 63);
    OLED_DrawLine(86, 0, 86, 63);
    OLED_DrawLine(127, 0, 127, 63);
    
    // 绘制 5 条横线 (y=0, 16, 32, 48, 63)
    OLED_DrawLine(0, 0, 127, 0);
    OLED_DrawLine(0, 16, 127, 16);
    OLED_DrawLine(0, 32, 127, 32);
    OLED_DrawLine(0, 48, 127, 48);
    OLED_DrawLine(0, 63, 127, 63);
    
    // 初始状态刷新显示
    OLED_Display();
}

/**
  * @brief 获取车位格子的左上角坐标
  * @param slot: 1-12
  */
static void GetSlotPos(uint8_t slot, uint8_t *x, uint8_t *y) {
    if (slot < 1 || slot > 12) return;
    uint8_t row = (slot - 1) / 3;
    uint8_t col = (slot - 1) % 3;
    
    *x = col * 43 + 1;
    *y = row * 16 + 1;
}

/**
  * @brief 更新单个车位的显示内容
  * @param slot: 1-12
  * @param occupied: 1=有车, 0=空位
  * @param minutes: 停车分钟
  * @param seconds: 停车秒钟
  */
void ParkingUI_UpdateSlot(uint8_t slot, uint8_t occupied, uint16_t minutes, uint16_t seconds) {
    uint8_t x, y;
    GetSlotPos(slot, &x, &y);
    
    // 1. 清除格内旧内容 (43x16, 减去边框)
    for (uint8_t i = x; i < x + 42 && i < 127; i++) {
        for (uint8_t j = y; j < y + 15 && j < 63; j++) {
            OLED_DrawPixel(i, j, 0);
        }
    }
    
    // 2. 绘制编号 (如 " 01")
    char buf[8];
    sprintf(buf, "%02d", slot);
    OLED_DrawString(x + 13, y + 1, buf);
    
    // 3. 如果已停靠，显示时间 (如 "3:25")
    if (occupied) {
        sprintf(buf, "%d:%02d", minutes, seconds);
        // 居中显示时间：6x8 字符，计算大致起始位置
        uint8_t text_len = (minutes > 9 ? 5 : 4) * 6; 
        uint8_t start_x = x + (42 - text_len) / 2;
        OLED_DrawString(start_x, y + 8, buf);
    }
}

/**
  * @brief 彻底清除某车位格子的显示
  */
void ParkingUI_ClearSlot(uint8_t slot) {
    ParkingUI_UpdateSlot(slot, 0, 0, 0);
}

/**
  * @brief 调用 OLED_Display() 到屏幕
  */
void ParkingUI_Refresh(void) {
    OLED_Display();
}
