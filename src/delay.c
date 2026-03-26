#include "delay.h"

/**
 * @brief Initialize DWT for microsecond delay
 */
void Delay_Init(void) {
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

/**
 * @brief Microsecond delay using DWT
 * @param us microseconds to delay
 */
void Delay_us(uint32_t us) {
    uint32_t start_tick = DWT->CYCCNT;
    uint32_t delay_ticks = us * (SystemCoreClock / 1000000);
    
    while (DWT->CYCCNT - start_tick < delay_ticks);
}
