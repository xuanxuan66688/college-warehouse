#include "servo.h"
/**
 * 功能：舵机转到最小角度（0°）
 * 入口参数：无
 * 返回值：无
 */
void Servo_Min(void)
{
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, MG996R_MIN);
}

/**
 * 功能：舵机转到最大角度（180°）
 * 入口参数：无
 * 返回值：无
 */
void Servo_Max(void)
{
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, MG996R_MAX); 
}

/**
 * 功能：舵机转到指定角度
 * 入口参数：Angle - 目标角度，范围 0~180°
 * 返回值：无
 */


void Servo_Angle(int8_t Angle)
{
    uint16_t PWM = (uint16_t)(1000 + (float)Angle / 180.0f * 1000);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, PWM);
}

