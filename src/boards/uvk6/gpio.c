#include "boards/uvk6/pins.h"
#include "hal/board.h"
#include "hal/gpio.h"

const Dp32GpioLine GPIO_LINES[] = {
    [GPIO_ST7565_CS] = DP32_GPIO_NONE, // SPI0 owns PB7.
    [GPIO_BK48X9_SCN] = UVK6_LINE_BK_CSN,
    [GPIO_BK48X9_SCL] = UVK6_LINE_BK_SCL,
    [GPIO_BK48X9_SDA] = UVK6_LINE_BK_SDA,
    [GPIO_ST7565_A0] = UVK6_LINE_LCD_DC,
    [GPIO_ST7565_RES] = UVK6_LINE_LCD_RES,
    [GPIO_BK1080] = UVK6_LINE_BK1080_ENABLE,
    [GPIO_AUDIO_PATH] = UVK6_LINE_AUDIO,
    [GPIO_PTT] = UVK6_LINE_PTT,
    [GPIO_KEY_OUT0] = UVK6_LINE_KEY_OUT0,
    [GPIO_KEY_OUT1] = UVK6_LINE_KEY_OUT1,
    [GPIO_KEY_OUT2] = UVK6_LINE_KEY_OUT2,
    [GPIO_KEY_OUT3] = UVK6_LINE_KEY_OUT3,
    [GPIO_KEY_IN0] = UVK6_LINE_KEY_IN0,
    [GPIO_KEY_IN1] = UVK6_LINE_KEY_IN1,
    [GPIO_KEY_IN2] = UVK6_LINE_KEY_IN2,
    [GPIO_KEY_IN3] = UVK6_LINE_KEY_IN3,
};

// PA10/PA11 double as the EEPROM I2C bus (idle high); PA12/PA13 go to the
// voice chip, which the stock firmware leaves at PA12 low, PA13 high.
const uint8_t BOARD_KEYPAD_IDLE_LEVELS = 0x0B;
