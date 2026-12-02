#ifndef PY32F071_I2C_GPIO_H
#define PY32F071_I2C_GPIO_H
#include "drivers/py32f071/port.h"

// Pin selection is per board. In particular, K1 uses PF5/PF6,
// while K10 Pro uses PB8/PB9 because PF5/PF6 belong to BK4829.
typedef struct {
  uint8_t port;
  uint8_t scl;
  uint8_t sda;
} Py32I2cPins;
extern const Py32I2cPins BOARD_I2C_PINS;
#endif
