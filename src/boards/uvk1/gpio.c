#include "boards/uvk1/pins.h"
#include "hal/gpio.h"
#include "hal/board.h"

const Py32GpioLine GPIO_LINES[] = {
  [GPIO_BK48X9_SCN] = UVK1_LINE_BK_CSN, // idle high
  [GPIO_BK48X9_SCL] = UVK1_LINE_BK_SCL, // idle high
  [GPIO_BK48X9_SDA] = UVK1_LINE_BK_SDA, // idle high
  [GPIO_ST7565_CS] = UVK1_LINE_LCD_CS,  // idle high
  [GPIO_ST7565_A0] = UVK1_LINE_LCD_DC, // idle high
  [GPIO_ST7565_RES] = PY32_GPIO_NONE,
  [GPIO_BK1080] = PY32_GPIO_NONE,
  [GPIO_SI4732_RESET] = PY32_GPIO_NONE,
  [GPIO_AUDIO_PATH] = UVK1_LINE_AUDIO, // idle low (mute)
  [GPIO_PTT] = UVK1_LINE_PTT, // pull up
  // The matrix runs from the high pins down (reference PIN_COL(n) = PB6-n,
  // row n = PB15-n); measured on the radio 2026-10-19: MENU = PB6/PB15.
  [GPIO_KEY_OUT0] = UVK1_LINE_KEY_OUT0, // all columns idle high
  [GPIO_KEY_OUT1] = UVK1_LINE_KEY_OUT1,
  [GPIO_KEY_OUT2] = UVK1_LINE_KEY_OUT2,
  [GPIO_KEY_OUT3] = UVK1_LINE_KEY_OUT3,
  [GPIO_KEY_IN0] = UVK1_LINE_KEY_IN0, // all rows pull up
  [GPIO_KEY_IN1] = UVK1_LINE_KEY_IN1,
  [GPIO_KEY_IN2] = UVK1_LINE_KEY_IN2,
  [GPIO_KEY_IN3] = UVK1_LINE_KEY_IN3,
};
const uint8_t BOARD_KEYPAD_IDLE_LEVELS = 0x0F;
