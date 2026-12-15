# Start Here

Welcome to the Hack the Christmas Tree learning project. This guide
tells you what the project is, what you need, and exactly what order to
do things.

## What This Project Is

You are going to learn how to control a Christmas tree's lights over
radio waves, using a phone. No kits, no black boxes — just raw
components, code, and curiosity.

You start with a blinking LED and finish with the confidence to explain
how pressing a button on a phone causes a wireless command to reach a
Christmas tree across the room.

## What You Need

### Hardware

- ESP32-S3 N16R8 development board (16MB flash, 8MB PSRAM, Wi-Fi, BLE)
- CC1101 RF transceiver module with SMA antenna (from Phase 2 onward)
- The original Christmas tree RF remote (for signal capture, from Phase 2)
- Breadboard, jumper wires, LEDs, resistors, push buttons
- USB-C cable (data-capable, not charge-only)

See [01-hardware.md](01-hardware.md) for full specifications.

### Software

- A computer running Arch Linux (or any Linux)
- arduino-cli (command-line Arduino toolchain)
- RadioLib library (from Phase 2 onward)

See [05-dev-environment.md](05-dev-environment.md) for setup instructions.
A parent or mentor should set this up before the first session.

## The Learning Path (Do These In Order)

| Step | Mission | What You Build | Time | Prerequisite |
|------|---------|---------------|------|--------------|
| 1 | [Blink an LED](learning/01-blink-an-led/mission.md) | A blinking light on the ESP32-S3 | 20 min | Dev environment set up |
| 2 | [Button Controller](learning/02-button-controller/mission.md) | A button that controls an LED | 25 min | Mission 1 |
| 3 | [Build a Website](learning/03-build-a-website/mission.md) | A phone-controllable LED via web browser | 35 min | Mission 2 |
| 4 | Scratch Bridge (extra credit) | Control the LED from Scratch | 30 min | Mission 3 |
| 5 | Meet the Radio | Connect CC1101, detect when the remote transmits | 30 min | Missions 1-3 |
| 6 | Spy on the Signal | Capture and view the remote's raw signal data | 35 min | Mission 5 |
| 7 | Crack the Code | Compare buttons, figure out the encoding | 35 min | Mission 6 |
| 8 | Become the Remote | CC1101 reproduces a captured command | 30 min | Mission 7 |
| 9 | Take Control | Webpage buttons send RF commands to the tree | 40 min | Mission 8 |

Missions 1-4 are written and ready. Missions 5-9 are coming.

## The End Goal

A phone-controllable Christmas tree. You open a web page on your phone,
tap a button, and the tree's lights change. You built every link in
that chain yourself — the web server, the radio command, the code that
makes it all work.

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
| [learning/](learning/) | You are doing the hands-on missions |

## Safety

- Start with receive-only RF analysis. Verify the protocol before transmitting.
- Do not assume the frequency is 433.92 MHz until confirmed by measurement.
- The CC1101 is 3.3V only. Never connect it to 5V.
- Preserve the original remote as a fallback.
