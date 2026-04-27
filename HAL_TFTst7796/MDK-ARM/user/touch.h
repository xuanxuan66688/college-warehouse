#ifndef __TOUCH_H__
#define __TOUCH_H__

#include "main.h"

#define TP_PRES_DOWN 0x80
#define TP_CATH_PRES 0x40

//==============================================
// 触摸屏控制结构体
//==============================================
typedef struct
{
    uint8_t  (*init)(void);
    uint8_t  (*scan)(uint8_t);
    void     (*adjust)(void);
    uint16_t x0;
    uint16_t y0;
    uint16_t x;
    uint16_t y;
    uint8_t  sta;
    float    xfac;
    float    yfac;
    short    xoff;
    short    yoff;
    uint8_t  touchtype;
} _m_tp_dev;

extern _m_tp_dev tp_dev;

//==============================================
// 触摸屏SPI引脚定义 (根据CubeMX配置修改)
//==============================================
// PC10 - T_IRQ (中断/笔触检测)
#define T_IRQ_PORT      GPIOC
#define T_IRQ_PIN       GPIO_PIN_10

// PC2  - T_DO  (MISO 数据输出)
#define T_DOUT_PORT     GPIOC
#define T_DOUT_PIN      GPIO_PIN_2

// PC3  - T_DIN (MOSI 数据输入)
#define T_DIN_PORT      GPIOC
#define T_DIN_PIN       GPIO_PIN_3

// PC0  - T_CLK (时钟)
#define T_CLK_PORT      GPIOC
#define T_CLK_PIN       GPIO_PIN_0

// PC13 - T_CS  (片选)   ★注意：原代码是PC13
#define T_CS_PORT       GPIOC
#define T_CS_PIN        GPIO_PIN_13

//--- 读取引脚 ---
#define PEN             HAL_GPIO_ReadPin(T_IRQ_PORT,  T_IRQ_PIN)
#define DOUT            HAL_GPIO_ReadPin(T_DOUT_PORT, T_DOUT_PIN)

//--- 写引脚 (置高/置低用宏封装) ---
#define TDIN_SET        HAL_GPIO_WritePin(T_DIN_PORT, T_DIN_PIN, GPIO_PIN_SET)
#define TDIN_CLR        HAL_GPIO_WritePin(T_DIN_PORT, T_DIN_PIN, GPIO_PIN_RESET)

#define TCLK_SET        HAL_GPIO_WritePin(T_CLK_PORT, T_CLK_PIN, GPIO_PIN_SET)
#define TCLK_CLR        HAL_GPIO_WritePin(T_CLK_PORT, T_CLK_PIN, GPIO_PIN_RESET)

#define TCS_SET         HAL_GPIO_WritePin(T_CS_PORT,  T_CS_PIN,  GPIO_PIN_SET)
#define TCS_CLR         HAL_GPIO_WritePin(T_CS_PORT,  T_CS_PIN,  GPIO_PIN_RESET)

//==============================================
// 函数声明
//==============================================
void    TP_Write_Byte(uint8_t num);
uint16_t TP_Read_AD(uint8_t CMD);
uint16_t TP_Read_XOY(uint8_t xy);
uint8_t  TP_Read_XY(uint16_t *x, uint16_t *y);
uint8_t  TP_Read_XY2(uint16_t *x, uint16_t *y);
void    TP_Drow_Touch_Point(uint16_t x, uint16_t y, uint16_t color);
void    TP_Draw_Big_Point(uint16_t x, uint16_t y, uint16_t color);
uint8_t  TP_Scan(uint8_t tp);
void    TP_Save_Adjdata(void);
uint8_t  TP_Get_Adjdata(void);
void    TP_Adjust(void);
uint8_t  TP_Init(void);
void    TP_Adj_Info_Show(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1,
                         uint16_t x2, uint16_t y2, uint16_t x3, uint16_t y3, uint16_t fac);

#endif