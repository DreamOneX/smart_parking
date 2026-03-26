#include "bluetooth.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#define RX_BUF_SIZE 128

static uint8_t rx_byte;
static char rx_buffer[RX_BUF_SIZE];
static uint8_t rx_index = 0;
static uint8_t rx_complete = 0;

/**
  * @brief 初始化 USART1 用于蓝牙通信 (9600, 8N1)
  */
void Bluetooth_Init(void) {
    huart1.Instance = USART1;
    huart1.Init.BaudRate = 9600;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&huart1) != HAL_OK) {
        while(1);
    }

    // 启动第一个字节的中断接收
    HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
}

/**
  * @brief 阻塞式发送字符串
  */
void Bluetooth_SendString(const char *str) {
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
}

/**
  * @brief printf 格式化发送
  */
void Bluetooth_SendFormat(const char *fmt, ...) {
    char buf[128];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    Bluetooth_SendString(buf);
}

/**
  * @brief 检查是否收到完整指令 (以 \n 结尾)
  */
uint8_t Bluetooth_HasData(void) {
    return rx_complete;
}

/**
  * @brief 获取当前接收到的命令行内容
  */
char* Bluetooth_GetLine(void) {
    return rx_buffer;
}

/**
  * @brief 清除缓冲区，准备接收下一条
  */
void Bluetooth_ClearBuffer(void) {
    memset(rx_buffer, 0, RX_BUF_SIZE);
    rx_index = 0;
    rx_complete = 0;
}

/**
  * @brief UART 接收回调
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART1) {
        if (!rx_complete) {
            if (rx_byte == '\n' || rx_byte == '\r') {
                if (rx_index > 0) { // 简单的一行结束标志
                    rx_buffer[rx_index] = '\0';
                    rx_complete = 1;
                }
            } else if (rx_index < RX_BUF_SIZE - 1) {
                rx_buffer[rx_index++] = (char)rx_byte;
            }
        }
        // 继续接收下一个字节
        HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
    }
}
