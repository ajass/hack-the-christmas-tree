# Wiring Guide

This is the reference for all wiring in the project. Each section introduces
one component. Wire them one at a time, adding to what you already have.

## ESP32-S3 N16R8 Pin Reference

The ESP32-S3 has a different pinout from the original ESP32. The S3 uses
a GPIO matrix, meaning most pins can be assigned to any function. The
Arduino core defines default SPI pins that we use directly.

### Pins We Use

| Silkscreen | GPIO | Used For |
|------------|------|----------|
| 3V3 | — | 3.3V power (for CC1101, NEVER 5V) |
| GND | — | Ground |
| GPIO2 | 2 | External LED (learning missions) |
| GPIO4 | 4 | CC1101 GDO0 (interrupt / data line) |
| GPIO5 | 5 | Button input |
| GPIO10 | 10 | SPI CS/SS (CC1101) |
| GPIO11 | 11 | SPI MOSI (CC1101) |
| GPIO12 | 12 | SPI SCK (CC1101) |
| GPIO13 | 13 | SPI MISO (CC1101) |
| GPIO48 | 48 | Onboard WS2812 RGB LED (status) |

### Pins to Avoid

| GPIO | Reason |
|------|--------|
| 0 | Boot strapping (must be HIGH at boot) |
| 3 | Boot strapping |
| 19 | USB D- (native USB port) |
| 20 | USB D+ (native USB port) |
| 26-37 | Flash and PSRAM (octal SPI, permanently consumed on R8) |
| 43 | UART0 TX (COM port serial console) |
| 44 | UART0 RX (COM port serial console) |
| 45 | Boot strapping (VDD_SPI voltage) |
| 46 | Boot strapping |

---

## Component 1: LED + Resistor

Used in: Learning missions (blink, button, web server)

```mermaid
flowchart LR
    subgraph MCU ["ESP32-S3"]
        direction TB
        ESP_G2["GPIO2"]
        ESP_GND["GND"]
    end

    subgraph BB ["Breadboard"]
        direction TB
        R1(["220Ω Resistor"])
        LED1{{"LED<br/>+ anode<br/>− cathode"}})
        BB_GND["GND Rail (−)"]
    end

    ESP_G2 -->|"green wire"| R1
    R1 --- LED1
    LED1 -->|"black wire"| BB_GND
    BB_GND ---|"black wire"| ESP_GND

    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 2 stroke:#212121,stroke-width:2px
    linkStyle 3 stroke:#212121,stroke-width:2px
```

| Component | Leg / Pin | Connection |
|-----------|-----------|------------|
| Jumper wire from ESP32 GPIO2 | — | To 220Ω resistor leg 1 |
| 220Ω resistor | leg 2 | To LED anode (long leg) |
| LED | cathode (short leg) | To GND |
| Jumper wire from ESP32 GND | — | To GND rail |

How it works: GPIO2 outputs 3.3V through the resistor, which limits
current so the LED does not burn out. Current flows through the LED
back to GND.

---

## Component 2: Button

Used in: Learning missions (add to existing LED circuit)

```mermaid
flowchart LR
    subgraph MCU ["ESP32-S3"]
        direction TB
        ESP_G5["GPIO5"]
        ESP_GND["GND"]
    end

    subgraph BB ["Breadboard"]
        direction TB
        BTN1{{"Tactile Button<br/>(straddles center gap)"}})
        BB_GND["GND Rail (−)"]
    end

    ESP_G5 -->|"green wire"| BTN1
    BTN1 -->|"black wire"| BB_GND
    BB_GND ---|"black wire"| ESP_GND

    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 1 stroke:#212121,stroke-width:2px
    linkStyle 2 stroke:#212121,stroke-width:2px
```

| Component | Pin | Connection |
|-----------|-----|------------|
| Jumper wire from ESP32 GPIO5 | — | To button (top half) |
| Button | opposite side | To GND rail |
| Jumper wire from ESP32 GND | — | To GND rail |

The button straddles the breadboard center gap. Pressing it bridges
GPIO5 to GND. With INPUT_PULLUP: not pressed = HIGH, pressed = LOW.
No external pull-down resistor needed.

---

## Component 3: CC1101 RF Module

Used in: RF analysis and production firmware

```mermaid
flowchart LR
    subgraph MCU ["ESP32-S3"]
        direction TB
        ESP_3V3["3V3"]
        ESP_GND["GND"]
        ESP_G12["GPIO12 (SCK)"]
        ESP_G13["GPIO13 (MISO)"]
        ESP_G11["GPIO11 (MOSI)"]
        ESP_G10["GPIO10 (CS)"]
        ESP_G4["GPIO4 (GDO0)"]
    end

    subgraph Radio ["CC1101 RF Module"]
        direction TB
        CC_VCC["VCC (3.3V ONLY!)"]
        CC_GND["GND"]
        CC_SCK["SCK"]
        CC_MISO["MISO"]
        CC_MOSI["MOSI"]
        CC_CSN["CSN"]
        CC_GDO0["GDO0"]
    end

    ESP_3V3 ---|"red · 3.3V"| CC_VCC
    ESP_GND ---|"black · GND"| CC_GND
    ESP_G12 -->|"yellow · SCK"| CC_SCK
    CC_MISO -->|"blue · MISO"| ESP_G13
    ESP_G11 -->|"green · MOSI"| CC_MOSI
    ESP_G10 -->|"green · CSN"| CC_CSN
    ESP_G4 ---|"green · GDO0"| CC_GDO0

    linkStyle 0 stroke:#d32f2f,stroke-width:2px
    linkStyle 1 stroke:#212121,stroke-width:2px
    linkStyle 2 stroke:#fbc02d,stroke-width:2px
    linkStyle 3 stroke:#1976d2,stroke-width:2px
    linkStyle 4 stroke:#388e3c,stroke-width:2px
    linkStyle 5 stroke:#388e3c,stroke-width:2px
    linkStyle 6 stroke:#388e3c,stroke-width:2px
```

| CC1101 Pin | ESP32-S3 GPIO | Function | Wire Color |
|------------|---------------|----------|-----------|
| VCC | 3V3 | Power (3.3V ONLY) | Red |
| GND | GND | Ground | Black |
| SCK | GPIO12 | SPI clock | Yellow |
| MISO | GPIO13 | SPI data in (ESP32 reads) | Blue |
| MOSI | GPIO11 | SPI data out (ESP32 writes) | Green |
| CSN/SS | GPIO10 | Chip select | Green |
| GDO0 | GPIO4 | Interrupt / data line | Green |

### CC1101 Module Pin Layout

Most CC1101 modules with SMA antenna have 8 pins in a 2x4 layout:

```
    ┌─────────────────────┐
    │   ─  SMA antenna    │
    │   │                 │
    │   │  CC1101 chip    │
    │   │                 │
    └───┴─────────────────┘
    VCC  GND  MISO  MOSI
    SCK  CSN  GDO0  GDO2
```

Pin order varies by manufacturer. ALWAYS check the markings on your
specific module before wiring.

### Key Difference from Original ESP32

The ESP32-S3 uses different default SPI pins than the original ESP32-WROOM-32:

| Function | ESP32-WROOM-32 | ESP32-S3 |
|----------|----------------|----------|
| SCK | GPIO18 | GPIO12 |
| MISO | GPIO19 | GPIO13 |
| MOSI | GPIO23 | GPIO11 |
| CS/SS | GPIO5 | GPIO10 |
| GDO0 | GPIO2 | GPIO4 |

If you are migrating code from the old ESP32, update all SPI pin references.

---

## Full System (Production Firmware)

By the production firmware, everything is connected at once:

| Component | ESP32-S3 GPIO | Function |
|-----------|---------------|----------|
| CC1101 SCK | GPIO12 | SPI clock |
| CC1101 MISO | GPIO13 | SPI data in |
| CC1101 MOSI | GPIO11 | SPI data out |
| CC1101 CSN | GPIO10 | Chip select |
| CC1101 GDO0 | GPIO4 | Interrupt / data |
| CC1101 VCC | 3V3 | Power |
| CC1101 GND | GND | Ground |
| Status LED | GPIO48 | Onboard RGB (WS2812) |
| Button (optional) | GPIO5 | Physical control |

---

## Common Wiring Mistakes

1. **5V to CC1101** — will damage or destroy the module. Always use 3V3.
   The ESP32-S3 has both 3V3 and 5V/VBUS pins. Double-check which one you
   connected to.
2. **MISO and MOSI swapped** — MISO goes to MISO (GPIO13), MOSI goes to
   MOSI (GPIO11). The names are from the perspective of the device.
3. **Using GPIO26-37** — these are consumed by PSRAM on the N16R8. Using
   them will cause crashes or flash/PSRAM corruption.
4. **LED backwards** — the longer leg is positive (anode), the shorter
   leg is negative (cathode). If it does not light, flip it.
5. **Charge-only USB-C cable** — if you cannot upload code, try a
   different cable. Many USB-C cables only carry power, not data.
6. **Wrong USB-C port** — use the COM port for programming. The USB
   port is for native USB development and will not work with the
   USB-to-UART flasher.
