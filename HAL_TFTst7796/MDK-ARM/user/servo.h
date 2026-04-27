#ifndef __SERVO_H
#define __SERVO_H

#include "main.h"
#include "tim.h"

#define MG996R_MIN  1000  // 0бу
#define MG996R_MAX  2000  // 180бу
void Servo_Min(void);
void Servo_Max(void);
void Servo_Angle(int8_t Angle);

#endif
