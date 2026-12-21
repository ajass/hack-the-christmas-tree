# Breadboard Setup Guide

Wire the ESP32-S3 and CC1101 on a breadboard. This is the full setup
for RF analysis and control. All connections are on the left header
(J1) of the ESP32-S3.

## What You Need

- ESP32-S3 N16R8 dev board
- CC1101 RF module with SMA antenna
- Breadboard (full size recommended)
- Female-to-male Dupont jumper wires (7 minimum)
  - 1 red, 1 black, 1 yellow, 1 blue, 3 green
- USB-C data cable (for programming)

## ESP32-S3 Pin Reference

![ESP32-S3 Pinout](assets/esp32-s3-pinout-1.jpg)

## CC1101 Pinout

![CC1101 Pinout](assets/cc1101-pinout.jpg)

8 pins in a 2x4 layout. Pin 1 is bottom left with antenna oriented up.
Verify pin names against the silkscreen on your specific module.

## Left Header (J1) Pin Layout

Antenna up, USB-C ports down. This is the only side you need.

```
 J1
──────────────────
 1   3V3          ← CC1101 power
 2   3V3
 3   RST
 4   GPIO4        ← CC1101 GDO0
 5   GPIO5
 6   GPIO6
 7   GPIO7
 8   GPIO15
 9   GPIO16
10   GPIO17
11   GPIO18
12   GPIO8
13   GPIO3        (strapping — avoid)
14   GPIO46       (strapping — avoid)
15   GPIO9
16   GPIO10       ← CC1101 CS
17   GPIO11       ← CC1101 MOSI
18   GPIO12       ← CC1101 SCK
19   GPIO13       ← CC1101 MISO
20   GPIO14
21   5V           ← DO NOT USE (will kill CC1101)
22   GND          ← CC1101 ground
```

Pin numbering from the official Espressif ESP32-S3 DevKitC-1 schematic.
Generic boards may differ — verify against your board's silkscreen.

## Wiring Diagram

```mermaid
flowchart LR
    subgraph MCU ["ESP32-S3 (J1 — left side)"]
        direction TB
        ESP_3V3["J1-1: 3V3"]
        ESP_GND["J1-22: GND"]
        ESP_G4["J1-4: GPIO4"]
        ESP_G10["J1-16: GPIO10"]
        ESP_G11["J1-17: GPIO11"]
        ESP_G12["J1-18: GPIO12"]
        ESP_G13["J1-19: GPIO13"]
    end

    subgraph Radio ["CC1101"]
        direction TB
        CC_VCC["VCC"]
        CC_GND["GND"]
        CC_GDO0["GDO0"]
        CC_CSN["CSN"]
        CC_MOSI["MOSI"]
        CC_SCK["SCK"]
        CC_MISO["MISO"]
    end

    ESP_3V3 ---|"red"| CC_VCC
    ESP_GND ---|"black"| CC_GND
    ESP_G4 ---|"green"| CC_GDO0
    ESP_G10 -->|"green"| CC_CSN
    ESP_G11 -->|"green"| CC_MOSI
    ESP_G12 -->|"yellow"| CC_SCK
    CC_MISO -->|"blue"| ESP_G13

    linkStyle 0 stroke:#d32f2f,stroke-width:3px
    linkStyle 1 stroke:#212121,stroke-width:3px
    linkStyle 2 stroke:#388e3c,stroke-width:3px
    linkStyle 3 stroke:#388e3c,stroke-width:3px
    linkStyle 4 stroke:#388e3c,stroke-width:3px
    linkStyle 5 stroke:#fbc02d,stroke-width:3px
    linkStyle 6 stroke:#1976d2,stroke-width:3px
```

Arrow direction shows signal flow. SCK, MOSI, and CSN flow ESP32 to
CC1101. MISO flows CC1101 to ESP32. GDO0 is bidirectional (interrupt
and data). VCC and GND are power.

## Step-by-Step Wiring

| Step | Wire Color | J1 Pin | ESP32-S3 | CC1101 | Notes |
|------|-----------|--------|----------|--------|-------|
| 1 | Red | J1-1 | 3V3 | VCC | 3.3V ONLY. Never pin 21 (5V). |
| 2 | Black | J1-22 | GND | GND | Common ground |
| 3 | Yellow | J1-18 | GPIO12 | SCK | SPI clock (ESP32 → CC1101) |
| 4 | Blue | J1-19 | GPIO13 | MISO | SPI data (CC1101 → ESP32) |
| 5 | Green | J1-17 | GPIO11 | MOSI | SPI data (ESP32 → CC1101) |
| 6 | Green | J1-16 | GPIO10 | CSN | Chip select (ESP32 → CC1101) |
| 7 | Green | J1-4 | GPIO4 | GDO0 | Interrupt / data line |

GDO2 is left unconnected (optional TX-complete signal, not needed for
basic receive/transmit).

## Pre-Flight Checklist

- [ ] CC1101 VCC is on J1-1 (3V3), NOT J1-21 (5V) — 5V will destroy the CC1101
- [ ] MISO to MISO (J1-19/GPIO13), MOSI to MOSI (J1-17/GPIO11) — not swapped
- [ ] SCK to SCK (J1-18/GPIO12), CSN to CSN (J1-16/GPIO10) — not swapped
- [ ] GND is shared (J1-22 to CC1101 GND)
- [ ] Antenna is screwed onto the CC1101 before powering on
- [ ] USB-C cable is a data cable (not charge-only)
- [ ] Plugged into the COM port (not the native USB port)
- [ ] ESP32 board silkscreen matches the J1 layout above

## S3 vs WROOM-32 SPI Pins

If migrating code from the old ESP32, the SPI pins are different:

| Function | WROOM-32 | ESP32-S3 |
|----------|----------|----------|
| SCK | GPIO18 | GPIO12 |
| MISO | GPIO19 | GPIO13 |
| MOSI | GPIO23 | GPIO11 |
| CS/SS | GPIO5 | GPIO10 |
| GDO0 | GPIO2 | GPIO4 |

## Pins to Avoid on N16R8

| GPIO | J1/J3 | Reason |
|------|-------|--------|
| 0 | J3-14 | Boot strapping (LOW = download mode) |
| 3 | J1-13 | Boot strapping (JTAG eFuse control) |
| 19 | J3-20 | USB D- (native USB port) |
| 20 | J3-19 | USB D+ (native USB port) |
| 26-32 | — | Internal flash/PSRAM (not broken out on WROOM) |
| 33-34 | — | Not broken out on WROOM module |
| 35-37 | J3-13/12/11 | Octal PSRAM (R8 modules — not available) |
| 43 | J3-2 | UART0 TX (COM port serial) |
| 44 | J3-3 | UART0 RX (COM port serial) |
| 45 | J3-15 | Boot strapping (VDD_SPI voltage) |
| 46 | J1-14 | Boot strapping (ROM message printing) |
