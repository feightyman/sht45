#include "oled.h"
#include "../../BSP/board_config.h"

static void OLED_CS(GPIO_PinState state)
{
  HAL_GPIO_WritePin(BOARD_OLED_CS_GPIO_PORT, BOARD_OLED_CS_PIN, state);
}

static void OLED_DC(GPIO_PinState state)
{
  HAL_GPIO_WritePin(BOARD_OLED_DC_GPIO_PORT, BOARD_OLED_DC_PIN, state);
}

static void OLED_RES(GPIO_PinState state)
{
  HAL_GPIO_WritePin(BOARD_OLED_RES_GPIO_PORT, BOARD_OLED_RES_PIN, state);
}

static HAL_StatusTypeDef OLED_WriteCommand(uint8_t command)
{
  HAL_StatusTypeDef status;

  OLED_DC(GPIO_PIN_RESET);
  OLED_CS(GPIO_PIN_RESET);
  status = HAL_SPI_Transmit(&BOARD_OLED_SPI_HANDLE, &command, 1U, BOARD_OLED_SPI_TIMEOUT_MS);
  OLED_CS(GPIO_PIN_SET);

  return status;
}

static HAL_StatusTypeDef OLED_WriteData(uint8_t *data, uint16_t size)
{
  HAL_StatusTypeDef status;

  OLED_DC(GPIO_PIN_SET);
  OLED_CS(GPIO_PIN_RESET);
  status = HAL_SPI_Transmit(&BOARD_OLED_SPI_HANDLE, data, size, BOARD_OLED_SPI_TIMEOUT_MS);
  OLED_CS(GPIO_PIN_SET);

  return status;
}

static void OLED_LoadGlyph(char c, uint8_t glyph[5])
{
  glyph[0] = 0x00U;
  glyph[1] = 0x00U;
  glyph[2] = 0x00U;
  glyph[3] = 0x00U;
  glyph[4] = 0x00U;

  switch (c)
  {
    case ' ':
      break;
    case '%':
      glyph[0] = 0x62U; glyph[1] = 0x64U; glyph[2] = 0x08U; glyph[3] = 0x13U; glyph[4] = 0x23U;
      break;
    case '-':
      glyph[0] = 0x08U; glyph[1] = 0x08U; glyph[2] = 0x08U; glyph[3] = 0x08U; glyph[4] = 0x08U;
      break;
    case '.':
      glyph[1] = 0x60U; glyph[2] = 0x60U;
      break;
    case ':':
      glyph[1] = 0x36U; glyph[2] = 0x36U;
      break;
    case '0':
      glyph[0] = 0x3EU; glyph[1] = 0x51U; glyph[2] = 0x49U; glyph[3] = 0x45U; glyph[4] = 0x3EU;
      break;
    case '1':
      glyph[1] = 0x42U; glyph[2] = 0x7FU; glyph[3] = 0x40U;
      break;
    case '2':
      glyph[0] = 0x42U; glyph[1] = 0x61U; glyph[2] = 0x51U; glyph[3] = 0x49U; glyph[4] = 0x46U;
      break;
    case '3':
      glyph[0] = 0x21U; glyph[1] = 0x41U; glyph[2] = 0x45U; glyph[3] = 0x4BU; glyph[4] = 0x31U;
      break;
    case '4':
      glyph[0] = 0x18U; glyph[1] = 0x14U; glyph[2] = 0x12U; glyph[3] = 0x7FU; glyph[4] = 0x10U;
      break;
    case '5':
      glyph[0] = 0x27U; glyph[1] = 0x45U; glyph[2] = 0x45U; glyph[3] = 0x45U; glyph[4] = 0x39U;
      break;
    case '6':
      glyph[0] = 0x3CU; glyph[1] = 0x4AU; glyph[2] = 0x49U; glyph[3] = 0x49U; glyph[4] = 0x30U;
      break;
    case '7':
      glyph[0] = 0x01U; glyph[1] = 0x71U; glyph[2] = 0x09U; glyph[3] = 0x05U; glyph[4] = 0x03U;
      break;
    case '8':
      glyph[0] = 0x36U; glyph[1] = 0x49U; glyph[2] = 0x49U; glyph[3] = 0x49U; glyph[4] = 0x36U;
      break;
    case '9':
      glyph[0] = 0x06U; glyph[1] = 0x49U; glyph[2] = 0x49U; glyph[3] = 0x29U; glyph[4] = 0x1EU;
      break;
    case 'C':
      glyph[0] = 0x3EU; glyph[1] = 0x41U; glyph[2] = 0x41U; glyph[3] = 0x41U; glyph[4] = 0x22U;
      break;
    case 'D':
      glyph[0] = 0x7FU; glyph[1] = 0x41U; glyph[2] = 0x41U; glyph[3] = 0x22U; glyph[4] = 0x1CU;
      break;
    case 'E':
      glyph[0] = 0x7FU; glyph[1] = 0x49U; glyph[2] = 0x49U; glyph[3] = 0x49U; glyph[4] = 0x41U;
      break;
    case 'H':
      glyph[0] = 0x7FU; glyph[1] = 0x08U; glyph[2] = 0x08U; glyph[3] = 0x08U; glyph[4] = 0x7FU;
      break;
    case 'L':
      glyph[0] = 0x7FU; glyph[1] = 0x40U; glyph[2] = 0x40U; glyph[3] = 0x40U; glyph[4] = 0x40U;
      break;
    case 'O':
      glyph[0] = 0x3EU; glyph[1] = 0x41U; glyph[2] = 0x41U; glyph[3] = 0x41U; glyph[4] = 0x3EU;
      break;
    case 'S':
      glyph[0] = 0x46U; glyph[1] = 0x49U; glyph[2] = 0x49U; glyph[3] = 0x49U; glyph[4] = 0x31U;
      break;
    case 'T':
      glyph[0] = 0x01U; glyph[1] = 0x01U; glyph[2] = 0x7FU; glyph[3] = 0x01U; glyph[4] = 0x01U;
      break;
    case 'e':
      glyph[0] = 0x38U; glyph[1] = 0x54U; glyph[2] = 0x54U; glyph[3] = 0x54U; glyph[4] = 0x18U;
      break;
    case 'h':
      glyph[0] = 0x7FU; glyph[1] = 0x08U; glyph[2] = 0x04U; glyph[3] = 0x04U; glyph[4] = 0x78U;
      break;
    case 'i':
      glyph[1] = 0x44U; glyph[2] = 0x7DU; glyph[3] = 0x40U;
      break;
    case 'l':
      glyph[1] = 0x41U; glyph[2] = 0x7FU; glyph[3] = 0x40U;
      break;
    case 'm':
      glyph[0] = 0x7CU; glyph[1] = 0x04U; glyph[2] = 0x18U; glyph[3] = 0x04U; glyph[4] = 0x78U;
      break;
    case 'n':
      glyph[0] = 0x7CU; glyph[1] = 0x08U; glyph[2] = 0x04U; glyph[3] = 0x04U; glyph[4] = 0x78U;
      break;
    case 'o':
      glyph[0] = 0x38U; glyph[1] = 0x44U; glyph[2] = 0x44U; glyph[3] = 0x44U; glyph[4] = 0x38U;
      break;
    case 'p':
      glyph[0] = 0x7CU; glyph[1] = 0x14U; glyph[2] = 0x14U; glyph[3] = 0x14U; glyph[4] = 0x08U;
      break;
    case 'r':
      glyph[0] = 0x7CU; glyph[1] = 0x08U; glyph[2] = 0x04U; glyph[3] = 0x04U; glyph[4] = 0x08U;
      break;
    case 's':
      glyph[0] = 0x48U; glyph[1] = 0x54U; glyph[2] = 0x54U; glyph[3] = 0x54U; glyph[4] = 0x20U;
      break;
    case 'u':
      glyph[0] = 0x3CU; glyph[1] = 0x40U; glyph[2] = 0x40U; glyph[3] = 0x20U; glyph[4] = 0x7CU;
      break;
    default:
      break;
  }
}

static HAL_StatusTypeDef OLED_WriteChar(char c)
{
  uint8_t data[6];

  OLED_LoadGlyph(c, data);
  data[5] = 0x00U;

  return OLED_WriteData(data, sizeof(data));
}

HAL_StatusTypeDef OLED_SetCursor(uint8_t column, uint8_t page)
{
  HAL_StatusTypeDef status;

  if (column >= BOARD_OLED_WIDTH)
  {
    column = 0U;
  }
  if (page >= BOARD_OLED_PAGE_COUNT)
  {
    page = 0U;
  }

  status = OLED_WriteCommand((uint8_t)(0xB0U + page));
  if (status != HAL_OK)
  {
    return status;
  }
  status = OLED_WriteCommand((uint8_t)(0x00U + (column & 0x0FU)));
  if (status != HAL_OK)
  {
    return status;
  }

  return OLED_WriteCommand((uint8_t)(0x10U + ((column >> 4) & 0x0FU)));
}

HAL_StatusTypeDef OLED_Clear(void)
{
  uint8_t zeros[BOARD_OLED_WIDTH];
  uint16_t i;
  uint8_t page;
  HAL_StatusTypeDef status;

  for (i = 0U; i < BOARD_OLED_WIDTH; i++)
  {
    zeros[i] = 0x00U;
  }

  for (page = 0U; page < BOARD_OLED_PAGE_COUNT; page++)
  {
    status = OLED_SetCursor(0U, page);
    if (status != HAL_OK)
    {
      return status;
    }
    status = OLED_WriteData(zeros, BOARD_OLED_WIDTH);
    if (status != HAL_OK)
    {
      return status;
    }
  }

  return OLED_SetCursor(0U, 0U);
}

HAL_StatusTypeDef OLED_WriteString(const char *text)
{
  HAL_StatusTypeDef status;

  while ((text != 0) && (*text != '\0'))
  {
    status = OLED_WriteChar(*text);
    if (status != HAL_OK)
    {
      return status;
    }
    text++;
  }

  return HAL_OK;
}

HAL_StatusTypeDef OLED_Init(void)
{
  static const uint8_t init_commands[] = {
    0xAEU, 0x20U, 0x02U, 0xB0U, 0xC8U, 0x00U, 0x10U, 0x40U,
    0x81U, 0x7FU, 0xA1U, 0xA6U, 0xA8U, 0x3FU, 0xA4U, 0xD3U,
    0x00U, 0xD5U, 0x80U, 0xD9U, 0xF1U, 0xDAU, 0x12U, 0xDBU,
    0x40U, 0x8DU, 0x14U, 0xAFU
  };
  uint8_t i;
  HAL_StatusTypeDef status;

  OLED_CS(GPIO_PIN_SET);
  OLED_DC(GPIO_PIN_SET);
  OLED_RES(GPIO_PIN_RESET);
  HAL_Delay(20U);
  OLED_RES(GPIO_PIN_SET);
  HAL_Delay(20U);

  for (i = 0U; i < sizeof(init_commands); i++)
  {
    status = OLED_WriteCommand(init_commands[i]);
    if (status != HAL_OK)
    {
      return status;
    }
  }

  return OLED_Clear();
}

HAL_StatusTypeDef OLED_ShowHello(void)
{
  HAL_StatusTypeDef status;

  status = OLED_Clear();
  if (status != HAL_OK)
  {
    return status;
  }
  status = OLED_SetCursor(16U, 3U);
  if (status != HAL_OK)
  {
    return status;
  }

  return OLED_WriteString("Hello OLED");
}

HAL_StatusTypeDef OLED_ShowLines(const char *line0, const char *line1, const char *line2)
{
  HAL_StatusTypeDef status;

  status = OLED_Clear();
  if (status != HAL_OK)
  {
    return status;
  }

  if (line0 != 0)
  {
    status = OLED_SetCursor(0U, 0U);
    if (status != HAL_OK)
    {
      return status;
    }
    status = OLED_WriteString(line0);
    if (status != HAL_OK)
    {
      return status;
    }
  }

  if (line1 != 0)
  {
    status = OLED_SetCursor(0U, 2U);
    if (status != HAL_OK)
    {
      return status;
    }
    status = OLED_WriteString(line1);
    if (status != HAL_OK)
    {
      return status;
    }
  }

  if (line2 != 0)
  {
    status = OLED_SetCursor(0U, 4U);
    if (status != HAL_OK)
    {
      return status;
    }
    status = OLED_WriteString(line2);
  }

  return status;
}
