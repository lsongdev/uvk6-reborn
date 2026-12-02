#include "hal/board.h"
#include "hal/gpio.h"
#include "hal/system.h"
#include "hal/systick.h"
#include "hal/crc.h"
#include "hal/uart.h"
#include "drivers/py32f071/usb.h"
#include "hal/i2c.h"
#include "boards/uvk1/pins.h"
#include "drivers/py32f071/adc.h"

static void output(uint8_t port, uint8_t pin, bool high) {
  // Load the latch before enabling the output to avoid select/audio glitches.
  PY32_Port(port)->BSRR = 1u << (pin + (high ? 0u : 16u));
  PY32_PinMode(port, pin, PY32_OUTPUT, PY32_PULL_NONE);
}

static void output_line(GpioLine line, bool high) {
  const Py32GpioLine *pin = &GPIO_LINES[line];
  output(pin->port, pin->pin, high);
}
static void input_line(GpioLine line) {
  const Py32GpioLine *pin = &GPIO_LINES[line];
  PY32_PinMode(pin->port, pin->pin, PY32_INPUT, PY32_PULL_UP);
}

void BOARD_Init(void) {
  SYS_ConfigureClocks();
  SYS_ConfigureSysCon();
  output(PY32_PORT_F, UVK1_BACKLIGHT, false);
  output(PY32_PORT_A, UVK1_FLASH_CS, true);
  output_line(GPIO_AUDIO_PATH, false); // Speaker muted.
  output_line(GPIO_ST7565_A0, true);
  output_line(GPIO_ST7565_CS, true);
  output_line(GPIO_BK48X9_SCL, true);
  output_line(GPIO_BK48X9_SDA, true);
  output_line(GPIO_BK48X9_SCN, true);
  output(PY32_PORT_C, UVK1_FLASHLIGHT, false);
  for (GpioLine line = GPIO_KEY_OUT0; line <= GPIO_KEY_OUT3; ++line)
    output_line(line, true);
  for (GpioLine line = GPIO_KEY_IN0; line <= GPIO_KEY_IN3; ++line)
    input_line(line);
  input_line(GPIO_PTT);
  PY32_PinMode(PY32_PORT_B, UVK1_ADC_BATTERY_PIN, PY32_ANALOG, PY32_PULL_NONE);
  PY32_PinMode(PY32_PORT_B, UVK1_ADC_AUX_PIN, PY32_ANALOG, PY32_PULL_NONE);
  // LCD SPI1 and flash SPI2. Keep SWD and USB pins untouched.
  PY32_PinAlternate(PY32_PORT_A, UVK1_LCD_SCK, UVK1_LCD_SCK_AF, PY32_PULL_UP);
  PY32_PinAlternate(PY32_PORT_A, UVK1_LCD_MOSI, UVK1_LCD_MOSI_AF, PY32_PULL_UP);
  PY32_PinAlternate(PY32_PORT_A, UVK1_NOR_SCK_PIN, UVK1_NOR_SCK_AF, PY32_PULL_UP);
  PY32_PinAlternate(PY32_PORT_A, UVK1_NOR_MOSI_PIN, UVK1_NOR_MOSI_AF, PY32_PULL_UP);
  PY32_PinAlternate(PY32_PORT_A, UVK1_NOR_MISO_PIN, UVK1_NOR_MISO_AF, PY32_PULL_UP);
  PY32_PinAlternate(PY32_PORT_A, UVK1_KPLUG_TX_PIN, UVK1_KPLUG_AF, PY32_PULL_UP);
  PY32_PinAlternate(PY32_PORT_A, UVK1_KPLUG_RX_PIN, UVK1_KPLUG_AF, PY32_PULL_UP);
  TIMER0_InitAsUptimeCounter(); // Start delays before I2C initialization.
  TIMER1_InitForDelay();
  PY32_ADC_Init();
  CRC_Init();
  UART_Init();
  USB_Init();
  I2C_Init();
}

void BOARD_ADC_GetBatteryInfo(uint16_t *voltage, uint16_t *current) {
  *voltage = PY32_ADC_Read(UVK1_ADC_BATTERY_CHANNEL);
  *current = 0; // Reference K1 firmware exposes no charging-current measurement.
}


// Reference FM_Start selects the VHF LNA and stops dual watch (5fedc09).
bool BOARD_BroadcastUsesBkVhfPath(void) { return true; }


bool BOARD_HasHorizontalArrows(void) { return true; }

// The K-plug UART and the USB-C port carry the same PC link.
const SerialPort *const BOARD_SERIAL_PORTS[] = {&UART_PORT, &USB_PORT};
const uint8_t BOARD_SERIAL_PORT_COUNT = 2;
