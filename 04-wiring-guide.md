# Breadboard Setup Guide

Wire the ESP32-S3 and CC1101 on a breadboard. This is the full setup
for RF analysis and control.

## What You Need

- ESP32-S3 N16R8 dev board
- CC1101 RF module with SMA antenna
- Breadboard (full size recommended)
- Jumper wires: 2 red, 2 black, 5 assorted (yellow, blue, green)
- USB-C data cable (for programming)

## ESP32-S3 Pin Reference

![ESP32-S3 Pinout](assets/esp32-s3-pinout-1.jpg)

## CC1101 Pinout

![CC1101 Pinout](assets/cc1101-pinout.jpg)

8 pins in a 2x4 layout. Pin 1 is bottom left with antenna oriented up.
Verify pin names against the silkscreen on your specific module.

## Wiring Diagram

```mermaid
flowchart LR
    subgraph MCU ["ESP32-S3"]
        direction TB
        ESP_3V3["3V3"]
        ESP_GND["GND"]
        ESP_G12["GPIO12"]
        ESP_G13["GPIO13"]
        ESP_G11["GPIO11"]
        ESP_G10["GPIO10"]
        ESP_G4["GPIO4"]
    end

    subgraph Radio ["CC1101"]
        direction TB
        CC_VCC["VCC"]
        CC_GND["GND"]
        CC_SCK["SCK"]
        CC_MISO["MISO"]
        CC_MOSI["MOSI"]
        CC_CSN["CSN"]
        CC_GDO0["GDO0"]
    end

    ESP_3V3 ---|"red"| CC_VCC
    ESP_GND ---|"black"| CC_GND
    ESP_G12 -->|"yellow"| CC_SCK
    CC_MISO -->|"blue"| ESP_G13
    ESP_G11 -->|"green"| CC_MOSI
    ESP_G10 -->|"green"| CC_CSN
    ESP_G4 ---|"green"| CC_GDO0

    linkStyle 0 stroke:#d32f2f,stroke-width:3px
    linkStyle 1 stroke:#212121,stroke-width:3px
    linkStyle 2 stroke:#fbc02d,stroke-width:3px
    linkStyle 3 stroke:#1976d2,stroke-width:3px
    linkStyle 4 stroke:#388e3c,stroke-width:3px
    linkStyle 5 stroke:#388e3c,stroke-width:3px
    linkStyle 6 stroke:#388e3c,stroke-width:3px
```

## Step-by-Step Wiring

| Step | Wire Color | ESP32-S3 Pin | CC1101 Pin | Notes |
|------|-----------|-------------|------------|-------|
| 1 | Red | 3V3 | VCC | 3.3V ONLY. Never 5V/VBUS. |
| 2 | Black | GND | GND | Common ground |
| 3 | Yellow | GPIO12 | SCK | SPI clock |
| 4 | Blue | GPIO13 | MISO | SPI data (CC1101 → ESP32) |
| 5 | Green | GPIO11 | MOSI | SPI data (ESP32 → CC1101) |
| 6 | Green | GPIO10 | CSN | Chip select |
| 7 | Green | GPIO4 | GDO0 | Interrupt / data line |

GDO2 is left unconnected (optional TX-complete signal, not needed for
basic receive/transmit).

## Pre-Flight Checklist

- [ ] CC1101 VCC is on 3V3, not 5V/VBUS
- [ ] MISO goes to MISO (GPIO13), MOSI goes to MOSI (GPIO11) — not swapped
- [ ] GND is shared between ESP32 and CC1101
- [ ] USB-C cable is a data cable (not charge-only)
- [ ] Plugged into the COM port (not the native USB port)
- [ ] Antenna is attached to the CC1101 before powering on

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

| GPIO | Reason |
|------|--------|
| 0, 3, 45, 46 | Boot strapping |
| 19, 20 | USB D-/D+ |
| 26-37 | Flash/PSRAM (permanently consumed) |
| 43, 44 | UART0 (COM port serial) |
