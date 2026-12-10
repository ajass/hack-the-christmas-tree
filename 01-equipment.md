# Equipment List

## Required

### Microcontroller

| Item | Notes |
|------|-------|
| ESP32-WROOM-32 (HiLetgo ESP32 ESP-32S) | 38-pin dev board. [Amazon link](https://www.amazon.com/dp/B0718T232Z). Must have male headers for breadboard. |

### Radio

| Item | Notes |
|------|-------|
| CC1101 RF module with SMA antenna | 433 MHz version. Confirm it supports 433.92 MHz. |
| SMA antenna (433 MHz) | Usually included with the CC1101 module. |

### The Target

| Item | Notes |
|------|-------|
| Christmas tree with RF remote | FCC ID: 2AISHYLM-M2, 433.92 MHz, Part 15.231 |
| Original RF remote | The one that came with the tree. Needed for signal capture. |

### Electronics Basics

| Item | Qty | Notes |
|------|-----|-------|
| Breadboard (full or half size) | 1 | Standard 830-point or 400-point |
| Jumper wires (M-M and M-F) | 20+ | Mixed lengths. M-F needed for CC1101 if it has male headers. |
| LEDs (assorted colors) | 5+ | Red, green, blue. 5mm or 3mm. |
| Resistors: 220 or 330 ohm | 5+ | For LEDs. |
| Resistors: 10K ohm | 2+ | For button pull-down circuits. |
| Push buttons (tactile switches) | 2+ | 4-pin momentary, breadboard-friendly. |
| USB-A to Micro-USB cable | 1 | For programming and powering the ESP32. Must carry data, not charge-only. |

### Software (Free)

| Software | Purpose |
|----------|---------|
| Arduino IDE 2.x | Write and upload code to the ESP32 |
| ESP32 Arduino board package | Adds ESP32 support to Arduino IDE |
| SmartRC-CC1101-Driver-Lib | CC1101 driver library (install via Arduino Library Manager) |
| TurboWarp Desktop | Free Scratch-compatible IDE for controlling hardware (Mission 4) |

## Optional (Nice to Have)

| Item | Notes |
|------|-------|
| Multimeter | For checking voltage and continuity. Very useful for troubleshooting. |
| Additional LEDs and resistors | For experimenting with multiple outputs. |
| OLED display (SSD1306, I2C) | Could show status without a computer. Future mission. |
| Portable USB battery pack | Power the ESP32 without a laptop connected. |
| Hook-up wire (solid core) | For neater breadboard wiring. |
| Wire stripper / needle-nose pliers | Helpful for breadboard work. |

## Where to Buy

Most of these are available from:

- Amazon (ESP32 boards, CC1101 modules, breadboard kits)
- Adafruit or SparkFun (higher quality, documentation, faster shipping)
- AliExpress / Banggood (cheapest, slower shipping)

A "ESP32 starter kit" on Amazon usually includes the ESP32, breadboard,
jumpers, LEDs, resistors, and buttons in one package. You would only need
to add the CC1101 module separately.

The specific ESP32 board used in this project:
HiLetgo ESP-WROOM-32 (ESP32 ESP-32S) — https://www.amazon.com/dp/B0718T232Z

## Important Notes

- The CC1101 module is **3.3V only**. Do NOT connect it to 5V. The ESP32
  outputs 3.3V on its GPIO pins, so they are directly compatible.
- The ESP32 has a 3.3V pin on the header — use that to power the
  CC1101, never the 5V pin.
- Some USB cables are charge-only and will not let you program the board.
  Test your cable before starting.
