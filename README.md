# Hack the Christmas Tree

A hands-on STEM engineering project for kids (age ~10-13) to build a wireless
Christmas tree controller from scratch. No kits, no black boxes — just raw
components, code, and curiosity.

## What This Is

A series of short engineering missions that teach electronics, programming,
radio communication, and web technology by building something real: a working
website hosted on an ESP32 that controls a Christmas tree over radio waves.

The student starts with introductory Scratch experience and finishes with the
confidence to explain how pressing a button on a phone causes a wireless command
to reach a Christmas tree across the room.

## The Hardware

- **HiLetgo ESP-WROOM-32 (ESP32 ESP-32S)** — a 38-pin ESP32 development board with built-in Wi-Fi ([Amazon](https://www.amazon.com/dp/B0718T232Z))
- **CC1101 RF transceiver** with SMA antenna — sends and receives radio signals
- **Original Christmas tree RF remote** (FCC ID: 2AISHYLM-M2, 433.92 MHz)
- Breadboard, jumper wires, LEDs, resistors, and basic electronics supplies

## The Software

- **Arduino IDE** (with ESP32 board support) for C++ programming
- **TurboWarp Desktop** (free) for controlling hardware from Scratch
- **SmartRC-CC1101-Driver-Lib** (MIT) for CC1101 radio control
- HTML, CSS, and JavaScript for the web interface (served from the ESP32 itself)

## Project Structure

```
hack-the-christmas-tree/
├── 01-equipment.md              What to buy and what's optional
├── 02-roadmap.md                One-page overview of all missions
├── 03-architecture.md           How the pieces fit together
├── 04-wiring-guide.md           Pin-by-pin wiring reference
├── 05-technical-notes.md        Prerequisites and known uncertainties
├── missions/
│   ├── 01-blink-an-led/
│   │   ├── mission.md
│   │   └── blink.ino
│   ├── 02-button-controller/
│   │   ├── mission.md
│   │   └── button-led.ino
│   ├── 03-build-a-website/
│   │   ├── mission.md
│   │   └── web-led.ino
│   ├── 09-scratch-bridge/         (Extra Credit — optional, after Mission 3)
│   │   ├── mission.md
│   │   ├── extension.js
│   │   └── web-led-cors.ino
│   └── ... (more missions added as developed)
└── LICENSE
```

## Teaching Philosophy

**Payoff first. Theory second.**

Every mission is 20-40 minutes, starts with something interesting, produces a
tangible result, and ends with a challenge the student can modify. We show the
final goal early and get something working as fast as practical.

## Who This Is For

- A student (~12 years old) with introductory Scratch programming experience
- A parent or mentor who is technically capable and acts as a safety net
- The kids do the actual building, wiring, coding, and troubleshooting

## License

MIT — see [LICENSE](LICENSE). Use it, fork it, teach with it.
