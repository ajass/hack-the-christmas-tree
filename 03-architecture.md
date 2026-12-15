# Architecture

## System Overview (Learning Chain)

```
         Phone / Tablet / Computer
                 |
        Wi-Fi (home network)
                 |
         +---------------+
         |   ESP32-S3    |
         |  N16R8        |
         |  Web Server   |
         +---------------+
            |         |
 GPIO pins  |         |  SPI bus
            v         v
       +-------+  +----------+
       | LED / |  |  CC1101   |
       |Button |  |  RF Radio |
       +-------+  +----------+
                     |
               sub-GHz RF
                     |
           +-----------------+
           | Christmas Tree  |
           |   Receiver      |
           +-----------------+
```

The learning chain: a phone sends a web request to the ESP32-S3, the
ESP32-S3 receives it, a pin changes (LED) or a radio command goes out
(CC1101), and something happens in the real world. The student should
be able to explain every link in this chain by the end.

## ESP32-S3 Pin Assignments

### CC1101 (SPI)

| CC1101 Pin | ESP32-S3 GPIO | Function | Notes |
|------------|---------------|----------|-------|
| VCC | 3V3 | Power | 3.3V ONLY — never 5V |
| GND | GND | Ground | |
| SCK | GPIO12 | SPI clock | Arduino default FSPI SCK |
| MISO | GPIO13 | ESP32 reads from CC1101 | Arduino default FSPI MISO |
| MOSI | GPIO11 | ESP32 writes to CC1101 | Arduino default FSPI MOSI |
| CSN/SS | GPIO10 | Chip select | Arduino default FSPI SS |
| GDO0 | GPIO4 | Interrupt / data line | General-purpose, safe GPIO |

All SPI pins are the ESP32-S3 Arduino core defaults. The S3 has a GPIO
matrix, so these can be remapped, but using defaults means no custom
SPI pin configuration is needed in code.

RadioLib on the ESP32-S3 can use these defaults directly:

```cpp
SPIClass spi(FSPI);
CC1101 radio = new Module(10, 4, 13, 12, spi, SPISettings(2000000, MSBFIRST, SPI_MODE0));
//                CS  GDO0 MISO SCK
```

### Status LED

| Component | ESP32-S3 GPIO | Notes |
|-----------|---------------|-------|
| External LED + 220Ω resistor | GPIO2 | Simple on/off for learning |
| Onboard WS2812 RGB | GPIO48 | Addressable, requires NeoPixel library |

For learning missions, use GPIO2 with an external LED.

### Button

| Component | ESP32-S3 GPIO | Notes |
|-----------|---------------|-------|
| Button pin A | GPIO5 | INPUT_PULLUP |
| Button pin B | GND | |

Reads LOW when pressed, HIGH when not pressed. No external pull-down
resistor needed. See 04-wiring-guide.md for detailed button wiring.

## Software (Arduino Framework)

The learning missions use the Arduino framework with arduino-cli:

- **Learning missions 1-3:** WiFi.h, WebServer.h (bundled with ESP32 Arduino core)
- **RF missions 4-8:** RadioLib for CC1101 control
- **Scratch bridge (mission 9):** WebServer.h with CORS headers

No external libraries are needed for missions 1-3. RadioLib is needed
from mission 4 onward.

## URL Routing (Learning Web Server)

| Phase | Path | Action |
|-------|------|--------|
| Mission 3 | `/` | Serve the HTML control page |
| Mission 3 | `/led/on` | Turn LED on |
| Mission 3 | `/led/off` | Turn LED off |
| Mission 4 | `/rf/status` | Show CC1101 status |
| Mission 5-6 | `/rf/capture` | Trigger signal capture |
| Mission 8 | `/tree/on` | Send RF command: power on |
| Mission 8 | `/tree/off` | Send RF command: power off |
| Mission 8 | `/tree/preset/N` | Send RF command: preset N |

## Modularity

The web server and RF functionality are developed independently:

1. LED control via web (Mission 3) proves the web pipeline works
2. RF detection (Mission 4) proves the radio pipeline works
3. They merge in Mission 8

This means if the radio part is difficult, the web part still works
and is independently satisfying. If the web part is difficult, the radio
part still works via Serial Monitor commands. Neither blocks the other.

## RF Safety

- The CC1101 transmits at low power (~10 mW), within Part 15 limits.
- Code includes a transmit cooldown (minimum 1 second between transmissions).
- Only captured commands are replayed — no invented signals.
- Transmissions are brief (same duration as the original remote).
- Receive-only mode is the default. Transmission is opt-in.
