#include "24cxx.h"

/*****************************************************************************
 * @name       :void AT24CXX_Init(void)
 * @function   :Initialize IIC interface
 * @note       :HAL库中 I2C 已由 CubeMX 在 MX_I2C1_Init() 中初始化
 *****************************************************************************/
void AT24CXX_Init(void)
{
    // HAL库中 I2C 已在 main.c 的 MX_I2C1_Init() 中完成初始化
    // 此函数保留为空，保持接口兼容
}

/*****************************************************************************
 * @name       :uint8_t AT24CXX_ReadOneByte(uint16_t ReadAddr)
 * @function   :Read one byte from AT24CXX at specified address
 * @parameters :ReadAddr: address to read
 * @retvalue   :Read data
 *****************************************************************************/
uint8_t AT24CXX_ReadOneByte(uint16_t ReadAddr)
{
    uint8_t temp = 0;

    if(EE_TYPE > AT24C16)
    {
        // 大于 AT24C16 使用 16位地址
        HAL_I2C_Mem_Read(&AT24CXX_I2C, AT24CXX_ADDR, ReadAddr,
                         I2C_MEMADD_SIZE_16BIT, &temp, 1, 100);
    }
    else
    {
        // AT24C01~AT24C16 使用 8位地址
        // 对于 AT24C04/08/16，高位地址编码在设备地址中
        uint8_t devAddr = AT24CXX_ADDR + ((ReadAddr / 256) << 1);
        HAL_I2C_Mem_Read(&AT24CXX_I2C, devAddr, ReadAddr % 256,
                         I2C_MEMADD_SIZE_8BIT, &temp, 1, 100);
    }

    return temp;
}

/*****************************************************************************
 * @name       :void AT24CXX_WriteOneByte(uint16_t WriteAddr, uint8_t DataToWrite)
 * @function   :Write one byte to AT24CXX at specified address
 * @parameters :WriteAddr: destination address
 *              DataToWrite: data to write
 * @retvalue   :None
 *****************************************************************************/
void AT24CXX_WriteOneByte(uint16_t WriteAddr, uint8_t DataToWrite)
{
    if(EE_TYPE > AT24C16)
    {
        HAL_I2C_Mem_Write(&AT24CXX_I2C, AT24CXX_ADDR, WriteAddr,
                          I2C_MEMADD_SIZE_16BIT, &DataToWrite, 1, 100);
    }
    else
    {
        uint8_t devAddr = AT24CXX_ADDR + ((WriteAddr / 256) << 1);
        HAL_I2C_Mem_Write(&AT24CXX_I2C, devAddr, WriteAddr % 256,
                          I2C_MEMADD_SIZE_8BIT, &DataToWrite, 1, 100);
    }

    HAL_Delay(10);  // EEPROM 写入需要等待
}

/*****************************************************************************
 * @name       :void AT24CXX_WriteLenByte(...)
 * @function   :Write data with specified length at specified address
 * @parameters :WriteAddr: start address
 *              DataToWrite: data to write
 *              Len: length (2 or 4)
 * @retvalue   :None
 *****************************************************************************/
void AT24CXX_WriteLenByte(uint16_t WriteAddr, uint32_t DataToWrite, uint8_t Len)
{
    uint8_t t;
    for(t = 0; t < Len; t++)
    {
        AT24CXX_WriteOneByte(WriteAddr + t, (DataToWrite >> (8 * t)) & 0xff);
    }
}

/*****************************************************************************
 * @name       :uint32_t AT24CXX_ReadLenByte(uint16_t ReadAddr, uint8_t Len)
 * @function   :Read data with specified length at specified address
 * @parameters :ReadAddr: start address
 *              Len: length (2 or 4)
 * @retvalue   :Read data
 *****************************************************************************/
uint32_t AT24CXX_ReadLenByte(uint16_t ReadAddr, uint8_t Len)
{
    uint8_t t;
    uint32_t temp = 0;
    for(t = 0; t < Len; t++)
    {
        temp <<= 8;
        temp += AT24CXX_ReadOneByte(ReadAddr + Len - t - 1);
    }
    return temp;
}

/*****************************************************************************
 * @name       :uint8_t AT24CXX_Check(void)
 * @function   :Check AT24CXX is working
 * @retvalue   :0-success, 1-failed
 *****************************************************************************/
uint8_t AT24CXX_Check(void)
{
    uint8_t temp;
    temp = AT24CXX_ReadOneByte(255);
    if(temp == 0X55) return 0;
    else
    {
        AT24CXX_WriteOneByte(255, 0X55);
        temp = AT24CXX_ReadOneByte(255);
        if(temp == 0X55) return 0;
    }
    return 1;
}

/*****************************************************************************
 * @name       :void AT24CXX_Read(...)
 * @function   :Read specified number of bytes
 * @parameters :ReadAddr: start address
 *              pBuffer: data buffer
 *              NumToRead: number of bytes to read
 * @retvalue   :None
 *****************************************************************************/
void AT24CXX_Read(uint16_t ReadAddr, uint8_t *pBuffer, uint16_t NumToRead)
{
    while(NumToRead)
    {
        *pBuffer++ = AT24CXX_ReadOneByte(ReadAddr++);
        NumToRead--;
    }
}

/*****************************************************************************
 * @name       :void AT24CXX_Write(...)
 * @function   :Write specified number of bytes
 * @parameters :WriteAddr: start address
 *              pBuffer: data buffer
 *              NumToWrite: number of bytes to write
 * @retvalue   :None
 *****************************************************************************/
void AT24CXX_Write(uint16_t WriteAddr, uint8_t *pBuffer, uint16_t NumToWrite)
{
    while(NumToWrite--)
    {
        AT24CXX_WriteOneByte(WriteAddr, *pBuffer);
        WriteAddr++;
        pBuffer++;
    }
}