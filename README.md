# Hack the Christmas Tree

**New here? Start at [00-start-here.md](00-start-here.md).**

A locally controlled Christmas tree RF controller built on ESP32-S3 + CC1101,
integrated with Home Assistant. No cloud dependencies. The original remote is
preserved as a fallback.

The project doubles as a learning platform — kids can follow simplified missions
to understand how pressing a button on a phone causes a wireless command to reach
a Christmas tree across the room.

## What This Is

An ESP32-S3 development board paired with a CC1101 sub-GHz RF transceiver that:

1. Captures and characterizes the Christmas tree remote's RF protocol
2. Reproduces compatible commands to control the tree
3. Hosts a local web interface for direct control
4. Integrates with Home Assistant via MQTT
5. Supports OTA firmware updates once the initial USB flash is done

## The Hardware

- **ESP32-S3 N16R8** — 16MB flash, 8MB PSRAM, Wi-Fi 2.4GHz, BLE, native USB OTG, external antenna
  - Two USB-C ports: COM (UART bridge for programming/diagnostics) and USB (native ESP32-S3)
- **CC1101 RF transceiver** with SMA antenna — sub-GHz send/receive
- **Original Christmas tree RF remote** — needed for signal capture (FCC ID: 2AISHYLM-M2)
- Breadboard, jumper wires, LEDs, resistors, buttons

## The Software

- **arduino-cli** on Arch Linux (command-line development, no IDE required)
- **RadioLib** for CC1101 control (actively maintained, ESP32-S3 support)
- **PubSubClient** for MQTT communication with Home Assistant
- **ESPAsyncWebServer** for the local web interface
- **ArduinoOTA** for wireless firmware updates

## Project Structure

```
hack-the-christmas-tree/
├── 00-start-here.md             Start here — project overview and step-by-step path
├── 01-hardware.md              ESP32-S3 N16R8 + CC1101 specs and pinout
├── 02-roadmap.md               Phase-based roadmap: learn → analyze → control → integrate
├── 03-architecture.md          System architecture: SPI, MQTT, HA, web, OTA
├── 04-wiring-guide.md          Pin-by-pin wiring reference for the ESP32-S3
├── 05-dev-environment.md       Arch Linux setup: arduino-cli, esptool, libraries
├── 06-rf-analysis.md           RF protocol analysis workflow (receive-only first)
├── 07-ha-integration.md        MQTT topics, Home Assistant entities, config
├── 08-ota-updates.md           OTA firmware update strategy
├── firmware/                    Production firmware (engineering track)
│   ├── 01-rf-detect/            CC1101 init, detect when remote transmits
│   ├── 02-rf-capture/           Capture raw signal data
│   ├── 03-rf-transmit/          Reproduce captured commands
│   ├── 04-tree-controller/      Full controller: web + RF + MQTT
│   └── 05-ota/                  OTA firmware update capability
├── learning/                     Kids' learning missions (simplified)
│   ├── 01-blink-an-led/
│   ├── 02-button-controller/
│   └── 03-build-a-website/
├── assets/                       Wiring diagrams (SVG)
└── LICENSE
```

## Development Workflow

1. Detect connected ESP32-S3 via USB
2. Develop firmware using arduino-cli on Arch Linux
3. Compile locally
4. Flash over USB (COM port) initially
5. Monitor serial diagnostics
6. Troubleshoot and iterate
7. Implement Wi-Fi OTA updates
8. Build, deploy, and verify firmware wirelessly

## Priorities

1. Identify exact ESP32-S3 board and CC1101 module specifications
2. Establish development environment on Arch Linux
3. Build reusable ESP32-S3/CC1101 firmware foundation
4. Investigate the Christmas tree's RF protocol (receive-only first)
5. Implement tree control
6. Integrate with Home Assistant via MQTT
7. Add OTA firmware management

## RF Safety

- Begin with receive-only analysis. Verify the protocol before transmitting.
- Do not assume the operating frequency until verified. The FCC filing for
  2AISHYLM-M2 indicates 433.92 MHz, but this must be confirmed by measurement.
- Use only supported frequencies and comply with applicable RF regulations.
- The CC1101 transmits at low power (~10 mW), within Part 15 limits.
- Transmissions are periodic (not continuous) with enforced cooldowns.
- Preserve the original remote as a fallback.

## License

MIT — see [LICENSE](LICENSE).
