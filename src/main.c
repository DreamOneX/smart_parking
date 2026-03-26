#include "main.h"
#include "system_clock.h"
#include "delay.h"
#include "led.h"
#include "oled.h"
#include "parking_ui.h"
#include "ultrasonic.h"
#include "servo.h"
#include "bluetooth.h"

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

    // 5. 初始化 I2C1 & OLED
    hi2c1.Instance = I2C1;
    hi2c1.Init.ClockSpeed = 400000;
    hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
    hi2c1.Init.OwnAddress1 = 0;
    hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c1.Init.OwnAddress2 = 0;
    hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    if (HAL_I2C_Init(&hi2c1) != HAL_OK) {
        while(1);
    }
    OLED_Init();
    
    // 初始化车位 UI (3x4 网格)
    ParkingUI_Init();
    
    // 测试：显示所有车位编号（可选，符合流程）
    for (uint8_t i = 1; i <= 12; i++) {
        ParkingUI_UpdateSlot(i, 0, 0, 0);
    }
    ParkingUI_Refresh();

    // 6. 初始化超声波
    Ultrasonic_Init();

    // 7. 初始化舵机
    Servo_Init();
    Servo_SetAngle(0);

    // 8. 初始化蓝牙
    Bluetooth_Init();

    // 9. 上电闪烁 3 次 (0.5s亮 / 0.5s灭)
    for (int i = 0; i < 3; i++) {
        LED1_On();  HAL_Delay(500);
        LED1_Off(); HAL_Delay(500);
    }

    // 8. 主循环
    while (1) {
        // 待机模式：每 5 秒闪一次 (0.5s 亮)
        // 注意：此处为同步延时，后续 Part 会改为非阻塞
        LED1_On();  HAL_Delay(500);
        LED1_Off(); 

        // 基础检测：超声波检测车辆 -> LED2 亮起
        if (Ultrasonic_IsCarDetected()) {
            LED2_On();
        } else {
            LED2_Off();
        }

        HAL_Delay(4500); 
    }
}
