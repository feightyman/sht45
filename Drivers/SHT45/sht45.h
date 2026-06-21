#ifndef SHT45_H
#define SHT45_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "../../Core/Inc/main.h"

typedef struct
{
  int16_t temperature_x10;
  uint16_t humidity_x10;
} SHT45_Data_t;

HAL_StatusTypeDef SHT45_Init(void);
HAL_StatusTypeDef SHT45_Read(SHT45_Data_t *data);

#ifdef __cplusplus
}
#endif

#endif /* SHT45_H */
