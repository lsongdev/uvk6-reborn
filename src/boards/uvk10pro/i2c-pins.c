#include "drivers/py32f071/i2c-gpio.h"
#include "boards/uvk10pro/pins.h"

// BK1080 (0x40) and SI4732 (0x11) are on the shared PB8/PB9 bus.
// Firmware decides which receiver is populated; this map is independent.
const Py32I2cPins BOARD_I2C_PINS = {
  UVK10PRO_I2C_PORT, UVK10PRO_I2C_SCL, UVK10PRO_I2C_SDA
};
