# Mission Roadmap

The project is broken into short missions. Each one builds on the last and
produces something you can see, touch, or show someone. Missions can be
reordered or combined if it gets to an exciting result sooner.

## Phase 1: Make It Work (LED + Web)

These missions get something happening fast, without any radio yet.

| # | Mission | What You Build | Time | Key Concept |
|---|---------|---------------|------|-------------|
| 1 | **Blink an LED** | ESP32 blinks an LED | 20 min | Arduino setup, GPIO, loops |
| 2 | **Button Controller** | Physical button controls an LED | 25 min | Digital input, conditions, events |
| 3 | **Build a Website** | ESP32 hosts a webpage with buttons that control the LED | 35 min | Web server, HTML, HTTP requests |

After Phase 1, the student has a phone-controllable LED. That is the same
architecture the final Christmas tree controller uses -- just swapping the
LED for a radio command.

## Phase 2: Meet the Radio (Receive)

These missions connect the CC1101 and start listening to the real remote.

| # | Mission | What You Build | Time | Key Concept |
|---|---------|---------------|------|-------------|
| 4 | **Meet the Radio** | Connect CC1101, detect when the remote transmits | 30 min | SPI, RF basics, the CC1101 |
| 5 | **Spy on the Signal** | Capture and view the remote's raw signal data | 35 min | Signal capture, serial monitor |
| 6 | **Crack the Code** | Compare buttons, figure out the encoding | 35 min | Pattern matching, binary data |

After Phase 2, the student understands what the remote is saying.

## Phase 3: Take Control (Transmit)

These missions reproduce the remote's signals and control the tree.

| # | Mission | What You Build | Time | Key Concept |
|---|---------|---------------|------|-------------|
| 7 | **Become the Remote** | CC1101 reproduces a captured command | 30 min | RF transmission, signal replay |
| 8 | **Take Control** | Webpage buttons send RF commands to the tree | 40 min | Full pipeline: button to radio to tree |

After Phase 3, the Christmas tree controller is working.

## Phase 4: Expand (Optional / Extra Credit)

These missions are optional. Do them in any order, or skip them entirely.

| # | Mission | What You Build | Time | Key Concept |
|---|---------|---------------|------|-------------|
| 9 | **Scratch Bridge** (Extra Credit) | Use the Scratch IDE to control the real LED via the ESP32 web server | 30 min | HTTP APIs, CORS, Scratch extensions |
| 10 | **Access Point Mode** | ESP32 creates its own Wi-Fi network | 25 min | AP mode, standalone operation |
| 11 | **Add More Buttons** | Map every remote function to the webpage | 30 min | Protocol reverse-engineering |
| 12 | **Status Dashboard** | Show device status and connection info | 25 min | Dynamic web content |

Mission 9 (Scratch Bridge) can be done anytime after Mission 3. It requires
installing TurboWarp Desktop on a home computer -- it will not work on a
school laptop that does not allow custom software installation.

## The Full Chain (What the Student Learns)

```
Phone browser
    |
    v  (HTTP request over Wi-Fi)
ESP32 web server
    |
    v  (C++ function runs)
CC1101 over SPI
    |
    v  (433.92 MHz radio signal)
Christmas tree receiver
    |
    v
Lights on!
```

The student should be able to explain every link in this chain by the end.
