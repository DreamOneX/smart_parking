#ifndef __MAIN_H
#define __MAIN_H

#include "stm32f1xx_hal.h"

// ---- 引脚定义 ----
#define LED1_PIN        GPIO_PIN_1
#define LED1_PORT       GPIOA
#define LED2_PIN        GPIO_PIN_2
#define LED2_PORT       GPIOA

#define TRIG_PIN        GPIO_PIN_4
#define TRIG_PORT       GPIOA
#define ECHO_PIN        GPIO_PIN_0
#define ECHO_PORT       GPIOA

#define SERVO_PIN       GPIO_PIN_6
#define SERVO_PORT      GPIOA

#define RESET_BTN_PIN   GPIO_PIN_0
#define RESET_BTN_PORT  GPIOB

// ---- 全局外设句柄 ----
extern TIM_HandleTypeDef htim2;   // 超声波输入捕获
extern TIM_HandleTypeDef htim3;   // 舵机 PWM
extern I2C_HandleTypeDef hi2c1;   // OLED
extern UART_HandleTypeDef huart1; // 蓝牙

#endif
