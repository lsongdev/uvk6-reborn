/* Copyright 2023 Dual Tachyon
 * https://github.com/DualTachyon
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 *     Unless required by applicable law or agreed to in writing, software
 *     distributed under the License is distributed on an "AS IS" BASIS,
 *     WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *     See the License for the specific language governing permissions and
 *     limitations under the License.
 */

// UV-K6 pin numbers on the DP32G030 ports, for board files only. Drivers
// and higher layers use hal/gpio.h lines instead.
#ifndef BOARDS_UVK6_CONFIG_H
#define BOARDS_UVK6_CONFIG_H

#include "drivers/dp32g030/gpio-bits.h"

enum GPIOA_PINS {
	GPIOA_PIN_KEYBOARD_0 = 3,
	GPIOA_PIN_KEYBOARD_1 = 4,
	GPIOA_PIN_KEYBOARD_2 = 5,
	GPIOA_PIN_KEYBOARD_3 = 6,
	GPIOA_PIN_KEYBOARD_4 = 10, // Shared with I2C!
	GPIOA_PIN_KEYBOARD_5 = 11, // Shared with I2C!
	GPIOA_PIN_KEYBOARD_6 = 12, // Shared with voice chip!
	GPIOA_PIN_KEYBOARD_7 = 13, // Shared with voice chip!

	GPIOA_PIN_I2C_SCL = 10, // Shared with keyboard!
	GPIOA_PIN_I2C_SDA = 11, // Shared with keyboard!

	GPIOA_PIN_VOICE_0 = 12, // Shared with keyboard!
	GPIOA_PIN_VOICE_1 = 13, // Shared with keyboard!
};

enum GPIOB_PINS {
	GPIOB_PIN_BACKLIGHT = 6,

	GPIOB_PIN_ST7565_A0 = 9,
	GPIOB_PIN_ST7565_RES = 11, // Shared with SWD!

	GPIOB_PIN_SWD_IO = 11, // Shared with ST7565!
	GPIOB_PIN_SWD_CLK = 14,

	GPIOB_PIN_BK1080 = 15,
};

enum GPIOC_PINS {
	GPIOC_PIN_BK48X9_SCN = 0,
	GPIOC_PIN_BK48X9_SCL = 1,
	GPIOC_PIN_BK48X9_SDA = 2,

	GPIOC_PIN_AUX_LED = 3, // Original flashlight position, modified to LED.

	GPIOC_PIN_AUDIO_PATH = 4,

	GPIOC_PIN_PTT = 5,
};

// K6 receiver choice remains selectable at build time.
#define BOARD_HAS_SI4732 UVK6_ENABLE_SI4732
#define BOARD_HAS_BK1080 UVK6_ENABLE_BK1080
#define BOARD_LCD_WIDTH 128u
#define BOARD_LCD_HEIGHT 64u
#define BOARD_LCD_COLUMN_OFFSET 4u
#define BOARD_LCD_SPI_SPR 2u
#define BOARD_LCD_RESET_SEQUENCE 1
#define BOARD_LCD_SOFT_RESET_MS 5u
#define BOARD_LCD_POWER_SETTLE_MS 10u
#define BOARD_LCD_CLEAR_COLUMN 0u
#define BOARD_LCD_CLEAR_WIDTH 132u
#define BOARD_BACKLIGHT_RGB 0
// Fixed DP32 peripheral-mux selectors for the backlight signal on PB6.
#define UVK6_BACKLIGHT_MUX_MASK PORTCON_PORTB_SEL0_B6_MASK
#define UVK6_BACKLIGHT_MUX_PWM PORTCON_PORTB_SEL0_B6_BITS_PWMP0_CH0
// Hardware SPI0 LCD pins (chip select is the SPI peripheral's NSS, not GPIO).
#define UVK6_LCD_CS_PIN 7u // PB7
#define UVK6_LCD_SCK_PIN 8u // PB8
#define UVK6_LCD_MOSI_PIN 10u // PB10
#define UVK6_LINE_BK_CSN DP32_GPIO_LINE(C, GPIOC_PIN_BK48X9_SCN)
#define UVK6_LINE_BK_SCL DP32_GPIO_LINE(C, GPIOC_PIN_BK48X9_SCL)
#define UVK6_LINE_BK_SDA DP32_GPIO_LINE(C, GPIOC_PIN_BK48X9_SDA)
#define UVK6_LINE_LCD_DC DP32_GPIO_LINE(B, GPIOB_PIN_ST7565_A0)
#define UVK6_LINE_LCD_RES DP32_GPIO_LINE(B, GPIOB_PIN_ST7565_RES)
#define UVK6_LINE_BK1080_ENABLE DP32_GPIO_LINE(B, GPIOB_PIN_BK1080)
#define UVK6_LINE_AUDIO DP32_GPIO_LINE(C, GPIOC_PIN_AUDIO_PATH)
#define UVK6_LINE_PTT DP32_GPIO_LINE(C, GPIOC_PIN_PTT)
#define UVK6_LINE_KEY_OUT0 DP32_GPIO_LINE(A, GPIOA_PIN_KEYBOARD_4)
#define UVK6_LINE_KEY_OUT1 DP32_GPIO_LINE(A, GPIOA_PIN_KEYBOARD_5)
#define UVK6_LINE_KEY_OUT2 DP32_GPIO_LINE(A, GPIOA_PIN_KEYBOARD_6)
#define UVK6_LINE_KEY_OUT3 DP32_GPIO_LINE(A, GPIOA_PIN_KEYBOARD_7)
#define UVK6_LINE_KEY_IN0 DP32_GPIO_LINE(A, GPIOA_PIN_KEYBOARD_0)
#define UVK6_LINE_KEY_IN1 DP32_GPIO_LINE(A, GPIOA_PIN_KEYBOARD_1)
#define UVK6_LINE_KEY_IN2 DP32_GPIO_LINE(A, GPIOA_PIN_KEYBOARD_2)
#define UVK6_LINE_KEY_IN3 DP32_GPIO_LINE(A, GPIOA_PIN_KEYBOARD_3)
#endif
