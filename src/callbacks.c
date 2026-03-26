#include "main.h"
#include "parking_manager.h"

/**
  * @brief GPIO EXTI 中断回调
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == RESET_BTN_PIN) {
        ParkingMgr_Reset();
    }
}
