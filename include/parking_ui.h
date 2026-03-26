#ifndef __PARKING_UI_H
#define __PARKING_UI_H

#include "main.h"

void ParkingUI_Init(void);
void ParkingUI_UpdateSlot(uint8_t slot, uint8_t occupied, uint16_t minutes, uint16_t seconds);
void ParkingUI_ClearSlot(uint8_t slot);
void ParkingUI_Refresh(void);

#endif
