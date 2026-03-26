#include "servo.h"

/**
  * @brief 初始化 TIM3_CH1 PWM 用于 SG90 (50Hz)
  */
void Servo_Init(void) {
    TIM_OC_InitTypeDef sConfigOC = {0};

    // 1. 配置 TIM3 (1MHz 计数频率, 20ms 周期)
    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 72 - 1; // 1us/tick
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = 20000 - 1; // 20000us = 20ms (50Hz)
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    if (HAL_TIM_PWM_Init(&htim3) != HAL_OK) {
        while(1);
    }

    // 2. 配置 PWM 通道 1 (PA6)
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 500; // 0.5ms (0°)
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK) {
        while(1);
    }

    // 3. 启动 PWM
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
}

/**
  * @brief 设置舵机角度 (0-180°)
  * 0°   -> 0.5ms (CCR=500)
  * 180° -> 2.5ms (CCR=2500)
  */
void Servo_SetAngle(uint8_t angle) {
    if (angle > 180) angle = 180;
    uint32_t pulse = 500 + (angle * 2000 / 180);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pulse);
}

/**
  * @brief 自动开闸逻辑
  * 90° 开闸 -> 延时 -> 0° 关闸
  */
void Servo_Open(void) {
    Servo_SetAngle(90);
    HAL_Delay(1500);
    Servo_SetAngle(0);
}
