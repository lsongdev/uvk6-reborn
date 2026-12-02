#include "hal/gpio.h"
#include "hal/board.h"
#include "boards/uvk10pro/pins.h"

// K10-specific radio/LCD wiring only. This is a partial BSP, not a
// flashable board target. Unmapped signals MUST be explicitly NONE,
// never default {0,0} (which would accidentally select PA0).
const Py32GpioLine GPIO_LINES[] = {
  [GPIO_BK48X9_SCN] = PY32_GPIO_LINE(F, UVK10PRO_BK_CSN),
  [GPIO_BK48X9_SCL] = PY32_GPIO_LINE(F, UVK10PRO_BK_SCL),
  [GPIO_BK48X9_SDA] = PY32_GPIO_LINE(F, UVK10PRO_BK_SDA),
  [GPIO_ST7565_CS]  = PY32_GPIO_LINE(B, UVK10PRO_LCD_CS),
  [GPIO_ST7565_A0]  = PY32_GPIO_LINE(F, UVK10PRO_LCD_DC),
  [GPIO_ST7565_RES] = PY32_GPIO_NONE, // stock sends software reset
  [GPIO_BK1080]     = PY32_GPIO_NONE, // no verified reset/enable GPIO
  [GPIO_AUDIO_PATH] = PY32_GPIO_NONE, // do not drive PA on a mapping-only port
  [GPIO_PTT]        = PY32_GPIO_LINE(C, 13), // input, active-low
  // Keyboard uses 4 outputs x 5 inputs; existing shared scanner cannot
  // safely express it. In particular, PA14 is SWCLK: leave all keys off.
  [GPIO_KEY_OUT0]   = PY32_GPIO_NONE,
  [GPIO_KEY_OUT1]   = PY32_GPIO_NONE,
  [GPIO_KEY_OUT2]   = PY32_GPIO_NONE,
  [GPIO_KEY_OUT3]   = PY32_GPIO_NONE,
  [GPIO_KEY_IN0]    = PY32_GPIO_NONE,
  [GPIO_KEY_IN1]    = PY32_GPIO_NONE,
  [GPIO_KEY_IN2]    = PY32_GPIO_NONE,
  [GPIO_KEY_IN3]    = PY32_GPIO_NONE,
};
const uint8_t BOARD_KEYPAD_IDLE_LEVELS = 0u;
