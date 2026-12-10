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

```
ESP32 GPIO2 ---[ 220 or 330 ohm resistor ]--- LED (+) --- LED (-) --- ESP32 GND
```

The resistor goes between the GPIO pin and the LED's longer leg (anode).
The shorter leg (cathode) goes to GND.

If you just want to test without wiring, some HiLetgo ESP32 boards have a
built-in LED connected to GPIO2 (inconsistent across batches). You can
try it, but wire the external LED for reliable results.

## Wiring 2: Button (Mission 2+)

```
ESP32 GPIO4 --- [button] --- ESP32 GND
```

Use a 4-pin tactile switch. Place it on the breadboard straddling the
center channel. Wire one side to GPIO4 and the other to GND.

We use `INPUT_PULLUP` in code, which means:
- No external resistor needed
- The pin reads HIGH when the button is NOT pressed
- The pin reads LOW when the button IS pressed

This feels backwards at first but is standard practice in electronics.

## Wiring 3: CC1101 RF Module (Missions 4+)

```
CC1101          ESP32
------          -----
VCC     --->    3V3  (J2 pin 1)  -- 3.3V ONLY, never 5V!
GND     --->    GND  (J2 pin 14 or J3 pin 1)
SCK     --->    IO18 (J3 pin 9)  -- VSPI clock
MISO    --->    IO19 (J3 pin 8)  -- VSPI MISO
MOSI    --->    IO23 (J3 pin 2)  -- VSPI MOSI
CSN/SS  --->    IO5  (J3 pin 10) -- VSPI chip select
GDO0    --->    IO2  (J3 pin 15) -- interrupt/data line
```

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

```
ESP32 GPIO25 ---[ 220 or 330 ohm ]--- LED (+) --- LED (-) --- ESP32 GND
```

This frees up GPIO2 for the CC1101's GDO0 pin. The web interface LED
controls in Mission 3 will need their pin number updated from 2 to 25.

## Wiring 4: Full System (Mission 8)

Everything connected at once:

```
ESP32
├── G2   (GPIO2)  --- CC1101 GDO0
├── G5   (GPIO5)  --- CC1101 CSN/SS
├── G18  (GPIO18) --- CC1101 SCK
├── G19  (GPIO19) --- CC1101 MISO
├── G23  (GPIO23) --- CC1101 MOSI
├── G25  (GPIO25) --- [resistor] --- LED --- GND
├── G4   (GPIO4)  --- [button] --- GND
├── 3V3            --- CC1101 VCC
└── GND            --- CC1101 GND, LED GND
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
