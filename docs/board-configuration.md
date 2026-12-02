# Board hardware configuration

The board selector is `make BOARD=uvk6` or `make BOARD=uvk1`. Each board owns
`src/boards/<board>/config.h`: physical GPIO routing, radio chip availability,
display geometry and timing. `pins.h` remains a compatibility include,
not another independent source of truth.

The Makefile injects the selected `config.h` at compile time. Shared drivers
never need to hard-code model-specific GPIOs; board `gpio.c` translates
logical `GPIO_BK48X9_*`, `GPIO_ST7565_*` etc. to physical pins. A board's
`board.c` still controls initialization *behavior*: peripheral clock gating,
AF electrical modes, safe power sequencing, calibration and RF path selection.
Those are not generic GPIO data.

| Profile | RF interface | Auxiliary I2C | LCD |
| --- | --- | --- | --- |
| UV-K6 | BK4819 PC0/PC1/PC2 | PA10/PA11, keypad shared | ST7565 SPI0; legacy / SPI divisor setting |
| UV-K1 | BK4829 PF9/PB8/PB9 | PF5/PF6 | ST7565 SPI1 /64, A0 PA6 |
| UV-K10 Pro | BK4829 PF9/PF5/PF6 | PB8/PB9, BK1080/SI4732 candidates | ST7565 SPI1 /16, A0 PF2, RGB backlight |

K10 Pro is still an *unbuildable mapping reference*: no `board.mk`,
no application flash target, no PA control, no external NOR write support.
Its `BOARD_HAS_BK1080` and `BOARD_HAS_SI4732` remain disabled until actual
hardware population is checked. Its RGB PWM electrical control and PB7
power switch handling have **not** been implemented. Nothing here validates
a K10 image or enables writing a device.

The previously supported K6 variants retain the `ENABLE_SI4732` switch;
`ENABLE_BK1080` defaults to its complement. K1 retains only BK1080.
The two receiver booleans are independent. For a board verified to contain
both chips, the receive layer can report both capabilities, with SI4732 and
BK1080 mutually exclusive as simultaneous *active audio* sources. The default
FM preset prefers SI4732 when both are available; selecting BK1080 explicitly
from the UI is a separate feature, not supplied by pin configuration alone.
Real K10 Pro power sequencing, RF path, audio mux and populated devices are
not verified.

The SI4732 reset now has its own logical `GPIO_SI4732_RESET` signal. Legacy
K6 modifications map it to the same physical PB15 output as the earlier
BK1080 enable signal, preserving that build's electrical behavior. K10's
unverified reset path remains unmapped, rather than driving a guessed pin.

The ST7565 driver uses per-board column offset, SPI divider, reset timing
and clear geometry. K6/K1 values preserve the previous behavior; K10 values
come from [reference instruction replay](https://github.com/guanzi008/uv-k10pro-firmware/blob/main/docs/display.md).

Testing: `sh tests/run.sh`, the GitHub ARM build matrix and
`python3 tests/uvk10pro-pinmap-regression.py`. Passing builds and mock
tests do not establish K10 real-hardware compatibility.
