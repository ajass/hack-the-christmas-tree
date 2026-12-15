# Project Roadmap

The project is a learning journey: start with a blinking LED, end with
a phone-controlled Christmas tree. Each phase builds on the last. The
original remote is preserved throughout.

## Phase 1: Make It Work (LED + Web)

Get the development environment working and prove the basic pipelines.

| Step | What You Build | Key Concept |
|------|---------------|-------------|
| Dev environment | arduino-cli + ESP32-S3 board support + libraries on Arch Linux | Toolchain, serial access (uucp group) |
| Blink an LED | ESP32-S3 blinks an LED | GPIO, Arduino framework, flash/monitor cycle |
| Button + LED | Physical button controls an LED | Digital input, INPUT_PULLUP, conditions |
| Web server | ESP32-S3 hosts a webpage with buttons that control the LED | WebServer, HTML, HTTP requests |

After Phase 1, the student has a phone-controllable LED. That is the same
architecture the Christmas tree controller uses — just swapping the
LED for a radio command.

Kids' learning materials for these steps are in `learning/`.

## Phase 2: Meet the Radio (Receive-Only)

Connect the CC1101 and listen to the real remote. No transmission yet.

| Step | What You Build | Key Concept |
|------|---------------|-------------|
| RF detect | CC1101 initializes, detects when the remote transmits | SPI, CC1101 init, RadioLib |
| RF capture | Capture and view the remote's raw signal data | Signal capture, serial output |
| RF analyze | Compare buttons, identify modulation and encoding | Pattern matching, protocol analysis |
| Frequency verify | Confirm the operating frequency by measurement | Frequency scanning, CC1101 config |

After Phase 2, the student understands what the remote is saying:
frequency, modulation, encoding, packet structure, and commands.

## Phase 3: Take Control (Transmit)

Reproduce the remote's signals and control the tree.

| Step | What You Build | Key Concept |
|------|---------------|-------------|
| RF transmit | CC1101 reproduces a captured command | RF transmission, signal replay |
| Web + RF | Webpage buttons send RF commands to the tree | Full pipeline: button → web → radio → tree |
| All commands | Map every remote function to the web interface | Protocol reverse-engineering |

After Phase 3, the Christmas tree is controllable from a phone browser.
The learning project is complete.

## The Full Chain

```
Phone browser
    |
    v  (HTTP request over Wi-Fi)
ESP32-S3 web server
    |
    v  (C++ function runs)
CC1101 over SPI
    |
    v  (sub-GHz radio signal)
Christmas tree receiver
    |
    v
Lights on!
```

The student should be able to explain every link in this chain by the end.

## Safety Rules

- Receive-only first. Verify the protocol before transmitting.
- Do not assume 433.92 MHz until confirmed by measurement.
- Use only supported frequencies and comply with RF regulations.
- Preserve the original remote as a fallback.
- Transmissions are periodic with enforced cooldowns.
