# Hardware Specifications

## ESP32-S3 N16R8 Development Board

### Pinout Diagrams

![ESP32-S3 Pinout (color-coded)](assets/esp32-s3-pinout-1.jpg)

![ESP32-S3 Pinout (technical)](assets/esp32-s3-pinout-2.jpg)

### Specifications
|---------------|-------|
| Chip | ESP32-S3 (Xtensa LX7 dual-core, 240 MHz) |
| Flash | 16 MB (N16) |
| PSRAM | 8 MB octal SPI (R8) |
| Wi-Fi | 2.4 GHz 802.11 b/g/n |
| Bluetooth | BLE 5.0 (no Classic) |
| USB | Native USB OTG (two USB-C ports) |
| Antenna | External (U.FL/IPEX connector) |
| COM port | USB-to-UART bridge (CP2102 or CH340) for programming and serial diagnostics |
| USB port | Native ESP32-S3 USB for HID and USB device development |

### GPIO Availability (N16R8 specific)

The N16R8 variant uses octal SPI PSRAM, which permanently consumes:

- **GPIO26-37** — flash and PSRAM data lines. These pins are NOT available.

Strapping pins (avoid for peripherals — state is sampled at boot):

- GPIO0 (must be HIGH for normal boot)
- GPIO3
- GPIO45 (selects VDD_SPI voltage)
- GPIO46

USB pins (avoid if using native USB):

- GPIO19 (USB D-)
- GPIO20 (USB D+)

UART0 (used by COM port for serial console):

- GPIO43 (U0TXD)
- GPIO44 (U0RXD)

### Safe GPIOs for Peripherals

GPIO1, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 21, 22, 23, 24, 25, 38, 39, 40, 41, 42, 47, 48

### Default Arduino SPI Pins (FSPI / SPI2)

| Function | GPIO | Notes |
|----------|------|-------|
| SCK | GPIO12 | Default, remappable via GPIO matrix |
| MOSI | GPIO11 | Default, remappable |
| MISO | GPIO13 | Default, remappable |
| SS/CS | GPIO10 | Default, remappable |

### Onboard LED

The ESP32-S3 DevKitC-1 has an addressable WS2812 RGB LED on GPIO48.
This is not a simple on/off LED — it requires a NeoPixel/WS2812 driver
library (e.g., Adafruit_NeoPixel or FastLED). For a simple status LED
in learning missions, wire an external LED + resistor to a regular GPIO.

## CC1101 RF Transceiver Module

![CC1101 Module Pinout](assets/cc1101-pinout.jpg)

![CC1101 Module (dimensions: 34mm x 19mm x 5mm)](assets/cc1101-module.jpg)

| Specification | Value |
|---------------|-------|
| Chip | Texas Instruments CC1101 |
| Frequency | Sub-GHz (module-dependent, commonly 315/433/868/915 MHz) |
| Modulation | OOK/ASK, 2-FSK, GFSK, MSK |
| Max data rate | 500 kbps |
| Output power | Up to +10 dBm (~10 mW) |
| Interface | SPI |
| Operating voltage | 3.3V ONLY |
| Pins | 12 pins: VCC/VDD, GND, SCK, MISO, MOSI, CSN, GDO0, GDO2, RF |

### CC1101 Module Pin Layout

The module has 12 pins in a 2x6 layout. Pin 1 is at the bottom
left when the antenna is oriented up (away from you). See the pinout
image above and [04-wiring-guide.md](04-wiring-guide.md) for the full
pin-to-GPIO wiring table. Pin numbering varies by manufacturer —
always verify against the markings on your specific module.

Pin order varies by manufacturer. ALWAYS check the markings on your
specific module before wiring.

### Frequency Verification

The Christmas tree remote has FCC ID 2AISHYLM-M2. The FCC filing
indicates 433.92 MHz, but this must be confirmed by measurement before
assuming it. The CC1101 module must be the correct frequency variant
for whatever the remote uses.

Confirm the CC1101 module's frequency band matches the remote:
- Check the markings on the CC1101 module's crystal oscillator
- Use the CC1101 in receive mode to scan for the remote's signal
- If no signal is detected at 433.92 MHz, try 315 MHz or other common bands

## Christmas Tree Remote

| Detail | Value |
|--------|-------|
| FCC ID | 2AISHYLM-M2 |
| Manufacturer | Silver Beauty Electronic |
| FCC Rule Part | 15.231 (periodic operation, 403-470 MHz) |
| Device Type | LED Controller |
| Indicated Frequency | 433.92 MHz (requires verification) |
| Function | Cycles through lighting presets, selectable modes |

The remote is the primary source for RF signal capture. Preserve it as
a fallback controller — the ESP32+CC1101 system is an addition, not a
replacement.

## Electronics Basics

| Item | Qty | Notes |
|------|-----|-------|
| Breadboard (full or half size) | 1 | Standard 830-point or 400-point |
| Jumper wires (M-M and M-F) | 20+ | Mixed lengths. M-F needed for CC1101 if it has male headers. |
| LEDs (assorted colors) | 5+ | Red, green, blue. 5mm or 3mm. |
| Resistors: 220 or 330 ohm | 5+ | For LEDs. |
| Resistors: 10K ohm | 2+ | For button pull-down circuits. |
| Push buttons (tactile switches) | 2+ | 4-pin momentary, breadboard-friendly. |
| USB-C cable (data, not charge-only) | 1+ | For the COM port. Must carry data. |

## Development Environment

| Tool | Purpose | Install |
|------|---------|---------|
| arduino-cli | Compile and flash firmware from command line | `pacman -S arduino-cli` |
| esptool | Low-level ESP32 flash tool (fallback) | `pacman -S esptool` |
| RadioLib | CC1101 RF library (Arduino Library Manager) | `arduino-cli lib install RadioLib` |

## Important Notes

- The CC1101 module is **3.3V only**. Do NOT connect it to 5V. The ESP32-S3
  outputs 3.3V on its GPIO pins, so they are directly compatible.
- Use the 3V3 pin to power the CC1101, never the 5V/VBUS pin.
- Some USB-C cables are charge-only and will not let you program the board.
  Test your cable before starting.
- The COM port is for programming and serial monitor. The USB port is for
  native USB development (HID, etc.). For initial firmware development, use
  the COM port.
