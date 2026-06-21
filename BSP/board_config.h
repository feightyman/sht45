#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../Core/Inc/main.h"
#include "../Core/Inc/i2c.h"
#include "../Core/Inc/spi.h"

#define BOARD_SHT45_I2C_HANDLE      hi2c1
#define BOARD_SHT45_I2C_ADDR_7BIT   (0x44U)
#define BOARD_SHT45_I2C_TIMEOUT_MS  (100U)

#define BOARD_SHT45_SCL_GPIO_PORT   GPIOB
#define BOARD_SHT45_SCL_PIN         GPIO_PIN_6
#define BOARD_SHT45_SDA_GPIO_PORT   GPIOB
#define BOARD_SHT45_SDA_PIN         GPIO_PIN_7

#define BOARD_OLED_SPI_HANDLE       hspi1
#define BOARD_OLED_SPI_TIMEOUT_MS   (100U)
#define BOARD_OLED_WIDTH            (128U)
#define BOARD_OLED_HEIGHT           (64U)
#define BOARD_OLED_PAGE_COUNT       (8U)

#define BOARD_OLED_SCK_GPIO_PORT    GPIOA
#define BOARD_OLED_SCK_PIN          GPIO_PIN_5
#define BOARD_OLED_MOSI_GPIO_PORT   GPIOA
#define BOARD_OLED_MOSI_PIN         GPIO_PIN_7
#define BOARD_OLED_CS_GPIO_PORT     GPIOA
#define BOARD_OLED_CS_PIN           GPIO_PIN_4
#define BOARD_OLED_DC_GPIO_PORT     GPIOB
#define BOARD_OLED_DC_PIN           GPIO_PIN_0
#define BOARD_OLED_RES_GPIO_PORT    GPIOB
#define BOARD_OLED_RES_PIN          GPIO_PIN_1

#define BOARD_APP_REFRESH_MS        (1000U)

#ifdef __cplusplus
}
#endif

#endif /* BOARD_CONFIG_H */
