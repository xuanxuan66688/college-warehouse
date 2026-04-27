#include "menu.h"
#include "LCD.h"
#include "touch.h"
#include "GUI.h"

static PageID currentPage = PAGE_MAIN;
/**
 * 功能：画按钮
 * @param param1,2  按钮中心x，y值
 * @param param3,4  按钮边框的宽和高
 * @param param5    边框里面显示的字符
 * @return void
 */
void Draw_Button(uint16_t x, uint16_t y, uint16_t w, uint16_t h, char *text)
{
    // 画边框
    LCD_DrawRectangle(x, y, x + w, y + h);

    // 居中显示文字（根据你的 LCD_ShowString 参数调整）
    uint16_t tx = x + w / 2 - strlen(text) * 4;
    uint16_t ty = y + h / 2 - 8;
    LCD_ShowString(tx, ty, 16,(uint8_t *)text, 1);
}
/**
 * 功能：检测是否点击按钮
 * @param param1,2  检测按钮函数返回的坐标值
 * @param param3,4  按钮中心x，y值
 * @param param5,6  按钮边框的宽和高
 * @return 若按钮按下返回1
			不按下返回0
 */
uint8_t Touch_InButton(uint16_t tx, uint16_t ty,
                       uint16_t bx, uint16_t by,
                       uint16_t bw, uint16_t bh)
{
    return (tx >= bx && tx <= bx + bw &&
            ty >= by && ty <= by + bh);
}
/*============================================
 *  菜单主页面
 *============================================*/
void Draw_MainPage(void)
{
    LCD_Clear(C_WHITE);
    LCD_ShowString(80, 20, 16,(uint8_t*)"=== Main Menu ===", 1);
    Draw_Button(  30,  80, 120,  60, "Control");
    Draw_Button( 170,  80, 120,  60, "TEMP");
    Draw_Button(  30, 170, 120,  60, "FAN");
    Draw_Button( 170, 170, 120,  60, "PAGE_GATING");
}
/*============================================
 *  温度页面
 *============================================*/
void Draw_TempPage(void)
{
	float temp;
    LCD_Clear(C_WHITE);
    LCD_ShowString(80, 20, 16,(uint8_t *)"Temperature", 1);
	LCD_ShowString(60, 100, 16, (uint8_t *)"Temp: ", 1);
	Draw_Button(100, 340, 120, 50, "REFRESH");  // 刷新按钮
    Draw_Button(100, 400, 120, 50, "BACK");
}
/*============================================
 *  LED/排气扇页面
 *============================================*/
void Draw_ControlPage(void)
{
    LCD_Clear(C_WHITE);
    LCD_ShowString(70, 5, 16, (uint8_t *)"Control Panel", 1);

    // ---- FAN 区域 ----
    LCD_ShowString(10, 45, 16, (uint8_t *)"FAN:", 1);
    Draw_Button(10,  65, 90, 40, "UP");
    Draw_Button(110, 65, 90, 40, "DOWN");
    Draw_Button(210, 65, 90, 40, "CLR");

    // ---- LED 区域 ----
    LCD_ShowString(10, 130, 16, (uint8_t *)"LED:", 1);
    Draw_Button(10,  150, 90, 40, "UP");
    Draw_Button(110, 150, 90, 40, "DOWN");

    // ---- 显示区域 ----
    LCD_ShowString(10, 210, 16, (uint8_t *)"Speed:    %", 1);
    LCD_ShowString(10, 235, 16, (uint8_t *)"Light:    %", 1);

    Draw_Button(80, 400, 120, 40, "BACK");
}

/*============================================
 *  门控页面
 *============================================*/
void Draw_GATING(void)
{
	 LCD_Clear(C_WHITE);
    LCD_ShowString(90, 20, 16,(uint8_t *)"GATING Control", 1);
    Draw_Button( 60,  80, 200,  60, "DOOR_ON");
    Draw_Button( 60, 170, 200,  60, "DOOR_OFF");
	Draw_Button( 60, 250, 200,  60, "SHED_ON");
	Draw_Button( 60, 320, 200,  60, "SHED_OFF");
    Draw_Button(100, 400, 120,  50, "BACK");
}
/*============================================
 *  页面绘制
 *============================================*/
void Menu_DrawPage(PageID page)
{
    currentPage = page;
    switch (page)
    {
        case PAGE_MAIN:    Draw_MainPage();    break;
        case PAGE_Control: Draw_ControlPage();     break;
        case PAGE_TEMP:    Draw_TempPage();    break;
        case PAGE_FAN:   				        break;
        case PAGE_GATING: Draw_GATING();       break;
        default:           Draw_MainPage();    break;
    }
}
/*============================================
 *  主菜单触摸处理
 *============================================*/
void Handle_MainPage(uint16_t tx, uint16_t ty)
{
    // LED 按钮
    if (Touch_InButton(tx, ty, 30, 80, 120, 60))
    {
        HAL_Delay(100);
        Menu_DrawPage(PAGE_Control);
    }
    // TEMP 按钮
    else if (Touch_InButton(tx, ty, 170, 80, 120, 60))
    {
        HAL_Delay(100);
        Menu_DrawPage(PAGE_TEMP);
    }
    // FAN 按钮
    else if (Touch_InButton(tx, ty, 30, 170, 120, 60))
    {
        HAL_Delay(100);
        Menu_DrawPage(PAGE_FAN);
    }
    // SETUP 按钮
    else if (Touch_InButton(tx, ty, 170, 170, 120, 60))
    {
        HAL_Delay(100);
        Menu_DrawPage(PAGE_GATING);
    }
}
/*============================================
 *  LED\排风扇 页面触摸处理
 *============================================*/
void Handle_ControlPage(uint16_t tx, uint16_t ty)
{
    static int8_t  Speed = 0;
    static uint8_t Light = 0;

    // FAN UP
    if (Touch_InButton(tx, ty, 10, 65, 90, 40))
    {
        Speed += 10;
        if(Speed >= 100) Speed = 100;
        set_speed(Speed);
        LCD_ShowNum(74, 210, Speed, 3, 16);
        while(TP_Scan(0)); HAL_Delay(50);
    }
    // FAN DOWN
    else if (Touch_InButton(tx, ty, 110, 65, 90, 40))
    {
        Speed -= 10;
        if(Speed <= 0) Speed = 0;
        set_speed(Speed);
        LCD_ShowNum(74, 210, Speed, 3, 16);
        while(TP_Scan(0)); HAL_Delay(50);
    }
    // FAN CLR
    else if (Touch_InButton(tx, ty, 210, 65, 90, 40))
    {
        Speed = 0;
        set_speed(0);
        LCD_ShowNum(74, 210, Speed, 3, 16);
        while(TP_Scan(0)); HAL_Delay(50);
    }
    // LED UP
    else if (Touch_InButton(tx, ty, 10, 150, 90, 40))
    {
        Light += 10;
        if(Light >= 100) Light = 100;
        // set_led_pwm(Light);  // 替换成你的LED控制函数
        LCD_ShowNum(74, 235, Light, 3, 16);
        while(TP_Scan(0)); HAL_Delay(50);
    }
    // LED DOWN
    else if (Touch_InButton(tx, ty, 110, 150, 90, 40))
    {
        Light -= 10;
        if(Light <= 0) Light = 0;
        // set_led_pwm(Light);
        LCD_ShowNum(74, 235, Light, 3, 16);
        while(TP_Scan(0)); HAL_Delay(50);
    }
    // BACK
    else if (Touch_InButton(tx, ty, 80, 400, 120, 40))
    {
        while(TP_Scan(0)); HAL_Delay(50);
        Menu_DrawPage(PAGE_MAIN);
    }
}

/*============================================
 *  温度页面触摸处理
 *============================================*/
void Handle_TempPage(uint16_t tx, uint16_t ty)
{

    // 每500ms刷新一次温度
    // REFRESH
    if(Touch_InButton(tx, ty, 100, 340, 120, 50))
    {
        float temp = DS18B20_ReadTemperature();
        LCD_ShowString(140, 100, 16, (uint8_t *)"      ", 1);
        LCD_ShowNum(140, 100, (int16_t)temp, 4, 16);
        while(TP_Scan(0)); HAL_Delay(50);
    }
    // BACK
    else if(Touch_InButton(tx, ty, 100, 400, 120, 50))
    {
        Menu_DrawPage(PAGE_MAIN);
    }
}
/*============================================
 *  大棚门控页面触摸处理
 *============================================*/
void Handle_GATINGPage(uint16_t tx, uint16_t ty)
{
    // DOOR_ON
    if (Touch_InButton(tx, ty, 60, 80, 200, 60))
    {
			Servo_Max();
       //设置舵机的角度
        LCD_ShowString(100, 360, 16, (uint8_t *)"DOOR: ON ", 1);
		while(TP_Scan(0));
        HAL_Delay(50);
    }
    // DOOR_OFF
    else if (Touch_InButton(tx, ty, 60, 170, 200, 60))
    {
        Servo_Min();
        LCD_ShowString(100, 380, 16, (uint8_t *)"DOOR: OFF", 1);
		while(TP_Scan(0));
        HAL_Delay(50);
    }
    // SHED_ON
    else if (Touch_InButton(tx, ty, 60, 250, 200, 60))
    {
        Servo_Max();
        LCD_ShowString(180, 360, 16, (uint8_t *)"SHED: ON ", 1);
		while(TP_Scan(0));
        HAL_Delay(50);
    }
    // SHED_OFF
    else if (Touch_InButton(tx, ty, 60, 320, 200, 60))
    {
        Servo_Min();
        LCD_ShowString(180, 380, 16, (uint8_t *)"SHED: OFF", 1);
		while(TP_Scan(0));
        HAL_Delay(50);
    }
    // BACK
    else if (Touch_InButton(tx, ty, 100, 400, 120, 50))
    {
        Menu_DrawPage(PAGE_MAIN);
    }
}
/*============================================
 *  ★ 菜单主任务（主循环调用）★
 *============================================*/
void Menu_Task(void)
{
	int16_t tx,ty;
  if(TP_Scan(0))
  {
	  tx=tp_dev.x;
	  ty=tp_dev.y;
    // 6. 分页处理
    switch (currentPage)
    {
        case PAGE_MAIN:   Handle_MainPage(tx, ty);  break;
        case PAGE_Control:Handle_ControlPage(tx, ty);break;
        case PAGE_TEMP:   Handle_TempPage(tx, ty);  break;
		case PAGE_FAN:   						    break;
		case PAGE_GATING:Handle_GATINGPage(tx,ty); break;
        default: break; 
    }
	}
}
/*============================================
 *  菜单初始化
 *============================================*/
void Menu_Init(void)
{
    Menu_DrawPage(PAGE_MAIN);
}