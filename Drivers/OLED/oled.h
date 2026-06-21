#ifndef OLED_H
#define OLED_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "../../Core/Inc/main.h"

HAL_StatusTypeDef OLED_Init(void);
HAL_StatusTypeDef OLED_Clear(void);
HAL_StatusTypeDef OLED_SetCursor(uint8_t column, uint8_t page);
HAL_StatusTypeDef OLED_WriteString(const char *text);
HAL_StatusTypeDef OLED_ShowHello(void);
HAL_StatusTypeDef OLED_ShowLines(const char *line0, const char *line1, const char *line2);

#ifdef __cplusplus
}
#endif

#endif /* OLED_H */
