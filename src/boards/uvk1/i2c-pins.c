#include "drivers/py32f071/i2c-gpio.h"
#include "boards/uvk1/pins.h"

const Py32I2cPins BOARD_I2C_PINS = {
  PY32_PORT_F, UVK1_I2C_SCL, UVK1_I2C_SDA
};
