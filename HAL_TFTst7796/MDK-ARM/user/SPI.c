#include "spi.h"

/*****************************************************************************
 * @name       :void SPIv_WriteData(uint8_t Data)
 * @function   :Write a byte of data using Software SPI (HAL version)
 * @parameters :Data:Data to be written
 * @retvalue   :None
******************************************************************************/
void SPIv_WriteData(uint8_t Data)
{
    uint8_t i = 0;
    for(i = 8; i > 0; i--)
    {
        if(Data & 0x80)
            SPI_MOSI_SET;
        else
            SPI_MOSI_CLR;

        SPI_SCLK_CLR;
        SPI_SCLK_SET;
        Data <<= 1;
    }
}