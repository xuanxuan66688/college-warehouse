#include "touch.h"
#include "lcd.h"
#include "stdlib.h"
#include "math.h"
#include "24cxx.h"
#include "gui.h"

_m_tp_dev tp_dev =
{
    TP_Init,
    TP_Scan,
    TP_Adjust,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

uint8_t CMD_RDX = 0XD0;
uint8_t CMD_RDY = 0X90;

/*****************************************************************************
 * @name       :void TP_Write_Byte(uint8_t num)
 * @function   :Write a byte data to the touch screen IC with SPI bus
 *****************************************************************************/
void TP_Write_Byte(uint8_t num)
{
    uint8_t count = 0;
    for(count = 0; count < 8; count++)
    {
        if(num & 0x80)
            TDIN_SET;
        else
            TDIN_CLR;
        num <<= 1;
        TCLK_CLR;
        TCLK_SET;
    }
}

/*****************************************************************************
 * @name       :uint16_t TP_Read_AD(uint8_t CMD)
 * @function   :Reading adc values from touch screen IC with SPI bus
 *****************************************************************************/
uint16_t TP_Read_AD(uint8_t CMD)
{
    uint8_t count = 0;
    uint16_t Num = 0;
    TCLK_CLR;
    TDIN_CLR;
    TCS_CLR;
    TP_Write_Byte(CMD);
    // ADS7846 转换时间最少 6us
    // HAL没有现成的us延时，用简单循环代替
    for(volatile uint8_t t = 0; t < 10; t++);
    TCLK_CLR;
    for(volatile uint8_t t = 0; t < 2; t++);
    TCLK_SET;  // 第1个时钟，清除BUSY
    TCLK_CLR;
    for(count = 0; count < 16; count++)
    {
        Num <<= 1;
        TCLK_CLR;
        TCLK_SET;
        if(DOUT) Num++;
    }
    Num >>= 4;  // 只有高12位有效
    TCS_SET;
    return(Num);
}

#define READ_TIMES 5
#define LOST_VAL 1

/*****************************************************************************
 * @name       :uint16_t TP_Read_XOY(uint8_t xy)
 * @function   :Read the touch screen coordinates (x or y) with filtering
 *****************************************************************************/
uint16_t TP_Read_XOY(uint8_t xy)
{
    uint16_t i, j;
    uint16_t buf[READ_TIMES];
    uint16_t sum = 0;
    uint16_t temp;
    for(i = 0; i < READ_TIMES; i++) buf[i] = TP_Read_AD(xy);
    for(i = 0; i < READ_TIMES - 1; i++)
    {
        for(j = i + 1; j < READ_TIMES; j++)
        {
            if(buf[i] > buf[j])
            {
                temp = buf[i];
                buf[i] = buf[j];
                buf[j] = temp;
            }
        }
    }
    sum = 0;
    for(i = LOST_VAL; i < READ_TIMES - LOST_VAL; i++) sum += buf[i];
    temp = sum / (READ_TIMES - 2 * LOST_VAL);
    return temp;
}

/*****************************************************************************
 * @name       :uint8_t TP_Read_XY(uint16_t *x, uint16_t *y)
 * @function   :Read touch screen x and y coordinates
 *****************************************************************************/
uint8_t TP_Read_XY(uint16_t *x, uint16_t *y)
{
    uint16_t xtemp, ytemp;
    xtemp = TP_Read_XOY(CMD_RDX);
    ytemp = TP_Read_XOY(CMD_RDY);
    *x = xtemp;
    *y = ytemp;
    return 1;
}

#define ERR_RANGE 50

/*****************************************************************************
 * @name       :uint8_t TP_Read_XY2(uint16_t *x, uint16_t *y)
 * @function   :Read the touch screen coordinates twice with deviation check
 *****************************************************************************/
uint8_t TP_Read_XY2(uint16_t *x, uint16_t *y)
{
    uint16_t x1, y1;
    uint16_t x2, y2;
    uint8_t flag;
    flag = TP_Read_XY(&x1, &y1);
    if(flag == 0) return(0);
    flag = TP_Read_XY(&x2, &y2);
    if(flag == 0) return(0);
    if(((x2 <= x1 && x1 < x2 + ERR_RANGE) || (x1 <= x2 && x2 < x1 + ERR_RANGE))
       && ((y2 <= y1 && y1 < y2 + ERR_RANGE) || (y1 <= y2 && y2 < y1 + ERR_RANGE)))
    {
        *x = (x1 + x2) / 2;
        *y = (y1 + y2) / 2;
        return 1;
    }
    else return 0;
}

/*****************************************************************************
 * @name       :void TP_Drow_Touch_Point(...)
 * @function   :Draw a touch point for calibration
 *****************************************************************************/
void TP_Drow_Touch_Point(uint16_t x, uint16_t y, uint16_t color)
{
    POINT_COLOR = color;
    LCD_DrawLine(x - 12, y, x + 13, y);
    LCD_DrawLine(x, y - 12, x, y + 13);
    LCD_DrawPoint(x + 1, y + 1);
    LCD_DrawPoint(x - 1, y + 1);
    LCD_DrawPoint(x + 1, y - 1);
    LCD_DrawPoint(x - 1, y - 1);
    gui_circle(x, y, POINT_COLOR, 6, 0);
}

/*****************************************************************************
 * @name       :void TP_Draw_Big_Point(...)
 * @function   :Draw a big point(2*2)
 *****************************************************************************/
void TP_Draw_Big_Point(uint16_t x, uint16_t y, uint16_t color)
{
    POINT_COLOR = color;
    LCD_DrawPoint(x, y);
    LCD_DrawPoint(x + 1, y);
    LCD_DrawPoint(x, y + 1);
    LCD_DrawPoint(x + 1, y + 1);
}

/*****************************************************************************
 * @name       :uint8_t TP_Scan(uint8_t tp)
 * @function   :Scanning touch event
 *****************************************************************************/
uint8_t TP_Scan(uint8_t tp)
{
    if(PEN == 0)  // 有按下
    {
        if(tp) TP_Read_XY2(&tp_dev.x, &tp_dev.y);
        else if(TP_Read_XY2(&tp_dev.x, &tp_dev.y))
        {
            tp_dev.x = tp_dev.xfac * tp_dev.x + tp_dev.xoff;
            tp_dev.y = tp_dev.yfac * tp_dev.y + tp_dev.yoff;
        }
        if((tp_dev.sta & TP_PRES_DOWN) == 0)
        {
            tp_dev.sta = TP_PRES_DOWN | TP_CATH_PRES;
            tp_dev.x0 = tp_dev.x;
            tp_dev.y0 = tp_dev.y;
        }
    }
    else
    {
        if(tp_dev.sta & TP_PRES_DOWN)
        {
            tp_dev.sta &= ~(1 << 7);
        }
        else
        {
            tp_dev.x0 = 0;
            tp_dev.y0 = 0;
            tp_dev.x = 0xffff;
            tp_dev.y = 0xffff;
        }
    }
    return tp_dev.sta & TP_PRES_DOWN;
}

//////////////////////////////////////////////////////////////////////////
#define SAVE_ADDR_BASE 40

/*****************************************************************************
 * @name       :void TP_Save_Adjdata(void)
 * @function   :Save calibration parameters
 *****************************************************************************/
void TP_Save_Adjdata(void)
{
    int32_t temp;
    temp = tp_dev.xfac * 100000000;
    AT24CXX_WriteLenByte(SAVE_ADDR_BASE, temp, 4);
    temp = tp_dev.yfac * 100000000;
    AT24CXX_WriteLenByte(SAVE_ADDR_BASE + 4, temp, 4);
    AT24CXX_WriteLenByte(SAVE_ADDR_BASE + 8, tp_dev.xoff, 2);
    AT24CXX_WriteLenByte(SAVE_ADDR_BASE + 10, tp_dev.yoff, 2);
    AT24CXX_WriteOneByte(SAVE_ADDR_BASE + 12, tp_dev.touchtype);
    temp = 0X0A;
    AT24CXX_WriteOneByte(SAVE_ADDR_BASE + 13, temp);
}

/*****************************************************************************
 * @name       :uint8_t TP_Get_Adjdata(void)
 * @function   :Gets the calibration values stored in the EEPROM
 *****************************************************************************/
uint8_t TP_Get_Adjdata(void)
{
    int32_t tempfac;
    tempfac = AT24CXX_ReadOneByte(SAVE_ADDR_BASE + 13);
    if(tempfac == 0X0A)
    {
        tempfac = AT24CXX_ReadLenByte(SAVE_ADDR_BASE, 4);
        tp_dev.xfac = (float)tempfac / 100000000;
        tempfac = AT24CXX_ReadLenByte(SAVE_ADDR_BASE + 4, 4);
        tp_dev.yfac = (float)tempfac / 100000000;
        tp_dev.xoff = AT24CXX_ReadLenByte(SAVE_ADDR_BASE + 8, 2);
        tp_dev.yoff = AT24CXX_ReadLenByte(SAVE_ADDR_BASE + 10, 2);
        tp_dev.touchtype = AT24CXX_ReadOneByte(SAVE_ADDR_BASE + 12);
        if(tp_dev.touchtype)
        {
            CMD_RDX = 0X90;
            CMD_RDY = 0XD0;
        }
        else
        {
            CMD_RDX = 0XD0;
            CMD_RDY = 0X90;
        }
        return 1;
    }
    return 0;
}

/*****************************************************************************
 * @name       :void TP_Adj_Info_Show(...)
 * @function   :Display calibration results
 *****************************************************************************/
void TP_Adj_Info_Show(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1,
                      uint16_t x2, uint16_t y2, uint16_t x3, uint16_t y3, uint16_t fac)
{
    POINT_COLOR = RED;
    LCD_ShowString(40, 160, 16, "x1:", 1);
    LCD_ShowString(40 + 80, 160, 16, "y1:", 1);
    LCD_ShowString(40, 180, 16, "x2:", 1);
    LCD_ShowString(40 + 80, 180, 16, "y2:", 1);
    LCD_ShowString(40, 200, 16, "x3:", 1);
    LCD_ShowString(40 + 80, 200, 16, "y3:", 1);
    LCD_ShowString(40, 220, 16, "x4:", 1);
    LCD_ShowString(40 + 80, 220, 16, "y4:", 1);
    LCD_ShowString(40, 240, 16, "fac is:", 1);
    LCD_ShowNum(40 + 24, 160, x0, 4, 16);
    LCD_ShowNum(40 + 24 + 80, 160, y0, 4, 16);
    LCD_ShowNum(40 + 24, 180, x1, 4, 16);
    LCD_ShowNum(40 + 24 + 80, 180, y1, 4, 16);
    LCD_ShowNum(40 + 24, 200, x2, 4, 16);
    LCD_ShowNum(40 + 24 + 80, 200, y2, 4, 16);
    LCD_ShowNum(40 + 24, 220, x3, 4, 16);
    LCD_ShowNum(40 + 24 + 80, 220, y3, 4, 16);
    LCD_ShowNum(40 + 56, lcddev.width, fac, 3, 16);
}

/*****************************************************************************
 * @name       :void TP_Adjust(void)
 * @function   :Calibration touch screen
 *****************************************************************************/
void TP_Adjust(void)
{
    uint16_t pos_temp[4][2];
    uint8_t  cnt = 0;
    uint16_t d1, d2;
    uint32_t tem1, tem2;
    float fac;
    uint16_t outtime = 0;
    cnt = 0;
    POINT_COLOR = BLUE;
    BACK_COLOR  = WHITE;
    LCD_Clear(WHITE);
    POINT_COLOR = RED;
    LCD_Clear(WHITE);
    POINT_COLOR = BLACK;
    LCD_ShowString(10, 40, 16, "Please use the stylus click the", 1);
    LCD_ShowString(10, 56, 16, "cross on the screen.The cross will", 1);
    LCD_ShowString(10, 72, 16, "always move until the screen ", 1);
    LCD_ShowString(10, 88, 16, "adjustment is completed.", 1);

    TP_Drow_Touch_Point(20, 20, RED);
    tp_dev.sta  = 0;
    tp_dev.xfac = 0;
    while(1)
    {
        tp_dev.scan(1);
        if((tp_dev.sta & 0xc0) == TP_CATH_PRES)
        {
            outtime = 0;
            tp_dev.sta &= ~(1 << 6);

            pos_temp[cnt][0] = tp_dev.x;
            pos_temp[cnt][1] = tp_dev.y;
            cnt++;
            switch(cnt)
            {
                case 1:
                    TP_Drow_Touch_Point(20, 20, WHITE);
                    TP_Drow_Touch_Point(lcddev.width - 20, 20, RED);
                    break;
                case 2:
                    TP_Drow_Touch_Point(lcddev.width - 20, 20, WHITE);
                    TP_Drow_Touch_Point(20, lcddev.height - 20, RED);
                    break;
                case 3:
                    TP_Drow_Touch_Point(20, lcddev.height - 20, WHITE);
                    TP_Drow_Touch_Point(lcddev.width - 20, lcddev.height - 20, RED);
                    break;
                case 4:
                    tem1 = abs(pos_temp[0][0] - pos_temp[1][0]);
                    tem2 = abs(pos_temp[0][1] - pos_temp[1][1]);
                    tem1 *= tem1; tem2 *= tem2;
                    d1 = sqrt(tem1 + tem2);

                    tem1 = abs(pos_temp[2][0] - pos_temp[3][0]);
                    tem2 = abs(pos_temp[2][1] - pos_temp[3][1]);
                    tem1 *= tem1; tem2 *= tem2;
                    d2 = sqrt(tem1 + tem2);
                    fac = (float)d1 / d2;
                    if(fac < 0.95 || fac > 1.05 || d1 == 0 || d2 == 0)
                    {
                        cnt = 0;
                        TP_Drow_Touch_Point(lcddev.width - 20, lcddev.height - 20, WHITE);
                        TP_Drow_Touch_Point(20, 20, RED);
                        TP_Adj_Info_Show(pos_temp[0][0], pos_temp[0][1], pos_temp[1][0], pos_temp[1][1],
                                         pos_temp[2][0], pos_temp[2][1], pos_temp[3][0], pos_temp[3][1], fac * 100);
                        continue;
                    }
                    tem1 = abs(pos_temp[0][0] - pos_temp[2][0]);
                    tem2 = abs(pos_temp[0][1] - pos_temp[2][1]);
                    tem1 *= tem1; tem2 *= tem2;
                    d1 = sqrt(tem1 + tem2);

                    tem1 = abs(pos_temp[1][0] - pos_temp[3][0]);
                    tem2 = abs(pos_temp[1][1] - pos_temp[3][1]);
                    tem1 *= tem1; tem2 *= tem2;
                    d2 = sqrt(tem1 + tem2);
                    fac = (float)d1 / d2;
                    if(fac < 0.95 || fac > 1.05)
                    {
                        cnt = 0;
                        TP_Drow_Touch_Point(lcddev.width - 20, lcddev.height - 20, WHITE);
                        TP_Drow_Touch_Point(20, 20, RED);
                        TP_Adj_Info_Show(pos_temp[0][0], pos_temp[0][1], pos_temp[1][0], pos_temp[1][1],
                                         pos_temp[2][0], pos_temp[2][1], pos_temp[3][0], pos_temp[3][1], fac * 100);
                        continue;
                    }
                    tem1 = abs(pos_temp[1][0] - pos_temp[2][0]);
                    tem2 = abs(pos_temp[1][1] - pos_temp[2][1]);
                    tem1 *= tem1; tem2 *= tem2;
                    d1 = sqrt(tem1 + tem2);

                    tem1 = abs(pos_temp[0][0] - pos_temp[3][0]);
                    tem2 = abs(pos_temp[0][1] - pos_temp[3][1]);
                    tem1 *= tem1; tem2 *= tem2;
                    d2 = sqrt(tem1 + tem2);
                    fac = (float)d1 / d2;
                    if(fac < 0.95 || fac > 1.05)
                    {
                        cnt = 0;
                        TP_Drow_Touch_Point(lcddev.width - 20, lcddev.height - 20, WHITE);
                        TP_Drow_Touch_Point(20, 20, RED);
                        TP_Adj_Info_Show(pos_temp[0][0], pos_temp[0][1], pos_temp[1][0], pos_temp[1][1],
                                         pos_temp[2][0], pos_temp[2][1], pos_temp[3][0], pos_temp[3][1], fac * 100);
                        continue;
                    }
                    tp_dev.xfac = (float)(lcddev.width - 40) / (pos_temp[1][0] - pos_temp[0][0]);
                    tp_dev.xoff = (lcddev.width - tp_dev.xfac * (pos_temp[1][0] + pos_temp[0][0])) / 2;
                    tp_dev.yfac = (float)(lcddev.height - 40) / (pos_temp[2][1] - pos_temp[0][1]);
                    tp_dev.yoff = (lcddev.height - tp_dev.yfac * (pos_temp[2][1] + pos_temp[0][1])) / 2;
                    if(abs((int)tp_dev.xfac) > 2 || abs((int)tp_dev.yfac) > 2)
                    {
                        cnt = 0;
                        TP_Drow_Touch_Point(lcddev.width - 20, lcddev.height - 20, WHITE);
                        TP_Drow_Touch_Point(20, 20, RED);
                        LCD_ShowString(40, 26, 16, "TP Need readjust!", 1);
                        tp_dev.touchtype = !tp_dev.touchtype;
                        if(tp_dev.touchtype)
                        {
                            CMD_RDX = 0X90;
                            CMD_RDY = 0XD0;
                        }
                        else
                        {
                            CMD_RDX = 0XD0;
                            CMD_RDY = 0X90;
                        }
                        continue;
                    }
                    POINT_COLOR = BLUE;
                    LCD_Clear(WHITE);
                    LCD_ShowString(35, 110, 16, "Touch Screen Adjust OK!", 1);
                    HAL_Delay(1000);
                    TP_Save_Adjdata();
                    LCD_Clear(WHITE);
                    return;
            }
        }
        HAL_Delay(10);
        outtime++;
        if(outtime > 1000)
        {
            TP_Get_Adjdata();
            break;
        }
    }
}

/*****************************************************************************
 * @name       :uint8_t TP_Init(void)
 * @function   :Initialization touch screen
 * @note       :HAL库中GPIO已由CubeMX初始化，这里不需要手动配置
 *****************************************************************************/
uint8_t TP_Init(void)
{
    // HAL库中GPIO已由CubeMX在MX_GPIO_Init()中完成初始化
    // 确保CubeMX中配置了：
    // PC0(T_CLK), PC3(T_DIN), PC13(T_CS) -> GPIO_Output
    // PC2(T_DOUT), PC10(T_IRQ) -> GPIO_Input

    TP_Read_XY(&tp_dev.x, &tp_dev.y);  // 第一次读取初始化
    AT24CXX_Init();
    if(TP_Get_Adjdata()) return 0;  // 已经校准
    else
    {
        LCD_Clear(WHITE);
        TP_Adjust();
        TP_Save_Adjdata();
    }
    TP_Get_Adjdata();
    return 1;
}