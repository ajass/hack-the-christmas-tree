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
    G2["ESP32<br/>G2 (GPIO2)"]
    R["220Ω Resistor<br/>leg1 in col 4<br/>leg2 in col 5"]
    LED["LED<br/>+ long leg in col 5<br/>− short leg in col 6"]
    GND["ESP32<br/>GND"]

    G2 -->|"jumper wire → col 4"| R
    R -->|"col 4–5 internally"| LED
    LED -->|"col 5–6 internally"| GND

    style G2 fill:#a5d6a7
    style GND fill:#ef9a9a
    style R fill:#fff59d
    style LED fill:#ffeb3b,stroke:#f9a825,stroke-width:2px
```

| Component | Leg / Pin | Column | Row |
|-----------|-----------|--------|-----|
| Jumper wire from ESP32 G2 | — | col 4 | row a |
| 220Ω resistor | leg 1 | col 4 | row c |
| 220Ω resistor | leg 2 | col 5 | row c |
| LED | + long leg | col 5 | row d |
| LED | − short leg | col 6 | row d |
| Jumper wire from ESP32 GND | — | col 6 | row a |

The resistor goes between the GPIO pin and the LED's longer leg (anode).
The shorter leg (cathode) goes to GND.

If you just want to test without wiring, some HiLetgo ESP32 boards have a
built-in LED connected to GPIO2 (inconsistent across batches). You can
try it, but wire the external LED for reliable results.

## Wiring 2: Button (Mission 2+)

![Button Wiring Diagram](assets/wiring-mission-02.svg)

```mermaid
flowchart LR
    subgraph LED_Circuit ["LED Circuit (same as Wiring 1)"]
        G2["G2"] -->|"wire → col 4"| R["220Ω<br/>col 4→5"]
        R -->|"col 4–5"| LED["LED<br/>+ col 5, − col 6"]
        LED -->|"col 5–6"| GND1["GND"]
    end

    subgraph Button_Circuit ["Button Circuit (straddles center gap)"]
        G4["G4"] -->|"wire → col 8 top"| BTN["Button<br/>top pins: col 8–9 row c<br/>bottom pins: col 8–9 row f"]
        BTN -->|"press connects<br/>col 8 top → bottom"| GND2["GND"]
    end

    style G2 fill:#a5d6a7
    style GND1 fill:#ef9a9a
    style G4 fill:#a5d6a7
    style GND2 fill:#ef9a9a
    style R fill:#fff59d
    style LED fill:#ffeb3b,stroke:#f9a825,stroke-width:2px
    style BTN fill:#ce93d8
```

| Component | Leg / Pin | Column | Row | Notes |
|-----------|-----------|--------|-----|-------|
| **LED circuit** | | | | |
| Jumper wire from ESP32 G2 | — | col 4 | row a | |
| 220Ω resistor | leg 1 | col 4 | row c | same column as G2 wire |
| 220Ω resistor | leg 2 | col 5 | row c | |
| LED | + long leg | col 5 | row d | same column as R leg 2 |
| LED | − short leg | col 6 | row d | |
| Jumper wire from ESP32 GND | — | col 6 | row a | same column as LED − |
| **Button circuit** | | | | |
| Jumper wire from ESP32 G4 | — | col 8 | row a | top half |
| Button | top-left pin | col 8 | row c | top half |
| Button | top-right pin | col 9 | row c | top half (internally connected to top-left) |
| Button | bottom-left pin | col 8 | row f | bottom half |
| Button | bottom-right pin | col 9 | row f | bottom half (internally connected to bottom-left) |
| Jumper wire from ESP32 GND | — | col 8 | row h | bottom half |

The button straddles the center gap. Top pins (row c) and bottom pins
(row f) are in the same columns but separated by the gap. Pressing the
button bridges them. With `INPUT_PULLUP`: not pressed = HIGH, pressed = LOW.

## Wiring 3: CC1101 RF Module (Missions 4+)

![CC1101 Wiring Diagram](assets/wiring-cc1101.svg)

```mermaid
flowchart LR
    subgraph ESP32 ["ESP32"]
        3V3["3V3"]
        GND["GND"]
        G18["G18<br/>(GPIO18)"]
        G19["G19<br/>(GPIO19)"]
        G23["G23<br/>(GPIO23)"]
        G5["G5<br/>(GPIO5)"]
        G2["G2<br/>(GPIO2)"]
    end

    subgraph CC1101 ["CC1101 RF Module"]
        VCC["VCC"]
        CGND["GND"]
        SCK["SCK"]
        MISO["MISO"]
        MOSI["MOSI"]
        CSN["CSN/SS"]
        GDO0["GDO0"]
    end

    3V3 -->|"3.3V only!"| VCC
    GND --> CGND
    G18 -->|"SPI clock"| SCK
    G19 -->|"SPI MISO"| MISO
    G23 -->|"SPI MOSI"| MOSI
    G5 -->|"chip select"| CSN
    G2 -->|"interrupt/data"| GDO0

    style 3V3 fill:#ef9a9a
    style VCC fill:#ef9a9a
    style GND fill:#90caf9
    style CGND fill:#90caf9
    style G18 fill:#a5d6a7
    style G19 fill:#a5d6a7
    style G23 fill:#a5d6a7
    style G5 fill:#a5d6a7
    style G2 fill:#a5d6a7
    style SCK fill:#fff59d
    style MISO fill:#fff59d
    style MOSI fill:#fff59d
    style CSN fill:#fff59d
    style GDO0 fill:#fff59d
```

| CC1101 Pin | ESP32 Silkscreen | GPIO | Function |
|------------|-----------------|------|----------|
| VCC | 3V3 | — | Power (3.3V ONLY, never 5V!) |
| GND | GND | — | Ground |
| SCK | G18 | GPIO18 | VSPI clock |
| MISO | G19 | GPIO19 | VSPI MISO |
| MOSI | G23 | GPIO23 | VSPI MOSI |
| CSN/SS | G5 | GPIO5 | VSPI chip select |
| GDO0 | G2 | GPIO2 | Interrupt / data line |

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
    G25["ESP32<br/>G25 (GPIO25)"]
    R["220Ω Resistor<br/>leg1 in col 4<br/>leg2 in col 5"]
    LED["LED<br/>+ long leg in col 5<br/>− short leg in col 6"]
    GND["ESP32<br/>GND"]

    G25 -->|"jumper wire → col 4"| R
    R -->|"col 4–5 internally"| LED
    LED -->|"col 5–6 internally"| GND

    style G25 fill:#a5d6a7
    style GND fill:#ef9a9a
    style R fill:#fff59d
    style LED fill:#ffeb3b,stroke:#f9a825,stroke-width:2px
```

This frees up GPIO2 for the CC1101's GDO0 pin. The web interface LED
controls in Mission 3 will need their pin number updated from 2 to 25.

## Wiring 4: Full System (Mission 8)

Everything connected at once:

![Full System Wiring Diagram](assets/wiring-full-system.svg)

```mermaid
flowchart LR
    subgraph ESP32 ["ESP32"]
        3V3["3V3"]
        GND["GND"]
        G2["G2<br/>GDO0"]
        G5["G5<br/>CSN"]
        G18["G18<br/>SCK"]
        G19["G19<br/>MISO"]
        G23["G23<br/>MOSI"]
        G25["G25<br/>LED"]
        G4["G4<br/>Button"]
    end

    subgraph CC1101 ["CC1101"]
        VCC["VCC"]
        CGND["GND"]
        SCK["SCK"]
        MISO["MISO"]
        MOSI["MOSI"]
        CSN["CSN"]
        GDO0["GDO0"]
    end

    subgraph Breadboard ["Breadboard"]
        R["220Ω"]
        LED["LED"]
        BTN["Button"]
    end

    3V3 -->|"3.3V"| VCC
    GND --> CGND
    G18 --> SCK
    G19 --> MISO
    G23 --> MOSI
    G5 --> CSN
    G2 --> GDO0
    G25 --> R
    R --> LED
    LED --> GND
    G4 --> BTN
    BTN --> GND

    style 3V3 fill:#ef9a9a
    style VCC fill:#ef9a9a
    style GND fill:#90caf9
    style CGND fill:#90caf9
    style R fill:#fff59d
    style LED fill:#ffeb3b,stroke:#f9a825,stroke-width:2px
    style BTN fill:#ce93d8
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
