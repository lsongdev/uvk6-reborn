#ifndef UVK10PRO_CONFIG_H
#define UVK10PRO_CONFIG_H
// UV-K10 Pro RESEARCH ONLY: based on K10PRO_ENG_v8.02.16 instruction replay
// and qshosfw BSP; NOT verified against this user's physical PCB.
// No board.mk exists; these constants do not authorize flashing or TX.
#define UVK10PRO_BK_CSN 9u // PF9, active low
#define UVK10PRO_BK_SCL 5u // PF5
#define UVK10PRO_BK_SDA 6u // PF6, bidirectional
#define UVK10PRO_LINE_BK_CSN PY32_GPIO_LINE(F, UVK10PRO_BK_CSN)
#define UVK10PRO_LINE_BK_SCL PY32_GPIO_LINE(F, UVK10PRO_BK_SCL)
#define UVK10PRO_LINE_BK_SDA PY32_GPIO_LINE(F, UVK10PRO_BK_SDA)
// BK1080 7-bit address 0x40; optional SI4732 0x11; shared PB8/PB9 bus.
#define UVK10PRO_I2C_PORT PY32_PORT_B
#define UVK10PRO_I2C_SCL 8u
#define UVK10PRO_I2C_SDA 9u
// No assumption about fitted chips in a particular K10 Pro variant.
#ifndef BOARD_HAS_BK1080
#define BOARD_HAS_BK1080 0
#endif
#ifndef BOARD_HAS_SI4732
#define BOARD_HAS_SI4732 0
#endif
#define UVK10PRO_LCD_CS 2u // PB2
#define UVK10PRO_LCD_DC 2u // PF2; check NRST option bytes before use
#define UVK10PRO_LINE_LCD_CS PY32_GPIO_LINE(B, UVK10PRO_LCD_CS)
#define UVK10PRO_LINE_LCD_DC PY32_GPIO_LINE(F, UVK10PRO_LCD_DC)
#define UVK10PRO_LCD_SCK 5u // PA5, AF0
#define UVK10PRO_LCD_MOSI 7u // PA7, AF0
#define BOARD_LCD_WIDTH 128u
#define BOARD_LCD_HEIGHT 64u
#define BOARD_LCD_COLUMN_OFFSET 4u
#define BOARD_LCD_SPI_PRESCALER 3u // PY32 SPI1 PCLK/16
#define BOARD_LCD_RESET_SEQUENCE 0
#define BOARD_LCD_SOFT_RESET_MS 120u
#define BOARD_LCD_POWER_SETTLE_MS 40u
#define BOARD_LCD_CLEAR_COLUMN 4u
#define BOARD_LCD_CLEAR_WIDTH 128u
#define BOARD_BACKLIGHT_RGB 1
#define UVK10PRO_BACKLIGHT_R 6u // PB6 TIM1_CH3
#define UVK10PRO_BACKLIGHT_G 15u // PA15 TIM2_CH1
#define UVK10PRO_BACKLIGHT_B 5u // PB5 TIM3_CH2
#define UVK10PRO_LINE_PTT PY32_GPIO_LINE(C, 13)
#define UVK10PRO_POWER_SENSE 7u // PB7 high when ON
// Do not configure PA13/PA14 before a safe SWD recovery path.
#endif
