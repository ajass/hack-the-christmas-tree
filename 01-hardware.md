# Hardware Specifications

## ESP32-S3 N16R8 Development Board

### Pinout Diagrams

![ESP32-S3 Pinout (color-coded)](assets/esp32-s3-pinout-1.jpg)

![ESP32-S3 Pinout (technical)](assets/esp32-s3-pinout-2.jpg)

### Specs

| What | Value |
|------|-------|
| Chip | ESP32-S3 dual-core, 240 MHz |
| Flash | 16 MB |
| PSRAM | 8 MB |
| Wi-Fi | 2.4 GHz 802.11 b/g/n |
| Bluetooth | BLE 5.0 (no Classic) |
| USB | Two USB-C ports: COM (programming) and USB (native) |
| Antenna | External U.FL/IPEX connector |

### Pins to Avoid

- GPIO26-37 — used by flash/PSRAM, not available
- GPIO0, 3, 45, 46 — strapping pins (sampled at boot)
- GPIO19, 20 — USB D-/D+ (if using native USB)
- GPIO43, 44 — UART0 (used by COM port for serial)

### Safe GPIOs for Projects

GPIO1, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 21, 22, 23, 24, 25, 38, 39, 40, 41, 42, 47, 48

### Default SPI Pins (for CC1101)

| Function | GPIO |
|----------|------|
| SCK | GPIO12 |
| MOSI | GPIO11 |
| MISO | GPIO13 |
| CS/SS | GPIO10 |

### Onboard LED

The board has a WS2812 RGB LED. On the official DevKitC-1 v1.1 it is on
GPIO38; on v1.0 and some generic boards it is on GPIO48. Check your
board's silkscreen. It needs a NeoPixel library (Adafruit_NeoPixel or
FastLED). Not used in the CC1101 wiring.

## ESP32-WROOM-32 (Production Tree Controller)

The production Christmas tree controller uses an ESP32-WROOM-32 (not the
ESP32-S3 learning board). Key differences from the learning platform:

- **Firmware**: ESPHome (not Arduino/arduino-cli)
- **RF**: CC1101 sub-GHz transceiver (same as learning platform)
- **Home Assistant integration**: ESPHome native HA API (direct, no MQTT)
- **Role**: Deployed on the actual Christmas tree; the ESP32-S3 is for
  learning/development only

The WROOM-32 uses different default SPI pins than the ESP32-S3 — see
[04-wiring-guide.md](04-wiring-guide.md) for the pin comparison table.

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
| Pins | 8 pins: VCC, GND, SCK, MISO, MOSI, CSN/SS, GDO0, GDO2 |

### CC1101 Module Pin Layout

8 pins in a 2x4 layout. Pin 1 is at the bottom left when
the antenna is oriented up (away from you). See the pinout
image and [04-wiring-guide.md](04-wiring-guide.md) for the full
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
