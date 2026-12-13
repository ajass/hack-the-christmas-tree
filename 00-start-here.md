# Start Here

Welcome to the Hack the Christmas Tree project. This guide tells you
what the project is, what you need, and exactly what order to do things.

## What This Project Is

You are going to build a device that controls a Christmas tree's lights
over radio waves, using a phone or Home Assistant. No original remote
needed (though we keep it as a backup).

The device is an ESP32-S3 microcontroller paired with a CC1101 radio
module. The ESP32-S3 connects to your Wi-Fi, hosts a web page you can
open on your phone, and sends radio commands to the tree.

## Two Paths

This project has two tracks that run side by side:

**Learning Path (for kids):** Short hands-on missions that teach
electronics, programming, radio, and web technology by building things
one step at a time. Each mission takes 20-40 minutes and produces
something you can see or show someone. Start here if you are new to
Arduino or electronics.

**Engineering Path (for the builder):** The production firmware that
controls the real tree, integrates with Home Assistant via MQTT, and
supports over-the-air firmware updates. This is where the learning
missions lead. The parent or mentor handles this track.

You do not need to finish the learning path to start the engineering
path. But the learning path makes the engineering path make sense.

## What You Need

### Hardware

- ESP32-S3 N16R8 development board (16MB flash, 8MB PSRAM, Wi-Fi, BLE)
- CC1101 RF transceiver module with SMA antenna
- The original Christmas tree RF remote (for signal capture)
- Breadboard, jumper wires, LEDs, resistors, push buttons
- USB-C cable (data-capable, not charge-only)

See [01-hardware.md](01-hardware.md) for full specifications.

### Software

- A computer running Arch Linux (or any Linux)
- arduino-cli (command-line Arduino toolchain)
- RadioLib, PubSubClient, ESPAsyncWebServer libraries

See [05-dev-environment.md](05-dev-environment.md) for setup instructions.
A parent or mentor should set this up before the first session.

## The Learning Path (Do These In Order)

| Step | Mission | What You Build | Time | Prerequisite |
|------|---------|---------------|------|--------------|
| 1 | [Blink an LED](learning/01-blink-an-led/mission.md) | A blinking light on the ESP32-S3 | 20 min | Dev environment set up |
| 2 | [Button Controller](learning/02-button-controller/mission.md) | A button that controls an LED | 25 min | Mission 1 |
| 3 | [Build a Website](learning/03-build-a-website/mission.md) | A phone-controllable LED via web browser | 35 min | Mission 2 |
| 4 | Scratch Bridge (extra credit) | Control the LED from Scratch | 30 min | Mission 3 |

After the learning path, the student understands the full chain:
phone sends a web request, the ESP32 receives it, a pin changes, and
something happens in the real world. The Christmas tree controller uses
the exact same chain, just with a radio command instead of an LED.

## The Engineering Path (After or Alongside Learning)

| Step | What You Do | Document |
|------|-------------|----------|
| 1 | Set up the CC1101 radio and listen for the remote | [06-rf-analysis.md](06-rf-analysis.md) |
| 2 | Capture and decode the remote's RF protocol | [06-rf-analysis.md](06-rf-analysis.md) |
| 3 | Reproduce the remote's commands from the ESP32-S3 | firmware/03-rf-transmit/ |
| 4 | Build the full controller: web + RF + MQTT | firmware/04-tree-controller/ |
| 5 | Connect to Home Assistant | [07-ha-integration.md](07-ha-integration.md) |
| 6 | Enable wireless firmware updates | [08-ota-updates.md](08-ota-updates.md) |

## The End Goal

A box sitting next to your Christmas tree that:

- Connects to your home Wi-Fi
- Hosts a web page where you tap buttons to change the tree's lights
- Shows up in Home Assistant as a switch (power), a selector (preset),
  and a selector (mode)
- Can be updated with new firmware without plugging in a cable
- Still works if the Wi-Fi is down (original remote as fallback)

## How to Use This Repo

| File | Read When |
|------|----------|
| This file | First, to understand the project |
| [01-hardware.md](01-hardware.md) | You need to know what hardware to buy or how pins work |
| [02-roadmap.md](02-roadmap.md) | You want to see the full phase plan |
| [03-architecture.md](03-architecture.md) | You want to understand the system design |
| [04-wiring-guide.md](04-wiring-guide.md) | You are wiring components to the ESP32-S3 |
| [05-dev-environment.md](05-dev-environment.md) | You are setting up the computer for development |
| [06-rf-analysis.md](06-rf-analysis.md) | You are analyzing the remote's radio protocol |
| [07-ha-integration.md](07-ha-integration.md) | You are connecting to Home Assistant |
| [08-ota-updates.md](08-ota-updates.md) | You are setting up wireless firmware updates |
| [learning/](learning/) | You are doing the hands-on missions |

## Safety

- Start with receive-only RF analysis. Verify the protocol before transmitting.
- Do not assume the frequency is 433.92 MHz until confirmed by measurement.
- Use only supported frequencies and comply with RF regulations.
- The CC1101 is 3.3V only. Never connect it to 5V.
- Preserve the original remote as a fallback.
