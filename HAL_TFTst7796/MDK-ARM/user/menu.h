#ifndef __MENU_H
#define __MENU_H

#include "main.h"
#include <string.h>
#include "servo.h"
#include "DS18B20.h"
#include "motor.h"
// 屏幕分辨率（ST7796 通常是 320x480）
#define SCREEN_W    320
#define SCREEN_H    480

// 页面编号
typedef enum {
    PAGE_MAIN = 0,
    PAGE_Control,
    PAGE_TEMP,
    PAGE_FAN,
    PAGE_GATING,
} PageID;

// 颜色定义（RGB565）
#define C_BLACK   0x0000
#define C_WHITE   0xFFFF
#define C_RED     0xF800
#define C_GREEN   0x07E0
#define C_BLUE    0x001F
#define C_YELLOW  0xFFE0
#define C_CYAN    0x07FF
#define C_GRAY    0x8410

void Draw_Button(uint16_t x, uint16_t y, uint16_t w, uint16_t h, char *text);
uint8_t Touch_InButton(uint16_t tx, uint16_t ty,
                       uint16_t bx, uint16_t by,
                       uint16_t bw, uint16_t bh);
void Draw_MainPage(void);
void Draw_MainPage(void);
void Draw_LEDPage(void);
void Menu_DrawPage(PageID page);
void Handle_MainPage(uint16_t tx, uint16_t ty);
void Handle_LEDPage(uint16_t tx, uint16_t ty);
void Handle_TempPage(uint16_t tx, uint16_t ty);
void Menu_Task(void);
void Menu_Init(void);
#endif