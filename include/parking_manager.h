#ifndef __PARKING_MANAGER_H
#define __PARKING_MANAGER_H

#include "main.h"

void ParkingMgr_Init(void);
void ParkingMgr_Reset(void);
void ParkingMgr_UpdateTimers(void);
uint8_t ParkingMgr_IsFull(void);
float ParkingMgr_GetUnitPrice(void);

#endif
