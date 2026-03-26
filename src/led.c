#include "led.h"

/**
 * @brief Initialize LED GPIOs
 */
void LED_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // Enable Clocks
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    // Configure LED1 (PB1)
    GPIO_InitStruct.Pin = LED1_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED1_PORT, &GPIO_InitStruct);

    // Configure LED2 (PA4)
    GPIO_InitStruct.Pin = LED2_PIN;
    HAL_GPIO_Init(LED2_PORT, &GPIO_InitStruct);

    // Initial state: Off
    LED1_Off();
    LED2_Off();
}

void LED1_On(void) {
    HAL_GPIO_WritePin(LED1_PORT, LED1_PIN, GPIO_PIN_SET);
}

void LED1_Off(void) {
    HAL_GPIO_WritePin(LED1_PORT, LED1_PIN, GPIO_PIN_RESET);
}

void LED1_Toggle(void) {
    HAL_GPIO_TogglePin(LED1_PORT, LED1_PIN);
}

void LED2_On(void) {
    HAL_GPIO_WritePin(LED2_PORT, LED2_PIN, GPIO_PIN_SET);
}

void LED2_Off(void) {
    HAL_GPIO_WritePin(LED2_PORT, LED2_PIN, GPIO_PIN_RESET);
}
