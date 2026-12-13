# Mission 2: Button Controller

**Mission:** Use a physical button to control an LED. Learn about digital
inputs, conditions, and reading the state of a button.

**After completing this mission, you will have:**
- A button that controls an LED (press-and-hold mode and toggle mode)
- Understanding of `digitalRead()`, `INPUT_PULLUP`, and why pressed = LOW
- Understanding of `if`/`else` conditions and the `==` operator
- A working toggle switch with debouncing
- Ability to read debug messages in the serial monitor

**Time:** ~25 minutes
**Prerequisites:** Mission 1 (Blink an LED)

---

## What We're Building

A program where pressing a button turns an LED on, and releasing it
turns the LED off. Then we will modify it so the button toggles the LED
on and off with each press — like a light switch.

## Equipment Needed

- ESP32-S3 N16R8 development board
- USB cable
- One LED and one 220/330 ohm resistor
- One push button (tactile switch)
- Breadboard and 2-3 jumper wires

## Wiring

![Mission 2 Wiring Diagram](../assets/wiring-mission-02.svg)

Your LED circuit from Mission 1 stays put. Just add the button:

```mermaid
flowchart LR
    subgraph MCU ["ESP32"]
        direction TB
        ESP_G5["G5 (GPIO5)"]
        ESP_GND["GND"]
    end

    subgraph BB ["Breadboard"]
        direction TB
        BTN1{{"Tactile Button<br/>top pins: col 20/22 row C<br/>bottom pins: col 20/22 row F<br/>(straddles center gap)"}}
        BB_GND["GND Rail (−)"]
    end

    ESP_G5 -->|"green wire<br/>→ col 20 row A"| BTN1
    BTN1 -->|"black wire<br/>col 20 row H → GND rail"| BB_GND
    BB_GND ---|"black wire"| ESP_GND

    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 1 stroke:#212121,stroke-width:2px
    linkStyle 2 stroke:#212121,stroke-width:2px
```

Breadboard placement (button only — LED circuit stays from Mission 1):

| Component | Pin | Column | Row | Notes |
|-----------|-----|--------|-----|-------|
| Jumper wire from ESP32 G5 | — | col 20 | row A | top half |
| Button | top-left | col 20 | row C | top half |
| Button | top-right | col 22 | row C | internally paired with top-left |
| Button | bottom-left | col 20 | row F | bottom half |
| Button | bottom-right | col 22 | row F | internally paired with bottom-left |
| Jumper wire from ESP32 GND | — | col 20 | row H | bottom half |

The button straddles the center gap. Top pins (row c) and bottom pins
(row f) are in the same columns but separated by the gap. Pressing the
button bridges them. With `INPUT_PULLUP`: not pressed = HIGH, pressed = LOW.

Full wiring details: [04-wiring-guide.md](../../04-wiring-guide.md)

## Code: Version 1 — Press to Light

```cpp
// Mission 2: Button Controller (Version 1)
// Press the button to turn the LED on. Release to turn it off.

int ledPin = 2;       // LED on GPIO2
int buttonPin = 5;    // Button on GPIO5

void setup() {
  pinMode(ledPin, OUTPUT);        // LED is an output
  pinMode(buttonPin, INPUT_PULLUP); // Button is an input with pullup

  // Start the serial monitor so we can print debug messages
  Serial.begin(115200);
}

void loop() {
  // Read the button state
  // With INPUT_PULLUP: LOW means pressed, HIGH means not pressed
  int buttonState = digitalRead(buttonPin);

  // If the button is pressed (LOW), turn LED on
  // Otherwise, turn LED off
  if (buttonState == LOW) {
    digitalWrite(ledPin, HIGH);   // LED on
    Serial.println("Button pressed - LED ON");
  } else {
    digitalWrite(ledPin, LOW);    // LED off
    Serial.println("Button not pressed - LED OFF");
  }

  // Small delay so we don't print too fast
  delay(100);
}
```

## Code Walkthrough

New concepts since Mission 1:

| Arduino C++ | Scratch Equivalent | What It Does |
|-------------|-------------------|--------------|
| `pinMode(pin, INPUT_PULLUP)` | — | Sets the pin to read input. Pullup means the pin is HIGH by default, and goes LOW when the button connects it to ground. |
| `digitalRead(pin)` | "sensor value" block | Reads whether the pin is HIGH or LOW right now |
| `if (condition) { } else { }` | "if / else" block | Does one thing if the condition is true, another if false |
| `==` | `=` in Scratch conditions | Compares two values. Note the DOUBLE equals sign. |
| `Serial.begin(115200)` | — | Opens a connection to the computer for text messages |
| `Serial.println("text")` | "say" block | Sends text to the computer's Serial Monitor |

### Why INPUT_PULLUP?

This is a tricky concept. With `INPUT_PULLUP`:

- The ESP32 internally connects the pin to 3.3V through a resistor
- When the button is NOT pressed, the pin reads HIGH (3.3V)
- When the button IS pressed, it connects the pin to GND, so it reads LOW (0V)

This means pressed = LOW, not pressed = HIGH. It feels backwards, but
it saves us from needing an external resistor and is the standard way
to wire buttons in Arduino.

### Watch the Serial Monitor

Open Tools > Serial Monitor in Arduino IDE. Set the baud rate to 115200
(the dropdown at the bottom right of the Serial Monitor window). You
should see messages printing every 100 milliseconds, changing when you
press the button.

## Code: Version 2 — Toggle Switch

Version 1 is like a doorbell — hold it and the light is on, let go and
it's off. Now let's make it a light switch: press once to turn on,
press again to turn off.

```cpp
// Mission 2: Button Controller (Version 2)
// Press the button to toggle the LED on and off.

int ledPin = 2;
int buttonPin = 5;

// We need a variable to remember if the LED is on or off.
// In Scratch, this is like a variable you set with "set [variable] to [value]".
bool ledOn = false;      // Start with LED off

// We also need to remember the button's previous state
// so we only react when the button CHANGES, not every time loop() runs.
bool lastButtonState = HIGH;  // Not pressed (HIGH with pullup)
bool currentButtonState = HIGH;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(115200);
}

void loop() {
  // Read the button
  currentButtonState = digitalRead(buttonPin);

  // Check if the button was just pressed
  // "Just pressed" means: it is LOW now, but it was HIGH before
  if (currentButtonState == LOW && lastButtonState == HIGH) {
    // The button was just pressed!

    // Toggle the LED: if it's on, turn it off. If it's off, turn it on.
    if (ledOn == true) {
      ledOn = false;
      digitalWrite(ledPin, LOW);
      Serial.println("Toggled - LED OFF");
    } else {
      ledOn = true;
      digitalWrite(ledPin, HIGH);
      Serial.println("Toggled - LED ON");
    }

    // Wait a tiny bit to avoid "bouncing" (the button might rapidly
    // connect and disconnect a few times when pressed)
    delay(50);
  }

  // Remember the current state for next time
  lastButtonState = currentButtonState;
}
```

## Code Walkthrough: New Concepts in Version 2

| Concept | Scratch Equivalent | What It Does |
|---------|-------------------|--------------|
| `bool` variable | Boolean variable | Stores true or false |
| `&&` | "and" in conditions | Both conditions must be true |
| Toggle logic | — | If on, turn off. If off, turn on. This is one of the most common patterns in programming. |
| `lastButtonState` | — | Remembering the previous state lets us detect *changes* instead of *states*. We only act when the button goes from not-pressed to pressed. |
| `delay(50)` for debouncing | — | Physical buttons "bounce" — they rapidly make and break contact a few times in the first few milliseconds. A small delay after detecting a press prevents multiple triggers from one press. |

## Science Byte: Debouncing

When you press a physical button, the metal contacts inside don't touch
perfectly cleanly. They bounce apart and together a few times in the
first 5-10 milliseconds, like a ball dropped on the floor. To the ESP32,
this looks like several rapid presses.

This is called "bouncing" and it is a real engineering problem in every
device with physical buttons. Your computer keyboard and mouse controller
chip both have debouncing built in. In our code, we handle it with a
simple `delay(50)` after detecting a press — we ignore any changes for
50 milliseconds.

In professional electronics, debouncing is sometimes done with a capacitor
(a tiny electronic component that smooths out rapid voltage changes).
But software debouncing is easier and costs nothing.

## Hands-On Challenge

1. **Two buttons, two LEDs:** Add a second button on GPIO6 and a second
   LED on GPIO7. Make each button control its own LED.
2. **Different behaviors:** Make the button do something other than toggle.
   For example: each press makes the LED blink faster. You will need an
   `int` variable for the blink speed instead of a `bool`.
3. **Count presses:** Add a counter variable. Each press increases it by 1.
   Print the count to the Serial Monitor. See if you can make it reset to
   0 after reaching 10.

## What Success Looks Like

- Pressing the button changes the LED state (Version 1: hold to light, Version 2: toggle)
- You can read button state with `digitalRead()` and understand that
  pressed = LOW with INPUT_PULLUP
- You understand if/else conditions and can explain what `==` does
- You can explain why we need to track `lastButtonState` to detect changes
- You know what button bouncing is and why we debounce

---

## Parent Prep and Troubleshooting

### Before the Session

- Read through both code versions so you understand the toggle logic
- Have a breadboard, button, LED, and resistors ready
- The toggle/debounce logic in Version 2 is the hardest concept so far.
  If the student struggles, stick with Version 1 and come back to Version 2 later.

### Common Problems

**Button doesn't respond**
- Check button wiring. Tactile switches have 4 pins; opposite pairs are
  internally connected. If you wire to two pins on the same side, the
  button is always connected (or never connected).
- Verify GPIO5 and GND connections.
- Open Serial Monitor to see if `digitalRead` is changing at all.

**LED toggles randomly / multiple toggles per press**
- Debouncing issue. Increase the `delay(50)` to `delay(100)` or `delay(200)`.
- Make sure the `lastButtonState` update is OUTSIDE the if block (it should
  run every loop, not just when the button is pressed).

**Serial Monitor shows garbage characters**
- Baud rate mismatch. Make sure Serial Monitor is set to 115200 to match
  `Serial.begin(115200)`.
