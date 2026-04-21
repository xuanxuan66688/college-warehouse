#ifndef __TRACKING_H
#define __TRACKING_H

#include "main.h"
#include "gpio.h"
#include "motor.h"
// 2. 支持bool类型
#include <stdbool.h>
#include <stdio.h>
int8_t Tracking(void);
void Go(void);
void Stop(void);
void Turn_Left(void);
void Turn_Right(void);
void Turn_Back(void);
void Turn_Back_2(void);
void K230Tracking(int16_t K230);
void K230_Left(void);
void K230_Back(void);
void K230_Right(void);
#endif