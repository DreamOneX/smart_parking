#include "ultrasonic.h"
#include "delay.h"

static uint32_t capture_start = 0;
static uint32_t capture_end = 0;
static uint8_t  capture_done = 0;

/**
  * @brief 初始化超声波相关引脚及 TIM2 输入捕获
  */
void Ultrasonic_Init(void) {
    TIM_IC_InitTypeDef sConfigIC = {0};

    // 1. 配置 TIM2 (1MHz 计数频率)
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 72 - 1; // 72MHz / 72 = 1MHz = 1us/tick
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 0xFFFF;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    if (HAL_TIM_IC_Init(&htim2) != HAL_OK) {
        while(1);
    }

    // 2. 配置输入捕获通道 1 (PA0)
    sConfigIC.ICPolarity = TIM_INPUTCHANNELPOLARITY_RISING;
    sConfigIC.ICSelection = TIM_ICSELECTION_DIRECTTI;
    sConfigIC.ICPrescaler = TIM_ICPSC_DIV1;
    sConfigIC.ICFilter = 0;
    if (HAL_TIM_IC_ConfigChannel(&htim2, &sConfigIC, TIM_CHANNEL_1) != HAL_OK) {
        while(1);
    }

    // 3. 启动输入捕获 (带中断)
    HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);

    // 4. 配置 Trig 引脚 (PA1)
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitStruct.Pin = TRIG_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(TRIG_PORT, &GPIO_InitStruct);
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);
}

/**
  * @brief 触发一次测量并获取距离 (cm)
  */
float Ultrasonic_GetDistance_cm(void) {
    // 1. 发送 10us 高电平脉冲触发
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_SET);
    Delay_us(10);
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);

    // 2. 等待捕获完成 (带简易超时)
    uint32_t wait_start = HAL_GetTick();
    capture_done = 0;
    while (!capture_done && (HAL_GetTick() - wait_start < 50)); 

    if (capture_done) {
        uint32_t pulse_width;
        if (capture_end >= capture_start) {
            pulse_width = capture_end - capture_start;
        } else {
            pulse_width = (0xFFFF - capture_start) + capture_end + 1;
        }
        // 距离 = 脉宽(us) * 0.034 / 2 = 脉宽 * 0.017
        return pulse_width * 0.017f;
    }

    return -1.0f; // 超时
}

/**
  * @brief 判断是否检测到车辆 (< 15cm)
  */
uint8_t Ultrasonic_IsCarDetected(void) {
    float dist = Ultrasonic_GetDistance_cm();
    if (dist > 0 && dist < 15.0f) {
        return 1;
    }
    return 0;
}

/**
  * @brief 输入捕获中断回调
  */
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
        if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1) {
            static uint8_t is_rising = 1;
            if (is_rising) {
                capture_start = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
                // 切换到下降沿捕获
                __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_1, TIM_INPUTCHANNELPOLARITY_FALLING);
                is_rising = 0;
            } else {
                capture_end = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
                // 切换回上升沿捕获
                __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_1, TIM_INPUTCHANNELPOLARITY_RISING);
                is_rising = 1;
                capture_done = 1;
            }
        }
    }
}
