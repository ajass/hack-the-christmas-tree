# Architecture

## System Overview

```
         Phone / Tablet / Computer
                 |
        Wi-Fi (home network)
                 |
         +---------------+
         |    ESP32      |
         |  Web Server   |
         |  (Arduino C++)|
         +---------------+
            |         |
 GPIO pins  |         |  SPI bus
            v         v
       +-------+  +----------+
       | LED / |  |  CC1101   |
       |Button |  |  RF Radio |
       +-------+  +----------+
                     |
               433.92 MHz RF
                     |
           +-----------------+
           | Christmas Tree  |
           |   Receiver      |
           +-----------------+

  Optional: TurboWarp Desktop (Scratch) can also send
  HTTP requests to the ESP32 web server (Mission 9, extra credit).
```

## ESP32 Web Server

The ESP32 runs an HTTP web server using the Arduino `WebServer` library
(bundled with the ESP32 Arduino core).

- **Wi-Fi mode:** Client mode first (connects to home Wi-Fi). AP mode
  is an optional later experiment.
- **Serving HTML:** The ESP32 stores the HTML/CSS/JS as a string in
  program memory (flash) and serves it when a browser requests the root
  URL (`/`).
- **Handling button presses:** Each webpage button links to a URL path
  like `/led/on` or `/led/off`. When the browser requests that path, a
  C++ function runs that toggles the GPIO pin.
- **No external hosting:** Everything is served from the ESP32. No cloud,
  no app, no dependencies beyond a browser.

### URL Routing (grows with the project)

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

## ESP32 to CC1101 (SPI)

The CC1101 communicates with the ESP32 over SPI (Serial Peripheral Interface).

### Wiring (verified against HiLetgo ESP-WROOM-32 pinout and SmartRC library)

| CC1101 Pin | ESP32 GPIO | ESP32 Silkscreen | Function |
|------------|-----------|-----------------|----------|
| VCC | 3.3V | 3V3 | Power (3.3V ONLY) |
| GND | GND | GND | Ground |
| SCK | GPIO18 | G18 | SPI clock |
| MISO | GPIO19 | G19 | ESP32 reads from CC1101 |
| MOSI | GPIO23 | G23 | ESP32 writes to CC1101 |
| CSN/SS | GPIO5 | G5 | Chip select |
| GDO0 | GPIO2 | G2 | Interrupt / data line |

These are the ESP32's default VSPI pins. No custom pin mapping needed.

### Why VSPI?

The ESP32 has two hardware SPI buses: HSPI and VSPI. VSPI is the default
and is used by most ESP32 SPI examples and libraries. Using the defaults
means less configuration and fewer surprises.

## ESP32 to LED / Button

### LED (Mission 1-3)

| Component | ESP32 Pin |
|-----------|-----------|
| LED anode (+) | GPIO2 (via 220/330 ohm resistor) |
| LED cathode (-) | GND |

GPIO2 is also the onboard LED on some ESP32 boards, so you can
see it blink without any external wiring. On the HiLetgo board, this
LED may or may not be present depending on the batch.

### Button (Mission 2+)

| Component | ESP32 Pin |
|-----------|-----------|
| Button pin A | GPIO4 |
| Button pin B | GND |

Use `INPUT_PULLUP` in code so no external pull-down resistor is needed.
The button reads LOW when pressed, HIGH when not pressed.

## Code Architecture

```
missions/
├── 01-blink-an-led/
│   └── blink.ino              Minimal: setup + loop, digitalWrite
├── 02-button-controller/
│   └── button-led.ino         Add: digitalRead, if/else
├── 03-build-a-website/
│   └── web-led.ino            Add: WiFi, WebServer, HTML string
├── 04-meet-the-radio/
│   └── rf-detect.ino          Add: SPI, SmartRC library, CC1101 init
├── 05-spy-signal/
│   └── rf-capture.ino         Add: ReceiveData, serial output
├── 07-become-remote/
│   └── rf-transmit.ino        Add: SetTx, SendData
├── 08-take-control/
│   └── tree-controller.ino    Combine: WebServer + RF transmit
└── 09-scratch-bridge/         (Extra Credit — optional)
    ├── web-led-cors.ino       Mission 3 code + CORS headers
    └── extension.js           Scratch/TurboWarp extension (fetch blocks)
```

## Modularity

The web server and RF functionality are developed independently:

1. LED control via web (Mission 3) proves the web pipeline works
2. RF detection (Mission 4) proves the radio pipeline works
3. They merge in Mission 8

The Scratch Bridge (Mission 9, extra credit) reuses the same web
endpoints from Mission 3 with CORS headers added. It is optional and
does not affect the core path.

This means if the radio part is difficult, the web part still works and
is independently satisfying. If the web part is difficult, the radio part
still works via Serial Monitor commands. Neither blocks the other.

## RF Safety

- The CC1101 transmits at very low power (~10 mW), well within Part 15
  limits for 433.92 MHz in the US
- Code includes a transmit cooldown to prevent continuous transmission
- The student only transmits captured commands — no invented signals
- Transmissions are brief (the same duration as the original remote)
