# Technical Notes: Prerequisites and Uncertainties

## Prerequisites (Before Mission 1)

### Software Setup (Parent does this before the first session)

1. **Install Arduino IDE 2.x** from https://www.arduino.cc/en/software
2. **Add ESP32 board support:**
   - Open Arduino IDE > File > Preferences
   - Add this URL to "Additional Board Manager URLs":
     `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Tools > Board > Board Manager > search "esp32" > install "ESP32 by Espressif Systems"
3. **Install the CC1101 library** (needed from Mission 4 onward):
   - Tools > Manage Libraries > search "SmartRC CC1101" > install
4. **Install USB drivers** if needed:
   - Most HiLetgo ESP32 boards use CP2102 or CH340 USB-to-UART bridge
   - macOS and Linux usually have these built in
   - Windows may need drivers from Silicon Labs (CP2102) or WCH (CH340)
5. **Select the board:**
   - Tools > Board > ESP32 Arduino > "DOIT ESP32 DEVKIT V1"
     (standard for 38-pin ESP32 boards like the HiLetgo; "ESP32 Dev Module"
     also works)
   - Tools > Port > select the COM port (Windows) or /dev/ttyUSB0
     or /dev/tty.usbserial-* (macOS/Linux)

### Hardware Check

- Plug in the ESP32 via USB. The 5V power LED should light up.
- If the board doesn't appear as a serial port, try a different USB cable
  (some are charge-only) or install USB drivers.

## Technical Uncertainties

These are things we know we don't know yet. The project is designed to
discover them experimentally rather than assume answers.

### 1. RF Protocol Details

**What we know (from FCC ID 2AISHYLM-M2):**
- Frequency: 433.92 MHz (confirmed by FCC filing)
- Rule part: 15.231 (periodic operation, 403-470 MHz)
- Device type: LED Controller
- Manufacturer: Silver Beauty Electronic

**What we don't know yet (will discover in Missions 5-6):**
- Modulation type (likely OOK/ASK, but must verify)
- Encoding scheme (Manchester, PT2262-style, custom?)
- Packet structure (preamble, sync word, data, checksum?)
- Whether each button sends a fixed code or a rolling code
- Number of bits per transmission
- If there is a fixed device address or if all remotes use the same code

**How we'll find out:**
- Mission 5: Capture raw signal data and look at timing
- Mission 6: Compare multiple button presses to find patterns
- The Flipper Zero community has .sub files for this FCC ID, which could
  serve as a reference if we get stuck. But the educational value is in
  discovering it ourselves first.

**Risk:** If the remote uses a rolling code (code changes each press),
simple replay won't work. This is unlikely for a cheap Christmas tree
remote (they almost always use fixed codes), but it's a possibility to
be aware of.

### 2. CC1101 Module Quality

Cheap CC1101 modules from common suppliers sometimes have significant
crystal oscillator drift (20-30 ppm), which can cause the module to
transmit or receive slightly off-frequency. This manifests as poor range
or failed reception even when wiring is correct.

**Mitigation:** The SmartRC library V3.0.2 includes a calibration tool.
If reception is flaky, calibration using an SDR (if available) can fix it.
Without an SDR, we may need to try frequency offsets manually.

### 3. Signal Capture Granularity

The SmartRC library's `ReceiveData()` returns packet data, but the CC1101's
raw capture mode may or may not give us the timing-level detail needed to
understand the encoding. We may need to:

- Use the library's built-in receive mode first
- Fall back to GDO0 interrupt-based timing capture if we need raw
  pulse-width data
- Possibly use the `RCSwitch` library alongside SmartRC for protocol
  decoding of common 433.92 MHz remote formats

### 4. ESP32 Web Server Stability

The Arduino `WebServer` library handles one client at a time. For this
project that's fine — only one person controls the tree at a time. But
if the page is left open and multiple rapid requests are made, the server
may occasionally drop a request. This is a known limitation and not a
problem for the use case.

### 5. Power Supply

The ESP32 can power the CC1101 from its 3.3V pin, but the CC1101
draws up to ~30 mA during transmission. Combined with the ESP32's Wi-Fi
(~80-120 mA peaks), the total is within USB power limits (~500 mA). No
external power supply should be needed.

## Radio Regulations (US)

- The CC1101 at 433.92 MHz operates under FCC Part 15.231 (periodic
  operation) and Part 15.209 (general radiated emissions)
- Maximum transmission power is limited; the CC1101 module with its
  SMA antenna is designed to stay within these limits
- Transmissions must be periodic (not continuous) — our code enforces
  this with transmit cooldowns
- We are reproducing commands from a device that is already FCC-certified
  (the original remote), operating within its authorized parameters
- This project is for educational purposes and personal use

## References

- ESP32 DevKitC V4 User Guide: https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/user_guide.html
- ESP32 Pinout Reference (Random Nerd Tutorials): https://randomnerdtutorials.com/esp32-pinout-reference-gpios/
- ESP32 Datasheet: https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf
- SmartRC-CC1101-Driver-Lib: https://github.com/LSatan/SmartRC-CC1101-Driver-Lib
- FCC ID 2AISHYLM-M2: https://fccid.io/2AISHYLM-M2
