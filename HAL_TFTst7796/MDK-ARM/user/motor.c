#include "motor.h"
/**
 * @brief 电机方向控制函数
 * @param dir  方向选择 0:正转 1:反转
 * @retval 无
 */
void set_dir(bool dir)
{
		if(dir==0)
		{
			//设置电机方向
			HAL_GPIO_WritePin(GPIOA,AIN1_Pin,GPIO_PIN_SET);
			HAL_GPIO_WritePin(GPIOA,AIN2_Pin,GPIO_PIN_RESET);
		}
		else
		{
			//设置电机方向
			HAL_GPIO_WritePin(GPIOA,AIN1_Pin,GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GPIOA,AIN2_Pin,GPIO_PIN_SET);
		}

}
/**
 * @brief 电机速度设置函数
 * @param speed  电机速度值（-100到100，正负表示方向，绝对值表示大小）
 * @retval 无
 */
void set_speed(int speed)
{
		if(speed>=0)
		{
			set_dir(1); // 正值正转
			//设置PWM
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_3,speed);
		}
		else
		{
			speed=-speed;
			set_dir(0); // 负值反转
			//设置PWM
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_3,speed);
		}
}

