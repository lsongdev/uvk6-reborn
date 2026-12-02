#!/usr/bin/env python3
"""Source-level guard for K10 RF wiring while its BSP is incomplete.

No access to hardware. Tests mapping facts and that K1 keeps its own pins.
"""
from pathlib import Path
import re

root = Path(__file__).resolve().parent.parent
read = lambda path: (root / path).read_text()

k1 = read("src/boards/uvk1/gpio.c")
k1board = read("src/boards/uvk1/board.c")
k6backlight = read("src/boards/uvk6/backlight.c")
k1pins = read("src/boards/uvk1/config.h")
k6pins = read("src/boards/uvk6/config.h")
k10 = read("src/boards/uvk10pro/gpio.c")
k10pins = read("src/boards/uvk10pro/config.h")
k1i2c = read("src/boards/uvk1/i2c-pins.c")
k10i2c = read("src/boards/uvk10pro/i2c-pins.c")
common = read("src/drivers/py32f071/i2c.c")

def expect_line(source, symbol, line):
    pattern = r"\[" + re.escape(symbol) + r"\]\s*=\s*" + re.escape(line)
    assert re.search(pattern, source), (symbol, line)

for key, expected in {
    "GPIO_BK48X9_SCN": "UVK1_LINE_BK_CSN",
    "GPIO_BK48X9_SCL": "UVK1_LINE_BK_SCL",
    "GPIO_BK48X9_SDA": "UVK1_LINE_BK_SDA",
}.items():
    expect_line(k1, key, expected)

for key, expected in {
    "GPIO_BK48X9_SCN": "UVK10PRO_LINE_BK_CSN",
    "GPIO_BK48X9_SCL": "UVK10PRO_LINE_BK_SCL",
    "GPIO_BK48X9_SDA": "UVK10PRO_LINE_BK_SDA",
    "GPIO_PTT": "UVK10PRO_LINE_PTT",
}.items():
    expect_line(k10, key, expected)

for macro, number in {
    "UVK10PRO_BK_CSN": 9,
    "UVK10PRO_BK_SCL": 5,
    "UVK10PRO_BK_SDA": 6,
    "UVK10PRO_I2C_SCL": 8,
    "UVK10PRO_I2C_SDA": 9,
}.items():
    assert re.search(r"#define\s+" + macro + r"\s+" + str(number) + r"u\b", k10pins)
assert "UVK10PRO_I2C_PORT PY32_PORT_B" in k10pins
assert "PY32_PORT_F, UVK1_I2C_SCL, UVK1_I2C_SDA" in k1i2c
assert "UVK10PRO_I2C_PORT, UVK10PRO_I2C_SCL, UVK10PRO_I2C_SDA" in k10i2c
assert "BOARD_I2C_PINS.port" in common and "scl_shift" in common
assert "GPIOF->" not in common and "UVK1_I2C" not in common

# K10 board is deliberately NOT selectable until boot/storage and power
# handling are safe; no inherited K1 TX/storage/flash implementation.
assert not (root / "src/boards/uvk10pro/board.mk").exists()
for name in ("GPIO_KEY_OUT0", "GPIO_KEY_OUT1", "GPIO_KEY_OUT2", "GPIO_KEY_OUT3",
             "GPIO_KEY_IN0", "GPIO_KEY_IN1", "GPIO_KEY_IN2", "GPIO_KEY_IN3",
             "GPIO_AUDIO_PATH", "GPIO_BK1080"):
    expect_line(k10, name, "PY32_GPIO_NONE")

# The GPIO tables no longer own the physical values; each board config does.
for symbol,number in {"UVK1_BK_CSN":9,"UVK1_BK_SCL":8,"UVK1_BK_SDA":9}.items():
    assert f"#define {symbol} {number}u" in k1pins
assert "UVK6_LINE_BK_SCL" in k6pins and "GPIOC_PIN_BK48X9_SCL" in k6pins
assert "#define BOARD_LCD_SPI_PRESCALER 3u" in k10pins
assert "#define BOARD_LCD_SOFT_RESET_MS 120u" in k10pins
assert "#define BOARD_BACKLIGHT_RGB 1" in k10pins
assert "UVK10PRO_LINE_LCD_DC" in k10pins
for pin in ("UVK1_NOR_SCK_PIN", "UVK1_NOR_MOSI_PIN", "UVK1_NOR_MISO_PIN",
            "UVK1_KPLUG_TX_PIN", "UVK1_KPLUG_RX_PIN"):
    assert pin in k1pins and pin in k1board
for item in ("UVK6_BACKLIGHT_MUX_MASK", "UVK6_BACKLIGHT_MUX_PWM"):
    assert item in k6pins and item in k6backlight

print("K10 Pro RF pin map and K1 isolation: OK")
