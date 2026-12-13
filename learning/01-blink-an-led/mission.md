# Mission 1: Blink an LED

**Mission:** Make the ESP32-S3 do something visible. Write your first
program, upload it to real hardware, and see a light blink.

**After completing this mission, you will have:**
- An LED that blinks on and off at a steady rate, running on the ESP32-S3
- A working arduino-cli compile and upload workflow on your computer
- Understanding of `setup()`, `loop()`, `pinMode()`, `digitalWrite()`, and `delay()`
- The ability to change the blink speed by editing code

**Time:** ~20 minutes
**Prerequisites:** Development environment set up (see [05-dev-environment.md](../../05-dev-environment.md))

---

## What We're Building

A tiny program that turns an LED on, waits, turns it off, waits, and
repeats forever. This is the "Hello World" of electronics.

## Equipment Needed

- ESP32-S3 N16R8 development board
- USB-C cable (data-capable, for the COM port)
- Computer with arduino-cli installed
- One LED (any color) and one 220 or 330 ohm resistor

An external LED is recommended even if your board has an onboard LED,
because the ESP32-S3 DevKitC's onboard LED is an addressable RGB LED
(WS2812 on GPIO48) that requires a special library. Wire the external
LED to GPIO2 for simple on/off control.

## Wiring

**Option A: Onboard LED (not recommended on S3)**

The ESP32-S3 DevKitC has an addressable RGB LED (WS2812) on GPIO48,
not a simple LED. It requires a NeoPixel library and is harder to use
for this first mission. Use the external LED on GPIO2 instead.

**Option B: External LED (recommended)**

![Mission 1 Wiring Diagram](../assets/wiring-mission-01.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32"]
        direction TB
        ESP_G2["G2 (GPIO2)"]
        ESP_GND["GND"]
    end

    subgraph BB ["Breadboard"]
        direction TB
        R1(["220Ω Resistor<br/>leg 1: col 10 row B<br/>leg 2: col 14 row B"])
        LED1{{"LED<br/>+ anode: col 14 row C<br/>− cathode: col 15 row C"}}
        BB_GND["GND Rail (−)"]
    end

    ESP_G2 -->|"green wire<br/>→ col 10 row A"| R1
    R1 --- LED1
    LED1 -->|"black wire<br/>col 15 → GND rail"| BB_GND
    BB_GND ---|"black wire"| ESP_GND

    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 2 stroke:#212121,stroke-width:2px
    linkStyle 3 stroke:#212121,stroke-width:2px
```

Breadboard placement (top half, all in same row group):

| Component | Leg / Pin | Column | Row |
|-----------|-----------|--------|-----|
| Jumper wire from ESP32 G2 | — | col 10 | row A |
| 220Ω resistor | leg 1 | col 10 | row B |
| 220Ω resistor | leg 2 | col 14 | row B |
| LED | anode (+) | col 14 | row C |
| LED | cathode (−) | col 15 | row C |
| Jumper wire from ESP32 GND | — | col 15 | row A |

Holes in the same column are connected internally. The center gap is not
used — everything fits in the top half.

Flow: G2 → col 4 → resistor → col 5 → LED(+) → LED(−) → col 6 → GND

Full wiring details: [04-wiring-guide.md](../../04-wiring-guide.md)

## Code

Open Arduino IDE, create a new sketch, and type this in. Do not copy-paste
— typing it yourself helps you understand each line.

```cpp
// Mission 1: Blink an LED
// This is a comment. The computer ignores it.
// We write comments to explain what the code does.

// We are using pin 2 for our LED.
// We are using pin 2 for our LED (GPIO2 on the ESP32-S3).
int ledPin = 2;

// setup() runs ONE time when the board starts.
// In Scratch, this is like the "when green flag clicked" block.
void setup() {
  // Tell the ESP32 that pin 2 is an OUTPUT.
  // OUTPUT means we want to send electricity OUT to the LED.
  pinMode(ledPin, OUTPUT);
}

// loop() runs over and over forever.
// In Scratch, this is like a "forever" block.
void loop() {
  // Turn the LED ON by sending electricity to the pin.
  digitalWrite(ledPin, HIGH);

  // Wait for 1000 milliseconds (1 second).
  // In Scratch, this is the "wait 1 seconds" block.
  delay(1000);

  // Turn the LED OFF by stopping the electricity.
  digitalWrite(ledPin, LOW);

  // Wait another second.
  delay(1000);
}
```

## Code Walkthrough

Here is what each piece does, mapped to Scratch concepts you already know:

| Arduino C++ | Scratch Equivalent | What It Does |
|-------------|-------------------|--------------|
| `int ledPin = 2;` | "Make a variable" | Creates a variable named `ledPin` and stores the number 2 in it |
| `void setup()` | "When green flag clicked" | Runs once at the start |
| `void loop()` | "Forever" block | Repeats everything inside it |
| `pinMode(ledPin, OUTPUT)` | — | Tells the pin to send power out |
| `digitalWrite(ledPin, HIGH)` | — | Turns the pin ON (sends 3.3V out) |
| `digitalWrite(ledPin, LOW)` | — | Turns the pin OFF (0V) |
| `delay(1000)` | "Wait 1 seconds" | Pauses for 1000 milliseconds = 1 second |

The big difference from Scratch: in C++, every statement ends with a
semicolon `;`. Forget it and the code won't compile. The error message
will tell you which line is missing it.

## Upload It

1. Plug the ESP32-S3 into your computer with a USB-C cable (COM port).
2. Compile and upload from the command line:
   ```
   arduino-cli compile --fqbn esp32:esp32:esp32s3 blink.ino
   arduino-cli upload --fqbn esp32:esp32:esp32s3 --port /dev/ttyUSB0 blink.ino
   ```
   Or use the compile.sh script: `./compile.sh /dev/ttyUSB0 learning/01-blink-an-led/blink.ino`
3. Watch the serial output for upload progress.
4. When it says "Done uploading," your LED should start blinking.

## Science Byte: GPIO and Digital Signals

The ESP32 has GPIO pins (General Purpose Input/Output). Each pin can be
set to OUTPUT (send electricity) or INPUT (read electricity).

When you call `digitalWrite(pin, HIGH)`, the ESP32 connects that pin to
3.3 volts. When you call `digitalWrite(pin, LOW)`, it connects the pin
to 0 volts (ground). The LED is a one-way street for electricity — it
lights up when current flows through it in the right direction.

A digital signal has only two states: HIGH and LOW. On and off. 1 and 0.
This is the same binary that all computers use internally. Every photo,
song, and website is ultimately just millions of HIGHs and LOWs.

## Hands-On Challenge

Change the blink pattern. Try these:

1. **Fast blink:** Change both `delay()` values to 100. What happens?
2. **Heartbeat:** Make a pattern like on-off-on-off-long-pause that looks
   like a heartbeat. Hint: you need more `digitalWrite` and `delay` lines
   inside `loop()`.
3. **SOS:** Blink the Morse code for SOS (three short, three long, three
   short). This is a real pattern used by ships and hikers in trouble.

## What Success Looks Like

- An LED is blinking on and off at a steady 1-second rate.
- You can change the blink speed by editing the `delay()` numbers.
- You understand that `setup()` runs once and `loop()` runs forever.
- You can explain that `HIGH` means "electricity on" and `LOW` means "off."

---

## Parent Prep and Troubleshooting

### Before the Session

- Install arduino-cli and ESP32-S3 board support (see [05-dev-environment.md](../../05-dev-environment.md))
- Test that the ESP32 shows up as a serial port when plugged in
- Test that you can upload a blank sketch (just `void setup(){} void loop(){}`)
- Have the ESP32 board package already installed — this is a large download
  and will kill the 20-minute mission time if done during the session

### Common Problems

**"Board not found" / no port available**
- USB cable is charge-only. Try a different one.
- USB drivers not installed (CP2102 or CH340). See technical notes.
- On Linux, the user may need to be in the `dialout` group:
  `sudo usermod -a -G dialout $USER` then log out and back in.

**"Failed to connect to ESP32" during upload**
- Hold the BOOT button on the ESP32 while uploading, release when it
  says "Connecting..."
- Some boards need this; others don't. It depends on the auto-program
  circuit on the board.

**LED not blinking but upload succeeded**
- Check the upload actually finished (look for "Done uploading" at the bottom)
- If using an external LED, check the polarity (long leg = positive)
- The onboard RGB LED on the S3 DevKitC is a WS2812 on GPIO48, not a
  simple LED. Use the external LED on GPIO2 for this mission.

**Compilation errors**
- "esp32.h not found": the board package isn't installed. Install it
  via Tools > Board > Board Manager.
- "Semicolon expected": a missing `;` at the end of a line. The error
  message tells you the line number.
