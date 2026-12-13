# Project Roadmap

The project follows a phased approach: learn the basics, analyze the RF
protocol, build the controller, and integrate with Home Assistant. Each
phase builds on the last. The original remote is preserved throughout.

## Phase 1: Foundations (Learning + Setup)

Get the development environment working and prove the basic pipelines.

| Step | What You Build | Key Concept |
|------|---------------|-------------|
| Dev environment | arduino-cli + ESP32-S3 board package + libraries on Arch Linux | Toolchain, serial access |
| Blink an LED | ESP32-S3 blinks an LED | GPIO, Arduino framework, flash/monitor cycle |
| Button + LED | Physical button controls an LED | Digital input, INPUT_PULLUP, conditions |
| Web server | ESP32-S3 hosts a webpage with buttons that control the LED | WebServer, HTML, HTTP |

After Phase 1, the web pipeline is proven. The same architecture will
control the tree — just swapping the LED for an RF command.

Kids' learning materials for these steps are in `learning/`.

## Phase 2: RF Analysis (Receive-Only)

Connect the CC1101 and listen to the real remote. No transmission yet.

| Step | What You Build | Key Concept |
|------|---------------|-------------|
| RF detect | CC1101 initializes, detects when the remote transmits | SPI, CC1101 init, RadioLib |
| RF capture | Capture and view the remote's raw signal data | Signal capture, serial output |
| RF analyze | Compare buttons, identify modulation and encoding | Pattern matching, protocol analysis |
| Frequency verify | Confirm the operating frequency by measurement | Frequency scanning, CC1101 config |

After Phase 2, we understand what the remote is saying: frequency,
modulation, encoding, packet structure, and supported commands.

## Phase 3: Take Control (Transmit)

Reproduce the remote's signals and control the tree.

| Step | What You Build | Key Concept |
|------|---------------|-------------|
| RF transmit | CC1101 reproduces a captured command | RF transmission, signal replay |
| Web + RF | Webpage buttons send RF commands to the tree | Full pipeline: button → web → radio → tree |
| All commands | Map every remote function to the web interface | Protocol reverse-engineering |

After Phase 3, the Christmas tree controller is working from a browser.

## Phase 4: Home Assistant Integration

Connect to HA via MQTT and expose entities for control.

| Step | What You Build | Key Concept |
|------|---------------|-------------|
| MQTT connect | ESP32-S3 connects to MQTT broker | PubSubClient, MQTT basics |
| HA entities | Power, preset, mode entities discovered by HA | MQTT discovery, HA config |
| Bidirectional | HA can control the tree, ESP reports status | MQTT subscribe/publish, state sync |

After Phase 4, the tree is controllable from Home Assistant dashboards,
automations, and scenes.

## Phase 5: OTA and Polish

Enable wireless firmware updates and finalize.

| Step | What You Build | Key Concept |
|------|---------------|-------------|
| OTA updates | Push firmware over Wi-Fi without USB | ArduinoOTA, partition scheme |
| Status dashboard | Device status, signal quality, connection info | Dynamic web content, diagnostics |
| Enclosure | Optional 3D-printed case | Physical design |

After Phase 5, the controller is a daily-driver device with wireless
maintenance.

## The Full Chain

```
Phone / HA Dashboard
    |
    v  (HTTP over Wi-Fi  or  MQTT over Wi-Fi)
ESP32-S3
    |
    +-- Web server (ESPAsyncWebServer)
    +-- MQTT client (PubSubClient)
    +-- RF radio (RadioLib → CC1101 over SPI)
              |
              v  (sub-GHz RF signal)
Christmas tree receiver
    |
    v
Lights change
```

## Safety Rules

- Receive-only first. Verify the protocol before transmitting.
- Do not assume 433.92 MHz until confirmed by measurement.
- Use only supported frequencies and comply with RF regulations.
- Preserve the original remote as a fallback.
- Transmissions are periodic with enforced cooldowns.
