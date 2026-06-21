#include "app_temp_humi.h"
#include <stdio.h>
#include "../BSP/board_config.h"
#include "../Drivers/OLED/oled.h"
#include "../Drivers/SHT45/sht45.h"

static uint32_t app_last_refresh_tick;

static void App_FormatTemperature(char *buffer, unsigned int buffer_size, int16_t temperature_x10)
{
  int16_t abs_temperature;
  const char *sign;

  if (temperature_x10 < 0)
  {
    sign = "-";
    abs_temperature = (int16_t)(-temperature_x10);
  }
  else
  {
    sign = "";
    abs_temperature = temperature_x10;
  }

  (void)snprintf(buffer, buffer_size, "Temp: %s%d.%d C", sign, abs_temperature / 10, abs_temperature % 10);
}

static void App_FormatHumidity(char *buffer, unsigned int buffer_size, uint16_t humidity_x10)
{
  (void)snprintf(buffer, buffer_size, "Humi: %u.%u %%", humidity_x10 / 10U, humidity_x10 % 10U);
}

void App_TempHumi_Init(void)
{
  (void)OLED_Init();
  (void)OLED_ShowHello();
  (void)SHT45_Init();

  app_last_refresh_tick = HAL_GetTick();
}

void App_TempHumi_Task(void)
{
  uint32_t now_tick;
  SHT45_Data_t data;
  char line0[18];
  char line1[18];

  now_tick = HAL_GetTick();
  if ((now_tick - app_last_refresh_tick) < BOARD_APP_REFRESH_MS)
  {
    return;
  }
  app_last_refresh_tick = now_tick;

  if (SHT45_Read(&data) != HAL_OK)
  {
    (void)OLED_ShowLines("Sensor Error", 0, 0);
    return;
  }

  App_FormatTemperature(line0, sizeof(line0), data.temperature_x10);
  App_FormatHumidity(line1, sizeof(line1), data.humidity_x10);
  (void)OLED_ShowLines(line0, line1, 0);
}
