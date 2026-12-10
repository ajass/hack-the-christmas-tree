# Wiring Guide

This is the reference for all wiring in the project. Each mission
references back here so you only have to learn the wiring once.

## ESP32 Pin Reference (HiLetgo ESP-WROOM-32, 38-pin)

The board has two header rows of 19 pins each. The silkscreen labels
use a "G" prefix for GPIO pins (G18 = GPIO18, G23 = GPIO23, etc.).
Here are the pins we use:

### One Side (pins used for SPI + LED + GDO0)

| Silkscreen | GPIO | Used For |
|-----------|------|----------|
| 3V3 | — | 3.3V power (for CC1101) |
| GND | — | Ground |
| G23 | GPIO23 | VSPI MOSI (CC1101) |
| G19 | GPIO19 | VSPI MISO (CC1101) |
| G18 | GPIO18 | VSPI SCK (CC1101) |
| G5 | GPIO5 | VSPI CS/SS (CC1101) |
| G4 | GPIO4 | Button input |
| G2 | GPIO2 | CC1101 GDO0 (Missions 4+) |
| G25 | GPIO25 | LED output (Missions 4+) |

### Other Side (pins used for LED in Missions 1-3)

| Silkscreen | GPIO | Used For |
|-----------|------|----------|
| 3V3 | — | 3.3V power |
| GND | — | Ground |
| G25 | GPIO25 | LED (when moved from GPIO2) |
| G26 | GPIO26 | (available, challenge missions) |
| G27 | GPIO27 | (available, challenge missions) |
| G32 | GPIO32 | (available) |
| G33 | GPIO33 | (available) |

Note: GPIO2 does double duty — it is the LED output in Missions 1-3
and the CC1101 GDO0 interrupt line in Missions 4+. When we add the
CC1101, we move the external LED to GPIO25 and use GPIO2 for GDO0.
This is because the SmartRC library defaults to GPIO2 for GDO0.

Note: The HiLetgo board may or may not have an onboard LED on GPIO2.
Some batches have one, some don't. For Mission 1, wire an external
LED to be safe. If your board does have an onboard LED, you can use
it for quick testing.

## Wiring 1: LED (Missions 1-3)

![LED Wiring Diagram](assets/wiring-mission-01.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32 DevKit (HiLetgo ESP-WROOM-32)"]
        direction TB
        ESP_G2["G2 (GPIO2)"]
        ESP_GND["GND"]
    end

    subgraph BB ["Solderless Breadboard"]
        direction TB
        subgraph Rails ["Power Rails"]
            BB_GND["(−) Blue Ground Rail"]
        end
        subgraph Rows ["Terminal Strips"]
            BB_R10A["Row 10A"]
            R1(["220Ω Resistor<br/>(Row 10B → Row 14B)"])
            BB_R14A["Row 14A"]
            LED1{{"LED<br/>Anode (+) Row 14C<br/>cathode (−) Row 15C"}}
            BB_R15A["Row 15A"]
        end
    end

    %% Jumper Wires & Connections
    ESP_G2 -- "Green | GPIO2" --> BB_R10A
    BB_R10A --- R1
    R1 --- BB_R14A
    BB_R14A --- LED1
    LED1 --- BB_R15A
    BB_R15A -- "Black | GND" --- BB_GND
    BB_GND -- "Black | Common GND" --- ESP_GND

    %% Wire Color Styling (0-indexed by link order)
    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 5 stroke:#212121,stroke-width:2px
    linkStyle 6 stroke:#212121,stroke-width:2px
```

| Component | Leg / Pin | Column | Row |
|-----------|-----------|--------|-----|
| Jumper wire from ESP32 G2 | — | col 10 | row A |
| 220Ω resistor | leg 1 | col 10 | row B |
| 220Ω resistor | leg 2 | col 14 | row B |
| LED | anode (+) | col 14 | row C |
| LED | cathode (−) | col 15 | row C |
| Jumper wire from ESP32 GND | — | col 15 | row A |

The resistor goes between the GPIO pin and the LED's longer leg (anode).
The shorter leg (cathode) goes to GND.

If you just want to test without wiring, some HiLetgo ESP32 boards have a
built-in LED connected to GPIO2 (inconsistent across batches). You can
try it, but wire the external LED for reliable results.

## Wiring 2: Button (Mission 2+)

![Button Wiring Diagram](assets/wiring-mission-02.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32 DevKit (HiLetgo ESP-WROOM-32)"]
        direction TB
        ESP_G2["G2 (GPIO2)"]
        ESP_G4["G4 (GPIO4)"]
        ESP_GND["GND"]
    end

    subgraph BB ["Solderless Breadboard"]
        direction TB
        subgraph Rails ["Power Rails"]
            BB_GND["(−) Blue Ground Rail"]
        end
        subgraph Rows ["Terminal Strips"]
            BB_R10A["Row 10A"]
            R1(["220Ω Resistor<br/>(Row 10B → Row 14B)"])
            BB_R14A["Row 14A"]
            LED1{{"LED<br/>Anode (+) Row 14C<br/>cathode (−) Row 15C"}}
            BB_R15A["Row 15A"]
            BB_R20A["Row 20A"]
            BTN1{{"Tactile Button<br/>Top: Row 20C / 22C<br/>Bottom: Row 20F / 22F<br/>(straddles center gap)"}}
            BB_R20F["Row 20F"]
        end
    end

    %% LED Circuit
    ESP_G2 -- "Green | GPIO2" --> BB_R10A
    BB_R10A --- R1
    R1 --- BB_R14A
    BB_R14A --- LED1
    LED1 --- BB_R15A
    BB_R15A -- "Black | GND" --- BB_GND

    %% Button Circuit
    ESP_G4 -- "Green | GPIO4" --> BB_R20A
    BB_R20A --- BTN1
    BTN1 --- BB_R20F
    BB_R20F -- "Black | GND" --- BB_GND

    %% Common Ground
    BB_GND -- "Black | Common GND" --- ESP_GND

    %% Wire Color Styling (0-indexed by link order)
    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 5 stroke:#212121,stroke-width:2px
    linkStyle 6 stroke:#388e3c,stroke-width:2px
    linkStyle 9 stroke:#212121,stroke-width:2px
    linkStyle 10 stroke:#212121,stroke-width:2px
```

| Component | Leg / Pin | Column | Row | Notes |
|-----------|-----------|--------|-----|-------|
| **LED circuit** | | | | |
| Jumper wire from ESP32 G2 | — | col 10 | row A | |
| 220Ω resistor | leg 1 | col 10 | row B | same column as G2 wire |
| 220Ω resistor | leg 2 | col 14 | row B | |
| LED | anode (+) | col 14 | row C | same column as R leg 2 |
| LED | cathode (−) | col 15 | row C | |
| Jumper wire from ESP32 GND | — | col 15 | row A | same column as LED cathode |
| **Button circuit** | | | | |
| Jumper wire from ESP32 G4 | — | col 20 | row A | top half |
| Button | top-left pin | col 20 | row C | top half |
| Button | top-right pin | col 22 | row C | top half (internally connected to top-left) |
| Button | bottom-left pin | col 20 | row F | bottom half |
| Button | bottom-right pin | col 22 | row F | bottom half (internally connected to bottom-left) |
| Jumper wire from ESP32 GND | — | col 20 | row H | bottom half |

The button straddles the center gap. Top pins (row C) and bottom pins
(row F) are in the same columns but separated by the gap. Pressing the
button bridges them. With `INPUT_PULLUP`: not pressed = HIGH, pressed = LOW.

## Wiring 3: CC1101 RF Module (Missions 4+)

![CC1101 Wiring Diagram](assets/wiring-cc1101.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32 DevKit (HiLetgo ESP-WROOM-32)"]
        direction TB
        ESP_3V3["3V3"]
        ESP_GND["GND"]
        ESP_G18["G18 (GPIO18)"]
        ESP_G19["G19 (GPIO19)"]
        ESP_G23["G23 (GPIO23)"]
        ESP_G5["G5 (GPIO5)"]
        ESP_G2["G2 (GPIO2)"]
    end

    subgraph Radio ["CC1101 RF Module"]
        direction TB
        CC_VCC["VCC (3.3V ONLY)"]
        CC_GND["GND"]
        CC_SCK["SCK"]
        CC_MISO["MISO"]
        CC_MOSI["MOSI"]
        CC_CSN["CSN / SS"]
        CC_GDO0["GDO0"]
    end

    %% Power Connections
    ESP_3V3 -- "Red | 3.3V" --- CC_VCC
    ESP_GND -- "Black | GND" --- CC_GND

    %% SPI Signal Connections
    ESP_G18 -- "Yellow | SCK" --> CC_SCK
    CC_MISO -- "Blue | MISO" --> ESP_G19
    ESP_G23 -- "Green | MOSI" --> CC_MOSI
    ESP_G5 -- "Green | CSN" --> CC_CSN
    ESP_G2 -- "Green | GDO0" --- CC_GDO0

    %% Wire Color Styling (0-indexed by link order)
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
| VCC | 3V3 | — | Power (3.3V ONLY, never 5V!) | Red |
| GND | GND | — | Ground | Black |
| SCK | G18 | GPIO18 | VSPI clock | Yellow |
| MISO | G19 | GPIO19 | VSPI MISO | Blue |
| MOSI | G23 | GPIO23 | VSPI MOSI | Green |
| CSN/SS | G5 | GPIO5 | VSPI chip select | Green |
| GDO0 | G2 | GPIO2 | Interrupt / data line | Green |

### CC1101 Pin Layout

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
specific module. If the pins are not labeled, look up the module's
product page or datasheet.

### When You Add the CC1101 (Mission 4)

Move the external LED from GPIO2 to GPIO25:

```mermaid
flowchart LR
    subgraph MCU ["ESP32 DevKit (HiLetgo ESP-WROOM-32)"]
        direction TB
        ESP_G25["G25 (GPIO25)"]
        ESP_GND["GND"]
    end

    subgraph BB ["Solderless Breadboard"]
        direction TB
        subgraph Rails ["Power Rails"]
            BB_GND["(−) Blue Ground Rail"]
        end
        subgraph Rows ["Terminal Strips"]
            BB_R10A["Row 10A"]
            R1(["220Ω Resistor<br/>(Row 10B → Row 14B)"])
            BB_R14A["Row 14A"]
            LED1{{"LED<br/>Anode (+) Row 14C<br/>cathode (−) Row 15C"}}
            BB_R15A["Row 15A"]
        end
    end

    %% Jumper Wires & Connections
    ESP_G25 -- "Green | GPIO25" --> BB_R10A
    BB_R10A --- R1
    R1 --- BB_R14A
    BB_R14A --- LED1
    LED1 --- BB_R15A
    BB_R15A -- "Black | GND" --- BB_GND
    BB_GND -- "Black | Common GND" --- ESP_GND

    %% Wire Color Styling (0-indexed by link order)
    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 5 stroke:#212121,stroke-width:2px
    linkStyle 6 stroke:#212121,stroke-width:2px
```

This frees up GPIO2 for the CC1101's GDO0 pin. The web interface LED
controls in Mission 3 will need their pin number updated from 2 to 25.

## Wiring 4: Full System (Mission 8)

Everything connected at once:

![Full System Wiring Diagram](assets/wiring-full-system.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32 DevKit (HiLetgo ESP-WROOM-32)"]
        direction TB
        ESP_3V3["3V3"]
        ESP_GND["GND"]
        ESP_G2["G2 (GPIO2)"]
        ESP_G5["G5 (GPIO5)"]
        ESP_G18["G18 (GPIO18)"]
        ESP_G19["G19 (GPIO19)"]
        ESP_G23["G23 (GPIO23)"]
        ESP_G25["G25 (GPIO25)"]
        ESP_G4["G4 (GPIO4)"]
    end

    subgraph Radio ["CC1101 RF Module"]
        direction TB
        CC_VCC["VCC (3.3V ONLY)"]
        CC_GND["GND"]
        CC_SCK["SCK"]
        CC_MISO["MISO"]
        CC_MOSI["MOSI"]
        CC_CSN["CSN / SS"]
        CC_GDO0["GDO0"]
    end

    subgraph BB ["Solderless Breadboard"]
        direction TB
        subgraph Rails ["Power Rails"]
            BB_GND["(−) Blue Ground Rail"]
        end
        subgraph Rows ["Terminal Strips"]
            BB_R10A["Row 10A"]
            R1(["220Ω Resistor<br/>(Row 10B → Row 14B)"])
            BB_R14A["Row 14A"]
            LED1{{"LED<br/>Anode (+) Row 14C<br/>cathode (−) Row 15C"}}
            BB_R15A["Row 15A"]
            BB_R20A["Row 20A"]
            BTN1{{"Tactile Button<br/>Top: Row 20C / 22C<br/>Bottom: Row 20F / 22F<br/>(straddles center gap)"}}
            BB_R20F["Row 20F"]
        end
    end

    %% CC1101 SPI Connections
    ESP_3V3 -- "Red | 3.3V" --- CC_VCC
    ESP_GND -- "Black | GND" --- CC_GND
    ESP_G18 -- "Yellow | SCK" --> CC_SCK
    CC_MISO -- "Blue | MISO" --> ESP_G19
    ESP_G23 -- "Green | MOSI" --> CC_MOSI
    ESP_G5 -- "Green | CSN" --> CC_CSN
    ESP_G2 -- "Green | GDO0" --- CC_GDO0

    %% LED Circuit (on GPIO25)
    ESP_G25 -- "Green | GPIO25" --> BB_R10A
    BB_R10A --- R1
    R1 --- BB_R14A
    BB_R14A --- LED1
    LED1 --- BB_R15A
    BB_R15A -- "Black | GND" --- BB_GND

    %% Button Circuit (on GPIO4)
    ESP_G4 -- "Green | GPIO4" --> BB_R20A
    BB_R20A --- BTN1
    BTN1 --- BB_R20F
    BB_R20F -- "Black | GND" --- BB_GND

    %% Common Ground
    BB_GND -- "Black | Common GND" --- ESP_GND

    %% Wire Color Styling (0-indexed by link order)
    linkStyle 0 stroke:#d32f2f,stroke-width:2px
    linkStyle 1 stroke:#212121,stroke-width:2px
    linkStyle 2 stroke:#fbc02d,stroke-width:2px
    linkStyle 3 stroke:#1976d2,stroke-width:2px
    linkStyle 4 stroke:#388e3c,stroke-width:2px
    linkStyle 5 stroke:#388e3c,stroke-width:2px
    linkStyle 6 stroke:#388e3c,stroke-width:2px
    linkStyle 7 stroke:#388e3c,stroke-width:2px
    linkStyle 12 stroke:#212121,stroke-width:2px
    linkStyle 13 stroke:#388e3c,stroke-width:2px
    linkStyle 16 stroke:#212121,stroke-width:2px
    linkStyle 17 stroke:#212121,stroke-width:2px
```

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
