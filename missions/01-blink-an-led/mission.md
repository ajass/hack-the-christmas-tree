# Mission 1: Blink an LED

## Mission and Objective

Make the ESP32 do something visible. In 20 minutes, you will have a
light blinking on and off — your first program running on real hardware.

## What We're Building

A tiny program that turns an LED on, waits, turns it off, waits, and
repeats forever. This is the "Hello World" of electronics.

## Equipment Needed

- HiLetgo ESP-WROOM-32 (ESP32 ESP-32S) development board
- USB cable (data-capable)
- Computer with Arduino IDE installed
- One LED (any color) and one 220 or 330 ohm resistor

An external LED is recommended even if your board has an onboard LED,
because the HiLetgo board's onboard LED (if present) is inconsistently
wired across batches. Wire the external LED so you know exactly what
you are controlling.

## Wiring

**Option A: Onboard LED (quick test only)**

Some HiLetgo ESP32 boards have a small LED connected to GPIO2, but this
is inconsistent across batches. If you see a small LED on your board
light up when you upload, it may be on GPIO2. You can test with it, but
for reliable results, use the external LED below.

**Option B: External LED (recommended)**

```
  MISSION 1 WIRING — Blink an LED

  Circuit (how electricity flows):

  ESP32              220Ω resistor              LED
  G2  ●────────────[leg1 /\/\/\ leg2]──────────(+) long leg
                                                      │
  GND ●──────────────────────────────────────(-) short leg


  Breadboard placement (where each leg goes):

       column →     4         5          6

   row a    G2 wire     ·       GND wire         ← jumper wires from ESP32
   row b       ·        ·          ·
   row c   R leg 1   R leg 2       ·             ← 220Ω resistor (2 legs, 2 columns)
   row d      ·      LED (+)    LED (-)          ← LED (long leg + short leg)
   row e       ·        ·          ·
              ═══════════════════════════════════════ center gap
   row f       ·        ·          ·
   row g       ·        ·          ·

   (+) rail: empty     (-) rail: empty


  How the breadboard connects things internally:

   Each column of 5 holes is connected top-to-bottom (within the same half).
   The center gap separates the top half (rows a-e) from the bottom half (rows f-j).

   col 4:  G2 wire [row a]  ←──connected──→  R leg 1 [row c]
   col 5:  R leg 2 [row c]  ←──connected──→  LED (+) [row d]
   col 6:  LED (-) [row d]  ←──connected──→  GND wire [row a]

   Flow: G2 → col 4 → resistor → col 5 → LED(+) → LED(-) → col 6 → GND
```

Full wiring details: [04-wiring-guide.md](../../04-wiring-guide.md)

## Code

Open Arduino IDE, create a new sketch, and type this in. Do not copy-paste
— typing it yourself helps you understand each line.

```cpp
// Mission 1: Blink an LED
// This is a comment. The computer ignores it.
// We write comments to explain what the code does.

// We are using pin 2 for our LED.
// On most ESP32 boards, pin 2 has a built-in LED.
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

1. Plug the ESP32 into your computer with the USB cable.
2. In Arduino IDE:
   - Tools > Board > ESP32 Arduino > "DOIT ESP32 DEVKIT V1"
     (this is the standard board package entry for 38-pin ESP32 boards
     like the HiLetgo; "ESP32 Dev Module" also works)
   - Tools > Port > select your ESP32's port
3. Click the Upload button (the right arrow at the top).
4. Watch the bottom of the window for "Connecting..." then "Uploading..."
5. When it says "Done uploading," your LED should start blinking.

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

- Install Arduino IDE and ESP32 board support (see [05-technical-notes.md](../../05-technical-notes.md))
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
- The onboard LED on some boards is on GPIO2, on others it's not
  connected to any GPIO. Try GPIO25 if GPIO2 doesn't work.

**Compilation errors**
- "esp32.h not found": the board package isn't installed. Install it
  via Tools > Board > Board Manager.
- "Semicolon expected": a missing `;` at the end of a line. The error
  message tells you the line number.
