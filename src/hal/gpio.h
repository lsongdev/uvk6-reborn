#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#include <stdbool.h>

// Board signals driven or read one at a time. Each board maps them to its
// own port and pin; drivers never name ports or registers. A line a board
// lacks ignores writes and reads false.
typedef enum {
  GPIO_BK48X9_SCN,
  GPIO_BK48X9_SCL,
  GPIO_BK48X9_SDA, // Bidirectional: see GPIO_SetInput.
  GPIO_ST7565_CS, // Optional: hardware chip select on UV-K6.
  GPIO_ST7565_A0,
  GPIO_ST7565_RES,
  GPIO_BK1080,     // BK1080 enable (low = on), if the board has one.
  GPIO_SI4732_RESET, // Independent SI4732 reset (legacy K6 mod shares the pin).
  GPIO_AUDIO_PATH, // Speaker amplifier.
  GPIO_PTT,        // Input, low while pressed.
  // Key matrix, in devices/keyboard.c scan order; each group contiguous.
  GPIO_KEY_OUT0, GPIO_KEY_OUT1, GPIO_KEY_OUT2, GPIO_KEY_OUT3,
  GPIO_KEY_IN0, GPIO_KEY_IN1, GPIO_KEY_IN2, GPIO_KEY_IN3,
} GpioLine;

void GPIO_Write(GpioLine line, bool high);
bool GPIO_Read(GpioLine line);
// Switches a bidirectional line between input and push-pull output.
void GPIO_SetInput(GpioLine line, bool input);

#endif
