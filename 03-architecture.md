# Architecture

## System Overview

```
         Phone / Tablet / Home Assistant
                 |
        Wi-Fi (home network)
                 |
         +---------------+
         |   ESP32-S3    |
         |  N16R8        |
         |               |
         | Web Server    |
         | MQTT Client   |
         | RF Radio      |
         +---------------+
            |         |
 SPI bus    |         |  GPIO
            v         v
    +----------+  +-------+
    |  CC1101   |  | LED / |
    |  RF Radio |  |Button |
    +----------+  +-------+
         |
    sub-GHz RF
         |
    +-----------------+
    | Christmas Tree  |
    |   Receiver      |
    +-----------------+
         |
    Lights on / preset / mode change
```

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
| GDO2 | (not connected) | Optional TX complete | Leave unconnected unless needed |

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

For learning missions, use GPIO2 with an external LED. For the production
firmware, use the onboard GPIO48 RGB LED for status indication
(WiFi connecting = blue, MQTT connected = green, RF transmitting = red).

### Button

| Component | ESP32-S3 GPIO | Notes |
|-----------|---------------|-------|
| Button pin A | GPIO5 | INPUT_PULLUP |
| Button pin B | GND | |

Reads LOW when pressed, HIGH when not pressed. No external pull-down
resistor needed.

## Software Stack

### RF Layer (RadioLib)

RadioLib provides the CC1101 interface:

- `radio.begin()` — initialize CC1101 with frequency, modulation, data rate
- `radio.receive()` — enter receive mode
- `radio.transmit()` — send data
- Supports OOK/ASK, 2-FSK, GFSK modulation
- Works with ESP32-S3 SPI without pin remapping

### Web Server (ESPAsyncWebServer)

- Async (non-blocking) — handles multiple clients
- Serves HTML/CSS/JS from flash (PROGMEM) or LittleFS
- REST endpoints for tree control
- WebSocket support for real-time status updates

### MQTT Client (PubSubClient)

- Connects to the HA MQTT broker
- Publishes device state (power, preset, mode, signal quality)
- Subscribes to command topics
- Uses HA MQTT discovery for automatic entity creation

### OTA Updates (ArduinoOTA)

- WiFi-based firmware updates after initial USB flash
- Requires a partition scheme that supports OTA (two app partitions)
- Triggered from the web interface or HA automation
- See 08-ota-updates.md for partition scheme and security considerations

## URL Routing (Web Interface)

| Endpoint | Method | Action |
|----------|--------|--------|
| `/` | GET | Serve the HTML control page |
| `/api/status` | GET | Return JSON: power, preset, mode, WiFi RSSI |
| `/api/power` | POST | Toggle power (JSON: `{"state": "on"}` or `{"state": "off"}`) |
| `/api/preset` | POST | Set preset (JSON: `{"preset": 3}`) |
| `/api/mode` | POST | Set mode (JSON: `{"mode": "steady"}`) |
| `/api/rf/capture` | POST | Trigger RF signal capture |
| `/api/rf/analyze` | GET | Return last captured signal data |
| `/api/ota` | POST | Trigger OTA update check |

## MQTT Topics

| Topic | Direction | Purpose |
|-------|-----------|---------|
| `xmas_tree/status` | publish | Online/offline (LWT) |
| `xmas_tree/power/state` | publish | Current power state |
| `xmas_tree/power/command` | subscribe | Power on/off commands |
| `xmas_tree/preset/state` | publish | Current preset number |
| `xmas_tree/preset/command` | subscribe | Set preset |
| `xmas_tree/mode/state` | publish | Current mode |
| `xmas_tree/mode/command` | subscribe | Set mode |
| `xmas_tree/rssi` | publish | WiFi signal strength |
| `homeassistant/...` | publish | HA MQTT discovery config |

See 07-ha-integration.md for the full discovery config.

## Data Flow: Web Control

```
Browser
  → HTTP POST /api/power {"state":"on"}
  → ESPAsyncWebServer handler
  → RadioLib: radio.transmit(power_on_command)
  → CC1101 sends RF signal
  → Tree receiver responds
  → ESP32 publishes MQTT state: xmas_tree/power/state = "on"
  → HA updates entity
  → HTTP response: 200 OK {"success": true}
```

## Data Flow: Home Assistant Control

```
HA Dashboard / Automation
  → MQTT publish: xmas_tree/power/command = "on"
  → PubSubClient callback on ESP32
  → RadioLib: radio.transmit(power_on_command)
  → CC1101 sends RF signal
  → Tree receiver responds
  → ESP32 publishes: xmas_tree/power/state = "on"
  → HA entity updates
```

## RF Safety

- The CC1101 transmits at low power (~10 mW), within Part 15 limits.
- Code includes a transmit cooldown (minimum 1 second between transmissions).
- Only captured commands are replayed — no invented signals.
- Transmissions are brief (same duration as the original remote).
- Receive-only mode is the default. Transmission is opt-in.

## Partition Scheme (OTA)

For OTA support, use a partition table with two app partitions:

```
# partitions.csv
nvs,      data, nvs,     0x9000,  0x6000,
phy_init, data, phy,     0xf000,  0x1000,
factory,  app,  factory, 0x10000, 3M,
ota_0,    app,  ota_0,   0x400000, 3M,
ota_1,    app,  ota_1,   0x700000, 3M,
spiffs,   data, spiffs,  0xA00000, 1M,
```

This fits within 16MB flash. The SPIFFS partition stores the web
interface files if needed. See 08-ota-updates.md for details.

## Modularity

The system is developed in independent layers:

1. **RF layer** (RadioLib + CC1101) — send/receive radio commands
2. **Web layer** (ESPAsyncWebServer) — HTTP API + HTML interface
3. **MQTT layer** (PubSubClient) — Home Assistant integration
4. **OTA layer** (ArduinoOTA) — wireless firmware updates

Each layer is developed and tested independently. The RF layer works
via serial commands without WiFi. The web layer works with a dummy
LED before the CC1101 is connected. They merge in the production
firmware.
