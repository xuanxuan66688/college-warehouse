#include "Tracking.h"
// 全局 / 静态标志位
extern uint8_t wait_flag;
extern int16_t offset_flag;
int8_t Tracking(void)
{
	if(HAL_GPIO_ReadPin(GPIOC,TRA1_Pin)==1
		  &&HAL_GPIO_ReadPin(GPIOC,TRA3_Pin)==1
	  &&HAL_GPIO_ReadPin(GPIOC,TRA2_Pin)==1
	  &&HAL_GPIO_ReadPin(GPIOC,TRA4_Pin)==1
	&&HAL_GPIO_ReadPin(GPIOC,TRA5_Pin)==1
	&&HAL_GPIO_ReadPin(GPIOC,TRA6_Pin)==1)//全黑到十字路口
	  {
		  return 1;
	  }
	  //全白停车
	  else if(HAL_GPIO_ReadPin(GPIOC,TRA1_Pin)==0
		  &&HAL_GPIO_ReadPin(GPIOC,TRA3_Pin)==0
	  &&HAL_GPIO_ReadPin(GPIOC,TRA2_Pin)==0
	  &&HAL_GPIO_ReadPin(GPIOC,TRA4_Pin)==0
	&&HAL_GPIO_ReadPin(GPIOC,TRA5_Pin)==0
	&&HAL_GPIO_ReadPin(GPIOC,TRA6_Pin)==0)
	  {
		  set_speed(-15,0);
		set_speed(-15,1);
	  }
	  else if(HAL_GPIO_ReadPin(GPIOC,TRA1_Pin)==1
		  &&HAL_GPIO_ReadPin(GPIOC,TRA2_Pin)==1
	  &&HAL_GPIO_ReadPin(GPIOC,TRA5_Pin)==1)
	  {
		  return 2;
		  
	  }
	  else if(HAL_GPIO_ReadPin(GPIOC,TRA3_Pin)==1
		  &&HAL_GPIO_ReadPin(GPIOC,TRA4_Pin)==1
	  &&HAL_GPIO_ReadPin(GPIOC,TRA6_Pin)==1)
	  {
		 return 3;
	  }
	  else if(HAL_GPIO_ReadPin(GPIOC,TRA1_Pin)==1)//如果1检测黑线
	  {
		    set_speed(-20,0);
			set_speed(-15,1);
	  }
	  else if(HAL_GPIO_ReadPin(GPIOC,TRA2_Pin)==1)//如果2检测到黑线
	  {
		    set_speed(-20,0);
			set_speed(-10,1);
	  }
	  else if(HAL_GPIO_ReadPin(GPIOC,TRA3_Pin)==1)//如果3检测黑线
	  {
			set_speed(-15,0);
			set_speed(-20,1);
	  }
	   else if(HAL_GPIO_ReadPin(GPIOC,TRA4_Pin)==1)//如果4检测到黑线
	  {
		    set_speed(-10,0);
			set_speed(-20,1);  
	  }
	  else if (HAL_GPIO_ReadPin(GPIOC,TRA5_Pin)==1)
	  {
		  set_speed(-30,0);
		  set_speed(-10,0);
		  //printf("5\r\n");
	  }
	else if (HAL_GPIO_ReadPin(GPIOC,TRA6_Pin)==1)
	  {
		  set_speed(-10,0);
		   set_speed(-30,1);
		  //printf("6\r\n");
	  }
	  else if (HAL_GPIO_ReadPin(GPIOC,TRA1_Pin)==1&&HAL_GPIO_ReadPin(GPIOC,TRA3_Pin)==1)//如果1，3全为黑直行
	  {
			set_speed(-20,0);
			set_speed(-20,1);
	  }
	  return 0;
}
void Go(void)
{
	set_speed(-15,0);
	set_speed(-15,1);
}	
void Stop(void)
{
	set_speed(0,0);
	set_speed(0,1);
	HAL_Delay(200);
	
}
void Turn_Left(void)
{
	Go();
	HAL_Delay(200);
	Stop();
	
	set_speed(-50,0);
	set_speed(33,1);
	HAL_Delay(400);
	Stop();
}
void Turn_Right(void)
{
	Go();
	HAL_Delay(200);
	Stop();
	
	set_speed(37,0);
	set_speed(-52,1);
	HAL_Delay(360);
 	Stop();
}
void Turn_Back(void)
{
	 static uint8_t flag=0;//外部变量声明
    // 你原来的 while 逻辑，完整封装
    while(1)
    {
        // 原地掉头：左轮后退，右轮前进
        set_speed(20, 0);   
        set_speed(-20, 1); 
        
        // 触发 TRA3 → 置位标志
        if(HAL_GPIO_ReadPin(GPIOC, TRA4_Pin) == 1)
        {
            flag = 1;
        }
        
        // 等待 TRA1 触发 + 标志满足 → 退出掉头
        if(flag == 1 && HAL_GPIO_ReadPin(GPIOC, TRA3_Pin) == 1)
        {
			//wait_flag=2;
            break;
        }
    }
    
    // 退出后停车
    Stop();
}
void Turn_Back_2(void)
{
	 static uint8_t flag=0;//外部变量声明
    // 你原来的 while 逻辑，完整封装
    while(1)
    {
        // 原地掉头：左轮后退，右轮前进
        set_speed(20, 0);   
        set_speed(-20, 1); 
        
        // 触发 TRA3 → 置位标志
        if(HAL_GPIO_ReadPin(GPIOC, TRA2_Pin) == 1)
        {
            flag = 1;
        }
        
        // 等待 TRA1 触发 + 标志满足 → 退出掉头
        if(flag == 1 && HAL_GPIO_ReadPin(GPIOC, TRA3_Pin) == 1)
        {
			//wait_flag=2;
            break;
        }
    }
    
    // 退出后停车
    Stop();
}
/*
************************摄像头循迹部分**********************************
*/
void K230Tracking(int16_t K230)
{
	int16_t offset=K230;
	if(offset>=0)
	{
		if(offset<25)
		{
		set_speed(-15,0);
		set_speed(-15,1);
		}
		else if(offset>=25&&offset<50)
		{
			set_speed(-12,0);
			set_speed(-15,1);
			
		}
		else if(offset>=50&&offset<75)
		{
			set_speed(-8,0);
			set_speed(-15,1);
		}
		else if(offset>=75&&offset<100)
		{
			set_speed(0,0);
			set_speed(-15,1);
		}
		else if(offset>=100)
		{
			set_speed(-5,0);
			set_speed(-20,1);
		}
	}
	else
	{
		if(offset>-25)
		{
		set_speed(-15,0);
		set_speed(-15,1);
		}
		if(offset<=-25&&offset>-50)
		{
			set_speed(-15,0);
			set_speed(-12,1);
		}
		else if(offset<=-50&&offset>-75)
		{
			set_speed(-15,0);
			set_speed(-8,1);
		}
		else if(offset<=-75&&offset>-100)
		{
			set_speed(-15,0);
			set_speed(0,1);
		}
		else if(offset<=-100)
		{
			set_speed(-20,0);
			set_speed(-5,1);
		}
	}
}
void K230_Left(void)
{
	Go();
	HAL_Delay(200);
	Stop();
	while(1)
	{
		set_speed(-15,0);
		set_speed(15,1);
		if((offset_flag<=0)&&(offset_flag>=-20))
		{
			break;
		}
	}
	HAL_Delay(500);
	Stop();
}
void K230_Right(void)
{
	Go();
	HAL_Delay(200);
	Stop();
	while(1)
	{
		set_speed(15,0);
		set_speed(-15,1);
		if((offset_flag<=20)&&(offset_flag>=0))
		{
			break;
		}
	}
	HAL_Delay(500);
	Stop();
}
void K230_Back(void)
{
	while(1)
	{
		set_speed(-15,0);
		set_speed(15,1);
		if((offset_flag<=40)&&(offset_flag>=-40))
		{
			break;
		}
	}
	Stop();
	HAL_Delay(2000);
}	