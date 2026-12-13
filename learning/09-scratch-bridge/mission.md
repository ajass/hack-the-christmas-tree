# Mission 9: Scratch Bridge (Extra Credit)

**Mission:** Use the Scratch IDE you already know from school to control
a real LED on the ESP32-S3. Press a key in Scratch and a light turns on
across the room.

**After completing this mission, you will have:**
- A Scratch project that controls a real LED over Wi-Fi
- Understanding of how Scratch can talk to external devices via HTTP
- A custom Scratch extension with blocks for "turn LED on" and "turn LED off"
- Understanding of CORS (why web servers need to allow external requests)
- A genuine "show and tell" project for school (Scratch controlling real hardware)

**Time:** ~30 minutes
**Prerequisites:** Mission 3 (Build a Website), TurboWarp Desktop installed

**Note:** This is an optional extra-credit mission. It requires installing
TurboWarp Desktop on a home computer and will not work on a school laptop
that does not allow custom software installation. You do not need this
mission to continue to the radio missions.

---

## What We're Building

1. A slightly updated ESP32 program (adds CORS headers — explained below)
2. A Scratch extension file that adds new blocks to Scratch
3. A Scratch project where pressing keys or clicking sprites turns the
   real LED on and off

## Equipment Needed

- ESP32-S3 N16R8 development board
- USB cable
- One LED and one 220/330 ohm resistor
- Computer with Arduino IDE installed
- Computer with TurboWarp Desktop installed (free download)
- Your home Wi-Fi network
- The ESP32's IP address (from Mission 3)

## Wiring

Same as Missions 1 and 3 — just an LED on GPIO2:

![Wiring Diagram](../assets/wiring-mission-01.svg)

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

| Component | Leg / Pin | Column | Row |
|-----------|-----------|--------|-----|
| Jumper wire from ESP32 G2 | — | col 10 | row A |
| 220Ω resistor | leg 1 | col 10 | row B |
| 220Ω resistor | leg 2 | col 14 | row B |
| LED | anode (+) | col 14 | row C |
| LED | cathode (−) | col 15 | row C |
| Jumper wire from ESP32 GND | — | col 15 | row A |

## Step 1: Update the ESP32 Code

In Mission 3, the ESP32 served a web page. Now we need to add one thing:
**CORS headers**. CORS stands for Cross-Origin Resource Sharing. It is
a security rule that says "who is allowed to talk to this server."

By default, a web server only accepts requests from web pages on the
same device. When Scratch (running on your computer) tries to talk to
the ESP32 (a different device on your network), the ESP32 needs to say
"yes, I allow requests from other devices." That is what CORS headers do.

Open the file `web-led-cors.ino` from this mission's folder. It is the
same as Mission 3's code, plus three new lines that add CORS headers:

```cpp
void sendCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}
```

The `*` means "allow anyone." For a home project on your private Wi-Fi,
this is fine. (In a real product, you would be more specific about who
is allowed.)

1. Change `ssid` and `password` to your Wi-Fi credentials
2. Compile and upload with arduino-cli:
   ```
   arduino-cli compile --fqbn esp32:esp32:esp32s3 web-led-cors.ino
   arduino-cli upload --fqbn esp32:esp32:esp32s3 --port /dev/ttyUSB0 web-led-cors.ino
   ```
3. Open serial monitor (115200 baud)
4. Write down the IP address — you need it for Scratch

## Step 2: Install TurboWarp Desktop

TurboWarp is a free, faster version of Scratch that supports custom
extensions. It looks and works almost exactly like Scratch.

1. Go to https://turbowarp.org/desktop
2. Download the version for your computer (Windows, Mac, or Linux)
3. Install and open it

Why TurboWarp instead of regular Scratch? Regular Scratch (scratch.mit.edu)
does not let you load custom extensions easily. TurboWarp Desktop does,
and it runs on your computer (not in a web browser), so it can talk to
the ESP32 over your Wi-Fi without security warnings.

## Step 3: Load the ESP32 Extension

1. In TurboWarp Desktop, look at the bottom of the blocks palette
2. Click the "Add Extension" button (it looks like a plus sign)
3. Select "Custom Extension"
4. Choose "Load from file"
5. Select `extension.js` from this mission's folder
6. A new category called "ESP32 Tree" appears with red blocks

You should now see three new blocks:

| Block | What It Does |
|-------|-------------|
| `set ESP32 IP address to [192.168.1.100]` | Tells Scratch where the ESP32 is on your network |
| `turn LED on` | Sends a request to the ESP32 to turn the LED on |
| `turn LED off` | Sends a request to the ESP32 to turn the LED off |

## Step 4: Build Your Scratch Project

Now build something fun. Here is a simple project to start with:

**Sprite: Pick any sprite (a light bulb, a cat, a Christmas tree)**

```
when green flag clicked
set ESP32 IP address to [your ESP32 IP address here]
say [I can control real lights!] for 2 seconds

when [space] key pressed
turn LED on
switch costume to [on costume]

when [o] key pressed
turn LED off
switch costume to [off costume]
```

In Scratch blocks, this looks like:

1. **When green flag clicked:**
   - `set ESP32 IP address to [192.168.x.x]`  ← use your real IP
   - `say [I can control real lights!] for 2 seconds`

2. **When space key pressed:**
   - `turn LED on`  ← from the ESP32 Tree category
   - `switch costume to [light-bulb-on]`

3. **When o key pressed:**
   - `turn LED off`  ← from the ESP32 Tree category
   - `switch costume to [light-bulb-off]`

## Step 5: Run It!

1. Click the green flag in TurboWarp
2. The sprite says "I can control real lights!"
3. Press the space bar
4. **The real LED on the ESP32 turns on!**
5. Press the letter O
6. **The real LED turns off!**

You just used Scratch to control something in the real world.

## Science Byte: How Scratch Talks to the ESP32

Here is the full chain of what happens when you press the space bar:

```
1. You press space bar in Scratch
       ↓
2. Scratch runs the "turn LED on" block
       ↓
3. The extension's JavaScript runs fetch('http://[IP]/led/on')
       ↓
4. Your computer sends an HTTP request over Wi-Fi to the ESP32
       ↓
5. The ESP32's web server receives the request for /led/on
       ↓
6. The handleLedOn() function runs: digitalWrite(2, HIGH)
       ↓
7. GPIO2 sends 3.3 volts to the LED
       ↓
8. The LED lights up
```

That is eight steps, but they happen in less than a second. The key
idea: Scratch does not talk to the LED directly. Scratch talks to the
ESP32's web server, and the web server talks to the LED. The web server
is the bridge between the software world (Scratch) and the hardware
world (the LED).

This is the same pattern used by every smart home device, every web
app, and every API on the internet. Something happens in software,
a message gets sent, and something happens in the real world.

## Hands-On Challenge

1. **Add sounds:** Make the sprite play a sound when the LED turns on
   and a different sound when it turns off. Use the `play sound` block.

2. **Add a button sprite:** Draw a big button sprite. When it is
   clicked, turn the LED on. When it is clicked again, turn it off.
   You will need a variable to track whether the LED is on or off
   (just like Mission 2's toggle logic).

3. **Add a second sprite:** Make two sprites — one that turns the LED
   on, one that turns it off. They could be characters having a
   conversation: "Hey, turn the light on!" → LED on → "Now turn it
   off!" → LED off.

4. **Make a disco:** Use a `forever` loop with `turn LED on`, `wait 0.5
   seconds`, `turn LED off`, `wait 0.5 seconds` to make the LED blink
   in a pattern. Add music and costume changes to make a full disco
   scene.

5. **Add a timer:** Use Scratch's timer to turn the LED on for exactly
   3 seconds, then off automatically. This is how a lot of smart home
   lights work.

## What Success Looks Like

- You can press a key in Scratch and the real LED turns on or off
- You understand that Scratch sends an HTTP request to the ESP32
- You can explain the bridge: Scratch → HTTP request → ESP32 → GPIO → LED
- You know what CORS is (at a high level — "permission for other
  devices to talk to this server")
- You can modify the Scratch project to add sounds, costumes, and
  new behaviors

---

## Parent Prep and Troubleshooting

### Before the Session

- Download and install TurboWarp Desktop from https://turbowarp.org/desktop
- Have the ESP32's IP address from Mission 3 ready
- Read through the CORS concept so you can explain it simply if asked
- The extension.js file is in this mission's folder — no download needed

### What is CORS? (Quick explanation for parents)

Web browsers have a security rule: a web page on site A cannot make
requests to site B unless site B explicitly allows it. This prevents
malicious websites from making requests to your bank, your email, etc.

When Scratch (on your computer) tries to send a request to the ESP32
(a different device), the browser would normally block it. Adding CORS
headers to the ESP32's responses tells the browser "I allow requests
from anywhere." Since this is a home project on a private network, this
is safe.

TurboWarp Desktop (the desktop app, not the website) may not enforce
CORS as strictly because it runs as a desktop application rather than
a web page. But adding CORS headers ensures it works everywhere.

### Common Problems

**Blocks don't appear after loading extension**
- Make sure you are using TurboWarp Desktop, not the TurboWarp website
- Try reloading: remove the extension and add it again
- Check the browser console (Tools > Developer Tools > Console) for errors

**LED doesn't respond when pressing blocks**
- Make sure you ran the "set ESP32 IP address" block FIRST. The other
  blocks don't know where the ESP32 is without this.
- Check that the IP address is correct (look at the Serial Monitor)
- Make sure the ESP32 and the computer are on the same Wi-Fi network
- Try opening `http://[IP]/led/on` in a web browser — if the LED turns
  on, the ESP32 is working and the issue is in Scratch/TurboWarp

**"Failed to fetch" error in console**
- The ESP32 is not reachable. Check: is it powered on? Is the IP
  address correct? Are you on the same Wi-Fi network?
- The ESP32 may have gotten a new IP address after being replugged.
  Check the Serial Monitor for the current IP.
- Your router may have AP isolation enabled (prevents Wi-Fi devices
  from talking to each other). Check router settings.

**Scratch project works but is slow**
- Each block sends an HTTP request over Wi-Fi, which takes 100-500ms.
  This is normal. For faster response, you could use WebSockets, but
  that is a more advanced topic.

**Extension loaded but blocks show errors**
- Make sure you are using the latest version of TurboWarp Desktop
- The extension uses `fetch()`, which requires a relatively modern
  version of TurboWarp (2024 or later)

### About Using Scratch at School

If the student uses Scratch at school (scratch.mit.edu), they can
build the project at home in TurboWarp Desktop and then show it at
school. The ESP32 blocks will not work at school (the ESP32 is at
home), but the rest of the project (sprites, sounds, costumes) will
work fine. The student can explain to their teacher and classmates
how they used Scratch to control real hardware over Wi-Fi.

This is a genuine "show and tell" moment — most kids at school only
use Scratch to move sprites on a screen. Using it to control physical
hardware is a significant step up.
