#ifndef __24CXX_H
#define __24CXX_H

#include "main.h"
#include "i2c.h"    // CubeMX 生成的 I2C 头文件

//==============================================
// EEPROM 型号定义
//==============================================
#define AT24C01     127
#define AT24C02     255
#define AT24C04     511
#define AT24C08     1023
#define AT24C16     2047
#define AT24C32     4095
#define AT24C64     8191
#define AT24C128    16383
#define AT24C256    32767

// 你的板子用的是 AT24C02
#define EE_TYPE     AT24C02

// AT24CXX 的 I2C 设备地址 (7位地址左移1位 = 0xA0)
#define AT24CXX_ADDR    0xA0

// 使用的 I2C 句柄（CubeMX 生成的）
extern I2C_HandleTypeDef hi2c1;
#define AT24CXX_I2C     hi2c1

//==============================================
// 函数声明
//==============================================
void    AT24CXX_Init(void);
uint8_t AT24CXX_Check(void);
uint8_t AT24CXX_ReadOneByte(uint16_t ReadAddr);
void    AT24CXX_WriteOneByte(uint16_t WriteAddr, uint8_t DataToWrite);
void    AT24CXX_WriteLenByte(uint16_t WriteAddr, uint32_t DataToWrite, uint8_t Len);
uint32_t AT24CXX_ReadLenByte(uint16_t ReadAddr, uint8_t Len);
void    AT24CXX_Write(uint16_t WriteAddr, uint8_t *pBuffer, uint16_t NumToWrite);
void    AT24CXX_Read(uint16_t ReadAddr, uint8_t *pBuffer, uint16_t NumToRead);

#endif