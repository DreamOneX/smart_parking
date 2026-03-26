#include "main.h"

/**
  * @brief Initializes the Global MSP.
  */
void HAL_MspInit(void) {
    __HAL_RCC_AFIO_CLK_ENABLE();
    __HAL_RCC_PWR_CLK_ENABLE();

    // NO JTAG, SWD ONLY to free some pins if needed (optional)
    // __HAL_AFIO_REMAP_SWJ_NOJTAG(); 
}
