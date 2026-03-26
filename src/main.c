#include "main.h"
#include "system_clock.h"
#include "delay.h"
#include "led.h"

// ---- 全局外设句柄定义 ----
TIM_HandleTypeDef htim2;   // 超声波输入捕获
TIM_HandleTypeDef htim3;   // 舵机 PWM
I2C_HandleTypeDef hi2c1;   // OLED
UART_HandleTypeDef huart1; // 蓝牙

int main(void) {
    // 1. 初始化 HAL 库
    HAL_Init();

    // 2. 配置系统时钟 (72MHz)
    SystemClock_Config();

    // 3. 初始化延时工具
    Delay_Init();

    // 4. 初始化 LED
    LED_Init();

    // 5. 上电闪烁 3 次 (0.5s亮 / 0.5s灭)
    for (int i = 0; i < 3; i++) {
        LED1_On();  HAL_Delay(500);
        LED1_Off(); HAL_Delay(500);
    }

    // 6. 待机模式：每 5 秒闪一次 (0.5s 亮)
    while (1) {
        LED1_On();  
        HAL_Delay(500);
        LED1_Off(); 
        HAL_Delay(4500);
    }
}
