#include "ds18b20.h"

#define DS18B20_PORT    GPIOC
#define DS18B20_PIN     GPIO_PIN_1

static void Delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000);
    while((DWT->CYCCNT - start) < ticks);
}

static void DS18B20_Output(void)
{
  GPIO_InitTypeDef conf = {0};
  conf.Pin = DS18B20_PIN;
  conf.Mode = GPIO_MODE_OUTPUT_PP;
  conf.Pull = GPIO_NOPULL;
  conf.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(DS18B20_PORT, &conf);
}

static void DS18B20_Input(void)
{
  GPIO_InitTypeDef conf = {0};
  conf.Pin = DS18B20_PIN;
  conf.Mode = GPIO_MODE_INPUT;
  conf.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(DS18B20_PORT, &conf);
}

static uint8_t DS18B20_Init(void)
{
  uint8_t res;
  DS18B20_Output();
  HAL_GPIO_WritePin(DS18B20_PORT, DS18B20_PIN, GPIO_PIN_RESET);
  Delay_us(480);
  DS18B20_Input();
  Delay_us(60);

  res = HAL_GPIO_ReadPin(DS18B20_PORT, DS18B20_PIN);
  Delay_us(420);
  return res;
}

static void DS18B20_WriteByte(uint8_t dat)
{
  uint8_t i;
  for(i=0; i<8; i++)
  {
    DS18B20_Output();
    HAL_GPIO_WritePin(DS18B20_PORT, DS18B20_PIN, GPIO_PIN_RESET);
    Delay_us(2);

    if(dat & 0x01)
      DS18B20_Input();

    Delay_us(60);
    DS18B20_Input();
    dat >>= 1;
  }
}

static uint8_t DS18B20_ReadByte(void)
{
  uint8_t i, dat=0;
  for(i=0; i<8; i++)
  {
    DS18B20_Output();
    HAL_GPIO_WritePin(DS18B20_PORT, DS18B20_PIN, GPIO_PIN_RESET);
    Delay_us(2);
    DS18B20_Input();
    Delay_us(10);

    dat >>= 1;
    if(HAL_GPIO_ReadPin(DS18B20_PORT, DS18B20_PIN))
      dat |= 0x80;

    Delay_us(50);
  }
  return dat;
}

float DS18B20_ReadTemperature(void)
{
  uint8_t L, H;
  int16_t temp;

  if(DS18B20_Init() == 0)
  {
    DS18B20_WriteByte(0xCC);
    DS18B20_WriteByte(0x44);
    HAL_Delay(100);

    DS18B20_Init();
    DS18B20_WriteByte(0xCC);
    DS18B20_WriteByte(0xBE);

    L = DS18B20_ReadByte();
    H = DS18B20_ReadByte();

    temp = (H << 8) | L;
    return temp / 16.0f;
  }
  return -273.15f;
}