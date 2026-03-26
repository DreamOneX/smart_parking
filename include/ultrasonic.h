#ifndef __ULTRASONIC_H
#define __ULTRASONIC_H

#include "main.h"

void Ultrasonic_Init(void);
float Ultrasonic_GetDistance_cm(void);
uint8_t Ultrasonic_IsCarDetected(void);

#endif
