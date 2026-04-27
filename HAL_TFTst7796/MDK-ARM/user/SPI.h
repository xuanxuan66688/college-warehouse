#ifndef _SPI_H_
#define _SPI_H_

#include "main.h"

//==========================================
// LCD SPI 引脚定义（软件模拟SPI）
// 根据你的CubeMX配置修改 GPIO Port 和 Pin
//==========================================

// PB15 - MOSI
#define SPI_MOSI_PORT   GPIOB
#define SPI_MOSI_PIN    GPIO_PIN_15

// PB14 - MISO
#define SPI_MISO_PORT   GPIOB
#define SPI_MISO_PIN    GPIO_PIN_14

// PB13 - SCK
#define SPI_SCLK_PORT   GPIOB
#define SPI_SCLK_PIN    GPIO_PIN_13

// 置高
#define SPI_MOSI_SET    HAL_GPIO_WritePin(SPI_MOSI_PORT, SPI_MOSI_PIN, GPIO_PIN_SET)
#define SPI_SCLK_SET    HAL_GPIO_WritePin(SPI_SCLK_PORT, SPI_SCLK_PIN, GPIO_PIN_SET)

// 置低
#define SPI_MOSI_CLR    HAL_GPIO_WritePin(SPI_MOSI_PORT, SPI_MOSI_PIN, GPIO_PIN_RESET)
#define SPI_SCLK_CLR    HAL_GPIO_WritePin(SPI_SCLK_PORT, SPI_SCLK_PIN, GPIO_PIN_RESET)

void SPIv_WriteData(uint8_t Data);

#endif