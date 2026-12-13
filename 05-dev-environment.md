# Development Environment Setup (Arch Linux)

## Overview

This project uses arduino-cli on Arch Linux for command-line firmware
development. No Arduino IDE GUI is required. The ESP32-S3 is flashed
over USB via the COM port (USB-to-UART bridge).

## Step 1: Install arduino-cli

```bash
sudo pacman -S arduino-cli esptool
```

esptool is the low-level Espressif flash tool. It serves as a fallback
when arduino-cli's built-in uploader has issues, and provides better
error messages for bootloader/connectivity problems.

## Step 2: Configure User Serial Access

The ESP32-S3's COM port enumerates as a serial device. Your user needs
read/write access.

Create a udev rule:

```bash
sudo tee /etc/udev/rules.d/01-ttyusb.rules << 'EOF'
ACTION!="remove", SUBSYSTEMS=="usb-serial", TAG+="uaccess"
ACTION!="remove", SUBSYSTEMS=="tty", TAG+="uaccess"
EOF
```

This grants the active user access to serial devices without needing
to add yourself to a group or chmod the device every time.

Reload udev:

```bash
sudo udevadm control --reload-rules
sudo udevadm trigger
```

## Step 3: Add ESP32 Board Support

```bash
arduino-cli config init
arduino-cli config add board_manager.additional_urls \
  https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32
```

## Step 4: Verify ESP32-S3 Board Selection

List available ESP32-S3 boards:

```bash
arduino-cli board listall esp32s3
```

The FQBN for a generic ESP32-S3 dev board is:

```
esp32:esp32:esp32s3
```

For the N16R8 specifically, you may need to set flash and PSRAM options.
The typical compile command is:

```bash
arduino-cli compile \
  --fqbn esp32:esp32:esp32s3 \
  --board-options "FlashMode=qio,FlashSize=16M,PsramSize=8M,PartitionScheme=default" \
  firmware/01-rf-detect/rf-detect.ino
```

## Step 5: Install Libraries

```bash
arduino-cli lib install RadioLib
arduino-cli lib install PubSubClient
```

For ESPAsyncWebServer (not in the Library Manager):

```bash
cd ~/Arduino/libraries
git clone https://github.com/me-no-dev/ESPAsyncWebServer.git
git clone https://github.com/me-no-dev/AsyncTCP.git
```

ArduinoOTA is bundled with the ESP32 Arduino core — no separate install needed.

## Step 6: Detect the Board

Plug in the ESP32-S3 via the COM port (USB-C). Run:

```bash
arduino-cli board list
```

You should see something like:

```
Port         Protocol Type      Board Name       FQBN
/dev/ttyUSB0 serial   Serial Port (USB) Unknown
```

Or it may appear as `/dev/ttyACM0` depending on the USB-to-UART chip
(CP2102 → ttyUSB, CH340 → ttyUSB, native CDC → ttyACM).

If the board does not appear:
1. Try a different USB-C cable (some are charge-only)
2. Run `dmesg | tail -20` to check kernel messages
3. Load the `cdc_acm` module if needed: `sudo modprobe cdc_acm`
4. Check for `brltty` conflicts: `sudo systemctl stop brltty` if it grabs the port

## Step 7: Flash the Board

```bash
arduino-cli upload \
  --fqbn esp32:esp32:esp32s3 \
  --port /dev/ttyUSB0 \
  --board-options "FlashMode=qio,FlashSize=16M,PsramSize=8M,PartitionScheme=default" \
  firmware/01-rf-detect/rf-detect.ino
```

### Bootloader Mode

If the upload fails with "Failed to connect" or "Invalid head of packet":

1. Hold BOOT (GPIO0 to GND)
2. Press and release EN/RST
3. Keep holding BOOT until the flasher connects
4. Release BOOT

If using esptool directly:

```bash
esptool.py --port /dev/ttyUSB0 --baud 460800 write_flash 0x0 firmware.bin
```

### Linux HUPCL Issue

Linux may assert RTS by default when opening a serial port, holding the
ESP32-S3 in reset. If uploads fail after the board is detected:

```bash
sudo stty -F /dev/ttyUSB0 -hupcl
```

## Step 8: Monitor Serial Output

```bash
arduino-cli monitor --port /dev/ttyUSB0 --config baudrate=115200
```

Or use screen/pyserial directly:

```bash
python3 -m serial.tools.miniterm /dev/ttyUSB0 115200
```

## Project Configuration File

Create a `compile.sh` script in the project root to standardize builds:

```bash
#!/bin/bash
FQBN="esp32:esp32:esp32s3"
OPTS="FlashMode=qio,FlashSize=16M,PsramSize=8M,PartitionScheme=default"
PORT="${1:-/dev/ttyUSB0}"
SKETCH="${2:-firmware/01-rf-detect/rf-detect.ino}"

arduino-cli compile --fqbn "$FQBN" --board-options "$OPTS" "$SKETCH" && \
arduino-cli upload --fqbn "$FQBN" --port "$PORT" --board-options "$OPTS" "$SKETCH"
```

## Hermes AI Agent Workflow

The Hermes agent can handle the full development cycle:

1. **Detect**: `arduino-cli board list` to find the connected ESP32-S3
2. **Develop**: Write/modify firmware source files
3. **Compile**: `arduino-cli compile` to check for errors
4. **Flash**: `arduino-cli upload` over USB
5. **Monitor**: `arduino-cli monitor` to read serial diagnostics
6. **Troubleshoot**: Read error output, adjust code, recompile, reflash
7. **OTA**: Once WiFi is configured, push updates wirelessly
8. **Verify**: Confirm firmware behavior through serial output and HA entity state

## References

- arduino-cli docs: https://arduino.github.io/arduino-cli/
- ESP32 Arduino core: https://github.com/espressif/arduino-esp32
- RadioLib docs: https://jgromes.github.io/RadioLib/
- ArchWiki Arduino: https://wiki.archlinux.org/title/Arduino
- ArchWiki ESP32: https://wiki.archlinux.org/title/ESP32
