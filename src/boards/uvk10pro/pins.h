#ifndef UVK10PRO_PINS_H
#define UVK10PRO_PINS_H
#include "drivers/py32f071/port.h"

// UV-K10 Pro: board pin candidates from original K10PRO_ENG_v8.02.16
// instruction replay and qshosfw K10-specific BSP, NOT measured on this radio.
// These are MCU GPIO pin indices, not transceiver package pin numbers.
#define UVK10PRO_BK_CSN 9u   // PF9; active-low
#define UVK10PRO_BK_SCL 5u   // PF5
#define UVK10PRO_BK_SDA 6u   // PF6; bidirectional
#define UVK10PRO_I2C_PORT PY32_PORT_B
#define UVK10PRO_I2C_SCL 8u // PB8, common to BK1080 and optional SI4732
#define UVK10PRO_I2C_SDA 9u // PB9
#define UVK10PRO_LCD_CS 2u  // PB2
#define UVK10PRO_LCD_DC 2u  // PF2; do NOT change NRST option bytes for this map

// BK1080 7-bit I2C address 0x40; SI4732 7-bit address 0x11.
// Chip presence and any reset/enable path must be identified per hardware SKU.
// Do not configure PA13/PA14 (SWD) or RF PA/TX from this partial pin map.
#endif
