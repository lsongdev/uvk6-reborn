#ifndef UVK1_CONFIG_H
#define UVK1_CONFIG_H
// UV-K1 board hardware profile. Source: armel/uv-k1-k5v3-firmware-custom 5fedc09.
// SWD PA13/PA14 stay untouched. Physical pins and display parameters live here.
#define UVK1_BK_CSN 9u
#define UVK1_BK_SCL 8u
#define UVK1_BK_SDA 9u
#define UVK1_LINE_BK_CSN PY32_GPIO_LINE(F, UVK1_BK_CSN)
#define UVK1_LINE_BK_SCL PY32_GPIO_LINE(B, UVK1_BK_SCL)
#define UVK1_LINE_BK_SDA PY32_GPIO_LINE(B, UVK1_BK_SDA)
#define UVK1_I2C_PORT PY32_PORT_F
#define UVK1_I2C_SCL 5u
#define UVK1_I2C_SDA 6u
#define BOARD_HAS_BK1080 1
#define BOARD_HAS_SI4732 0
#define UVK1_LINE_LCD_CS PY32_GPIO_LINE(B, 2)
#define UVK1_LINE_LCD_DC PY32_GPIO_LINE(A, 6)
#define UVK1_LCD_SCK 5u
#define UVK1_LCD_MOSI 7u
#define UVK1_BACKLIGHT 8u
#define BOARD_LCD_WIDTH 128u
#define BOARD_LCD_HEIGHT 64u
#define BOARD_LCD_COLUMN_OFFSET 4u
#define BOARD_LCD_SPI_PRESCALER 5u // PY32 SPI1 PCLK/64
#define BOARD_LCD_RESET_SEQUENCE 1 // preserves original no-op reset delay
#define BOARD_LCD_SOFT_RESET_MS 5u
#define BOARD_LCD_POWER_SETTLE_MS 10u
#define BOARD_LCD_CLEAR_COLUMN 0u
#define BOARD_LCD_CLEAR_WIDTH 132u
#define BOARD_BACKLIGHT_RGB 0
#define UVK1_FLASH_CS 3u // PA3
// Board-specific alternate-function pins (do not scatter PA pin numbers in board.c).
#define UVK1_NOR_SCK_PIN 0u // PA0
#define UVK1_NOR_MOSI_PIN 1u // PA1
#define UVK1_NOR_MISO_PIN 2u // PA2
#define UVK1_KPLUG_TX_PIN 9u // PA9
#define UVK1_KPLUG_RX_PIN 10u // PA10
#define UVK1_FLASHLIGHT 13u // PC13
#define UVK1_LINE_AUDIO PY32_GPIO_LINE(A, 8)
#define UVK1_LINE_PTT PY32_GPIO_LINE(B, 10)
#define UVK1_LINE_KEY_OUT0 PY32_GPIO_LINE(B, 6)
#define UVK1_LINE_KEY_OUT1 PY32_GPIO_LINE(B, 5)
#define UVK1_LINE_KEY_OUT2 PY32_GPIO_LINE(B, 4)
#define UVK1_LINE_KEY_OUT3 PY32_GPIO_LINE(B, 3)
#define UVK1_LINE_KEY_IN0 PY32_GPIO_LINE(B, 15)
#define UVK1_LINE_KEY_IN1 PY32_GPIO_LINE(B, 14)
#define UVK1_LINE_KEY_IN2 PY32_GPIO_LINE(B, 13)
#define UVK1_LINE_KEY_IN3 PY32_GPIO_LINE(B, 12)
#define UVK1_ADC_BATTERY_PIN 0u // PB0
#define UVK1_ADC_AUX_PIN 1u // PB1
#define UVK1_ADC_BATTERY_CHANNEL 8u
#define UVK1_LCD_SCK_AF 0u
#define UVK1_LCD_MOSI_AF 0u
#define UVK1_NOR_SCK_AF 8u
#define UVK1_NOR_MOSI_AF 9u
#define UVK1_NOR_MISO_AF 9u
#define UVK1_KPLUG_AF 1u
#endif
