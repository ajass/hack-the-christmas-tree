# Hack the Christmas Tree

**New here? Start at [00-start-here.md](00-start-here.md).**

A hands-on learning project: build a wireless Christmas tree controller
from scratch. No kits, no black boxes — just raw components, code, and
curiosity. The student starts with a blinking LED and finishes with a
phone-controlled Christmas tree over radio waves.

## What This Is

A series of short engineering missions that teach electronics,
programming, radio communication, and web technology by building
something real. Each mission is 20-40 minutes, produces something you
can see or show someone, and ends with a challenge to modify.

## The Hardware

- **ESP32-S3 N16R8** — 16MB flash, 8MB PSRAM, Wi-Fi, BLE, native USB, external antenna
  - Two USB-C ports: COM (UART bridge for programming) and USB (native ESP32-S3)
- **CC1101 RF transceiver** with SMA antenna — sub-GHz send/receive
- **Original Christmas tree RF remote** — for signal capture (FCC ID: 2AISHYLM-M2)
- Breadboard, jumper wires, LEDs, resistors, buttons

## The Software

- **arduino-cli** on Arch Linux (command-line, no IDE required)
- **RadioLib** for CC1101 control (from the RF missions onward)
- HTML, CSS, and JavaScript for the web interface (served from the ESP32-S3)

## Project Structure

```
hack-the-christmas-tree/
├── 00-start-here.md             Start here — project overview and step-by-step path
├── 01-hardware.md              ESP32-S3 N16R8 + CC1101 specs and pinout
├── 02-roadmap.md                Phases: LED → web → radio → tree control
├── 03-architecture.md          System architecture: SPI, web server, GPIO
├── 04-wiring-guide.md           Pin-by-pin wiring reference for the ESP32-S3
├── 05-dev-environment.md        Arch Linux setup: arduino-cli, uucp group, libraries
├── 06-rf-analysis.md            RF protocol analysis workflow (receive-only first)
├── learning/                     Hands-on missions (kids do the building)
│   ├── 01-blink-an-led/
│   ├── 02-button-controller/
│   ├── 03-build-a-website/
│   └── 09-scratch-bridge/         (extra credit, optional)
├── assets/                       Wiring diagrams (SVG)
├── compile.sh                    Standardized compile/flash script
└── LICENSE
```

## Teaching Philosophy

**Payoff first. Theory second.**

Every mission starts with something interesting, produces a tangible
result, and ends with a challenge the student can modify. We show the
final goal early and get something working as fast as practical.

## Who This Is For

- A student (~12 years old) with introductory Scratch programming experience
- A parent or mentor who is technically capable and acts as a safety net
- The kids do the actual building, wiring, coding, and troubleshooting

## License

MIT — see [LICENSE](LICENSE). Use it, fork it, teach with it.
