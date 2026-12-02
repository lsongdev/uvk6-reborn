#ifndef HAL_DISPLAY_CONFIG_H
#define HAL_DISPLAY_CONFIG_H
// Board builds inject src/boards/<board>/config.h. Isolated host tests
// retain the old 128x64 defaults without requiring hardware-specific headers.
#ifndef BOARD_LCD_WIDTH
#define BOARD_LCD_WIDTH 128u
#endif
#ifndef BOARD_LCD_HEIGHT
#define BOARD_LCD_HEIGHT 64u
#endif
#ifndef BOARD_LCD_COLUMN_OFFSET
#define BOARD_LCD_COLUMN_OFFSET 4u
#endif
#ifndef BOARD_LCD_RESET_SEQUENCE
#define BOARD_LCD_RESET_SEQUENCE 1
#endif
#ifndef BOARD_LCD_SOFT_RESET_MS
#define BOARD_LCD_SOFT_RESET_MS 5u
#endif
#ifndef BOARD_LCD_POWER_SETTLE_MS
#define BOARD_LCD_POWER_SETTLE_MS 10u
#endif
#ifndef BOARD_LCD_CLEAR_COLUMN
#define BOARD_LCD_CLEAR_COLUMN 0u
#endif
#ifndef BOARD_LCD_CLEAR_WIDTH
#define BOARD_LCD_CLEAR_WIDTH 132u
#endif
#ifndef BOARD_LCD_SPI_PRESCALER
#define BOARD_LCD_SPI_PRESCALER 5u
#endif
#ifndef BOARD_LCD_SPI_SPR
#define BOARD_LCD_SPI_SPR 2u
#endif
#if BOARD_LCD_WIDTH != 128u || BOARD_LCD_HEIGHT != 64u
#error "ST7565 framebuffer currently supports 128x64 only"
#endif
#if BOARD_LCD_COLUMN_OFFSET > 4u || BOARD_LCD_CLEAR_WIDTH > 132u
#error "Invalid ST7565 page geometry"
#endif
#endif
