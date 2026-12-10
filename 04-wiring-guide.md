# Wiring Guide

This is the reference for all wiring in the project. Each mission
introduces one new component. Wire them one at a time, adding to what
you already have on the breadboard.

## ESP32 Pin Reference (HiLetgo ESP-WROOM-32, 38-pin)

The board has two header rows of 19 pins each. The silkscreen labels
use a "G" prefix for GPIO pins (G18 = GPIO18, G23 = GPIO23, etc.).

### Pins We Use

| Silkscreen | GPIO | Used For |
|-----------|------|----------|
| 3V3 | — | 3.3V power (for CC1101, NEVER 5V) |
| GND | — | Ground |
| G2 | GPIO2 | LED (M1-3) then CC1101 GDO0 (M4+) |
| G4 | GPIO4 | Button input |
| G5 | GPIO5 | VSPI CS/SS (CC1101) |
| G18 | GPIO18 | VSPI SCK (CC1101) |
| G19 | GPIO19 | VSPI MISO (CC1101) |
| G23 | GPIO23 | VSPI MOSI (CC1101) |
| G25 | GPIO25 | LED output (M4+, moved from GPIO2) |

Note: GPIO2 does double duty. It runs the LED in Missions 1-3, then
becomes the CC1101 GDO0 interrupt line in Mission 4+. When you add
the CC1101, move the LED wire from G2 to G25.

Note: The HiLetgo board may or may not have an onboard LED on GPIO2.
Some batches have one, some don't. Wire an external LED to be safe.

---

## Component 1: LED + Resistor

Used in: Missions 1, 3, 9 (on GPIO2), Mission 4+ (on GPIO25)

![LED Wiring Diagram](assets/wiring-mission-01.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32"]
        direction TB
        ESP_G2["G2 (GPIO2)"]
        ESP_GND["GND"]
    end

    subgraph BB ["Breadboard"]
        direction TB
        R1(["220Ω Resistor<br/>leg 1: col 10 row B<br/>leg 2: col 14 row B"])
        LED1{{"LED<br/>+ anode: col 14 row C<br/>− cathode: col 15 row C"}}
        BB_GND["GND Rail (−)"]
    end

    ESP_G2 -->|"green wire<br/>→ col 10 row A"| R1
    R1 --- LED1
    LED1 -->|"black wire<br/>col 15 → GND rail"| BB_GND
    BB_GND ---|"black wire"| ESP_GND

    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 2 stroke:#212121,stroke-width:2px
    linkStyle 3 stroke:#212121,stroke-width:2px
```

| Component | Leg / Pin | Column | Row |
|-----------|-----------|--------|-----|
| Jumper wire from ESP32 G2 | — | col 10 | row A |
| 220Ω resistor | leg 1 | col 10 | row B |
| 220Ω resistor | leg 2 | col 14 | row B |
| LED | anode (+, long) | col 14 | row C |
| LED | cathode (−, short) | col 15 | row C |
| Jumper wire from ESP32 GND | — | col 15 | row A |

How it works: the GPIO pin sends electricity through the resistor,
which limits the current so the LED doesn't burn out. The electricity
flows through the LED and back to GND. Same-column holes are connected
internally, so the wire in col 10 row A connects to the resistor leg
in col 10 row B automatically.

When you move to Mission 4, move the G2 wire to G25. Everything else
stays the same.

---

## Component 2: Button

Used in: Mission 2+ (add this to your existing LED circuit)

![Button Wiring Diagram](assets/wiring-mission-02.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32"]
        direction TB
        ESP_G4["G4 (GPIO4)"]
        ESP_GND["GND"]
    end

    subgraph BB ["Breadboard"]
        direction TB
        BTN1{{"Tactile Button<br/>top pins: col 20/22 row C<br/>bottom pins: col 20/22 row F<br/>(straddles center gap)"}}
        BB_GND["GND Rail (−)"]
    end

    ESP_G4 -->|"green wire<br/>→ col 20 row A"| BTN1
    BTN1 -->|"black wire<br/>col 20 row H → GND rail"| BB_GND
    BB_GND ---|"black wire"| ESP_GND

    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 1 stroke:#212121,stroke-width:2px
    linkStyle 2 stroke:#212121,stroke-width:2px
```

| Component | Pin | Column | Row | Notes |
|-----------|-----|--------|-----|-------|
| Jumper wire from ESP32 G4 | — | col 20 | row A | top half |
| Button | top-left | col 20 | row C | top half |
| Button | top-right | col 22 | row C | internally paired with top-left |
| Button | bottom-left | col 20 | row F | bottom half |
| Button | bottom-right | col 22 | row F | internally paired with bottom-left |
| Jumper wire from ESP32 GND | — | col 20 | row H | bottom half |

The button straddles the center gap. The top pins (row C) and bottom
pins (row F) are in the same columns but separated by the gap. Pressing
the button bridges the gap, connecting G4 to GND. With INPUT_PULLUP:
not pressed = HIGH, pressed = LOW.

---

## Component 3: CC1101 RF Module

Used in: Missions 4+ (add this when you reach the radio missions)

![CC1101 Wiring Diagram](assets/wiring-cc1101.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32"]
        direction TB
        ESP_3V3["3V3"]
        ESP_GND["GND"]
        ESP_G18["G18"]
        ESP_G19["G19"]
        ESP_G23["G23"]
        ESP_G5["G5"]
        ESP_G2["G2"]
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
    ESP_G18 -->|"yellow · SCK"| CC_SCK
    CC_MISO -->|"blue · MISO"| ESP_G19
    ESP_G23 -->|"green · MOSI"| CC_MOSI
    ESP_G5 -->|"green · CSN"| CC_CSN
    ESP_G2 ---|"green · GDO0"| CC_GDO0

    linkStyle 0 stroke:#d32f2f,stroke-width:2px
    linkStyle 1 stroke:#212121,stroke-width:2px
    linkStyle 2 stroke:#fbc02d,stroke-width:2px
    linkStyle 3 stroke:#1976d2,stroke-width:2px
    linkStyle 4 stroke:#388e3c,stroke-width:2px
    linkStyle 5 stroke:#388e3c,stroke-width:2px
    linkStyle 6 stroke:#388e3c,stroke-width:2px
```

| CC1101 Pin | ESP32 Silkscreen | GPIO | Function | Wire Color |
|------------|-----------------|------|----------|-----------|
| VCC | 3V3 | — | Power (3.3V ONLY) | Red |
| GND | GND | — | Ground | Black |
| SCK | G18 | GPIO18 | SPI clock | Yellow |
| MISO | G19 | GPIO19 | SPI data in | Blue |
| MOSI | G23 | GPIO23 | SPI data out | Green |
| CSN/SS | G5 | GPIO5 | Chip select | Green |
| GDO0 | G2 | GPIO2 | Interrupt / data | Green |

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
specific module.

### When You Add the CC1101 (Mission 4)

Move the LED wire from G2 to G25. This frees GPIO2 for the CC1101's
GDO0 pin. In your code, change the LED pin from 2 to 25.

---

## Full System (Mission 8)

By Mission 8, everything is connected at once. Rather than one giant
diagram, it is the sum of all three component diagrams above:

![Full System Wiring Diagram](assets/wiring-full-system.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32"]
        direction TB
        ESP["ESP32 DevKit"]
    end

    subgraph Radio ["CC1101"]
        direction TB
        CC["CC1101 RF Module<br/>7 wires (see above)"]
    end

    subgraph BB ["Breadboard"]
        direction TB
        LED["LED + 220Ω Resistor<br/>on GPIO25"]
        BTN["Button<br/>on GPIO4"]
    end

    ESP -->|"SPI: SCK, MISO, MOSI, CSN<br/>+ VCC, GND, GDO0"| CC
    ESP -->|"GPIO25 → resistor → LED"| LED
    ESP -->|"GPIO4 → button → GND"| BTN

    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 1 stroke:#388e3c,stroke-width:2px
    linkStyle 2 stroke:#388e3c,stroke-width:2px
```

For the detailed wiring of each connection, see the individual
component diagrams above.

---

## Common Wiring Mistakes

1. **5V to CC1101** — will damage or destroy the module. Always use 3V3.
2. **MISO and MOSI swapped** — the names are from the perspective of the
   device, not the ESP32. MISO on the CC1101 goes to MISO on the ESP32
   (GPIO19). MOSI on the CC1101 goes to MOSI on the ESP32 (GPIO23).
3. **LED backwards** — the longer leg is positive (anode), the shorter
   leg is negative (cathode). If it doesn't light, flip it.
4. **Button across the breadboard gap** — tactile switches have 4 pins
   that are internally paired. Place the switch straddling the center
   channel so opposite pins are on opposite sides.
5. **Charge-only USB cable** — if you can't upload code, try a different
   cable. Many USB cables only carry power, not data.
