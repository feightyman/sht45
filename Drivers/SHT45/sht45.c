#include "sht45.h"
#include "../../BSP/board_config.h"

#define SHT45_I2C_ADDR          ((uint16_t)(BOARD_SHT45_I2C_ADDR_7BIT << 1))
#define SHT45_CMD_MEASURE_HIGH  (0xFDU)
#define SHT45_CMD_SOFT_RESET    (0x94U)
#define SHT45_MEASURE_DELAY_MS  (10U)

static uint8_t SHT45_Crc8(const uint8_t *data, uint8_t length)
{
  uint8_t crc;
  uint8_t i;

  crc = 0xFFU;
  while (length > 0U)
  {
    crc ^= *data;
    data++;
    length--;

    for (i = 0U; i < 8U; i++)
    {
      if ((crc & 0x80U) != 0U)
      {
        crc = (uint8_t)((crc << 1) ^ 0x31U);
      }
      else
      {
        crc = (uint8_t)(crc << 1);
      }
    }
  }

  return crc;
}

HAL_StatusTypeDef SHT45_Init(void)
{
  uint8_t command;
  HAL_StatusTypeDef status;

  command = SHT45_CMD_SOFT_RESET;
  status = HAL_I2C_Master_Transmit(&BOARD_SHT45_I2C_HANDLE, SHT45_I2C_ADDR, &command, 1U, BOARD_SHT45_I2C_TIMEOUT_MS);
  if (status != HAL_OK)
  {
    return status;
  }

  HAL_Delay(2U);
  return HAL_OK;
}

HAL_StatusTypeDef SHT45_Read(SHT45_Data_t *data)
{
  uint8_t command;
  uint8_t rx[6];
  uint16_t raw_temperature;
  uint16_t raw_humidity;
  int32_t temperature_x10;
  int32_t humidity_x10;
  HAL_StatusTypeDef status;

  if (data == 0)
  {
    return HAL_ERROR;
  }

  command = SHT45_CMD_MEASURE_HIGH;
  status = HAL_I2C_Master_Transmit(&BOARD_SHT45_I2C_HANDLE, SHT45_I2C_ADDR, &command, 1U, BOARD_SHT45_I2C_TIMEOUT_MS);
  if (status != HAL_OK)
  {
    return status;
  }

  HAL_Delay(SHT45_MEASURE_DELAY_MS);

  status = HAL_I2C_Master_Receive(&BOARD_SHT45_I2C_HANDLE, SHT45_I2C_ADDR, rx, sizeof(rx), BOARD_SHT45_I2C_TIMEOUT_MS);
  if (status != HAL_OK)
  {
    return status;
  }

  if ((SHT45_Crc8(&rx[0], 2U) != rx[2]) || (SHT45_Crc8(&rx[3], 2U) != rx[5]))
  {
    return HAL_ERROR;
  }

  raw_temperature = (uint16_t)(((uint16_t)rx[0] << 8) | rx[1]);
  raw_humidity = (uint16_t)(((uint16_t)rx[3] << 8) | rx[4]);

  temperature_x10 = -450L + ((1750L * (int32_t)raw_temperature + 32767L) / 65535L);
  humidity_x10 = -60L + ((1250L * (int32_t)raw_humidity + 32767L) / 65535L);

  if (humidity_x10 < 0L)
  {
    humidity_x10 = 0L;
  }
  if (humidity_x10 > 1000L)
  {
    humidity_x10 = 1000L;
  }

  data->temperature_x10 = (int16_t)temperature_x10;
  data->humidity_x10 = (uint16_t)humidity_x10;

  return HAL_OK;
}
