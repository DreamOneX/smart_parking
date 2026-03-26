#include "main.h"
#include "system_clock.h"
#include "delay.h"
#include "led.h"
#include "oled.h"
#include "parking_ui.h"
#include "ultrasonic.h"
#include "bluetooth.h"
#include "parking_manager.h"
#include "cmd_dispatcher.h"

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

    // 8. 初始化停车场管理 (包含命令注册)
    ParkingMgr_Init();

    Bluetooth_Init();

    Bluetooth_SendString("Online\r\n");

    Ultrasonic_Init();

    Servo_Init();

    // 9. 配置复位按键 (PB0 -> EXTI0)
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitStruct.Pin = RESET_BTN_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(RESET_BTN_PORT, &GPIO_InitStruct);
    
    HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);

    // 10. 上电闪烁 3 次 (0.5s亮 / 0.5s灭)
    for (int i = 0; i < 3; i++) {
        LED1_On();  HAL_Delay(500);
        LED1_Off(); HAL_Delay(500);
    }

    // 10. 主循环 (非阻塞设计)
    while (1) {
        uint32_t now = HAL_GetTick();

        // 1. LED1 待机脉冲 (每 5 秒闪烁 0.5s)
        static uint32_t led_tick = 0;
        static uint8_t led_state = 0;
        if (led_state == 0 && (now - led_tick >= 4500)) {
            LED1_On();
            led_state = 1;
            led_tick = now;
        } else if (led_state == 1 && (now - led_tick >= 500)) {
            LED1_Off();
            led_state = 0;
            led_tick = now;
        }

        // 2. 超声波检测车辆 -> 控制 LED2
        // 每 200ms 检测一次即可，避免过于频繁
        static uint32_t sensor_tick = 0;
        if (now - sensor_tick >= 200) {
            sensor_tick = now;
            if (Ultrasonic_IsCarDetected()) {
                LED2_On();
            } else {
                LED2_Off();
            }
        }

        // 3. 处理蓝牙指令
        if (Bluetooth_HasData()) {
            char *line = Bluetooth_GetLine();
            CmdDispatcher_Dispatch(line);
            Bluetooth_ClearBuffer();
        }

        // 4. 更新停车场计时器与 UI (每秒)
        ParkingMgr_UpdateTimers();
    }
}
