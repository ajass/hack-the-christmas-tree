# Mission 3: Build a Website

## Mission and Objective

Turn the ESP32 into a web server. Control the LED from a phone, tablet,
or computer using a web browser. In 35 minutes, you will have a real
website running on a microcontroller.

This is the mission where everything clicks. After this, you understand
how the internet works at a basic level — and you are one step away from
controlling the Christmas tree the same way.

## What We're Building

An ESP32 program that:
1. Connects to your home Wi-Fi
2. Starts a web server
3. Serves a web page with two buttons: ON and OFF
4. When you tap a button in your browser, the LED turns on or off

## Equipment Needed

- HiLetgo ESP-WROOM-32 (ESP32 ESP-32S) development board
- USB cable
- One LED and one 220/330 ohm resistor
- Your home Wi-Fi network name and password
- A phone, tablet, or computer on the same Wi-Fi network

## Wiring

Same as Mission 1 — just an LED on GPIO2:

![Wiring Diagram](../assets/wiring-mission-01.svg)

```mermaid
flowchart LR
    subgraph MCU ["ESP32 DevKit (HiLetgo ESP-WROOM-32)"]
        direction TB
        ESP_G2["G2 (GPIO2)"]
        ESP_GND["GND"]
    end

    subgraph BB ["Solderless Breadboard"]
        direction TB
        subgraph Rails ["Power Rails"]
            BB_GND["(−) Blue Ground Rail"]
        end
        subgraph Rows ["Terminal Strips"]
            BB_R10A["Row 10A"]
            R1(["220Ω Resistor<br/>(Row 10B → Row 14B)"])
            BB_R14A["Row 14A"]
            LED1{{"LED<br/>Anode (+) Row 14C<br/>cathode (−) Row 15C"}}
            BB_R15A["Row 15A"]
        end
    end

    %% Jumper Wires & Connections
    ESP_G2 -- "Green | GPIO2" --> BB_R10A
    BB_R10A --- R1
    R1 --- BB_R14A
    BB_R14A --- LED1
    LED1 --- BB_R15A
    BB_R15A -- "Black | GND" --- BB_GND
    BB_GND -- "Black | Common GND" --- ESP_GND

    %% Wire Color Styling (0-indexed by link order)
    linkStyle 0 stroke:#388e3c,stroke-width:2px
    linkStyle 5 stroke:#212121,stroke-width:2px
    linkStyle 6 stroke:#212121,stroke-width:2px
```

| Component | Leg / Pin | Column | Row |
|-----------|-----------|--------|-----|
| Jumper wire from ESP32 G2 | — | col 10 | row A |
| 220Ω resistor | leg 1 | col 10 | row B |
| 220Ω resistor | leg 2 | col 14 | row B |
| LED | anode (+) | col 14 | row C |
| LED | cathode (−) | col 15 | row C |
| Jumper wire from ESP32 GND | — | col 15 | row A |

## Code

This is the longest program so far. Type it in section by section. We
will explain each part.

```cpp
// Mission 3: Build a Website
// Control an LED from a web browser.

#include <WiFi.h>
#include <WebServer.h>

// --- Section 1: Wi-Fi Settings ---
// Replace these with your actual Wi-Fi name and password.
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// --- Section 2: Web Server Setup ---
// Port 80 is the standard port for websites.
WebServer server(80);

// LED pin
int ledPin = 2;

// --- Section 3: The Web Page ---
// This is the HTML that gets sent to the browser.
// It is stored in the ESP32's flash memory with PROGMEM.
const char HTML_PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html>
<head>
  <title>Christmas Tree Controller</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      text-align: center;
      background: #1a1a2e;
      color: white;
      margin-top: 50px;
    }
    h1 { font-size: 28px; }
    .btn {
      display: inline-block;
      padding: 20px 40px;
      margin: 10px;
      font-size: 24px;
      border-radius: 12px;
      text-decoration: none;
      color: white;
    }
    .on  { background: #2ecc71; }
    .off { background: #e74c3c; }
  </style>
</head>
<body>
  <h1>Tree Controller</h1>
  <p>LED Status: Placeholder</p>
  <a href="/led/on"  class="btn on">ON</a>
  <a href="/led/off" class="btn off">OFF</a>
</body>
</html>
)HTML";

// --- Section 4: What Happens When Someone Visits the Page ---
void handleRoot() {
  server.send(200, "text/html", HTML_PAGE);
}

// --- Section 5: What Happens When Someone Clicks ON ---
void handleLedOn() {
  digitalWrite(ledPin, HIGH);
  Serial.println("LED turned ON via web");
  server.sendHeader("Location", "/");
  server.send(303);
}

// --- Section 6: What Happens When Someone Clicks OFF ---
void handleLedOff() {
  digitalWrite(ledPin, LOW);
  Serial.println("LED turned OFF via web");
  server.sendHeader("Location", "/");
  server.send(303);
}

// --- Section 7: Setup ---
void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  // Tell the server which URL goes to which function
  server.on("/", handleRoot);       // When someone visits /
  server.on("/led/on", handleLedOn);   // When someone visits /led/on
  server.on("/led/off", handleLedOff); // When someone visits /led/off

  // Start the server
  server.begin();
  Serial.println("Web server started!");
}

// --- Section 8: Main Loop ---
void loop() {
  // The server needs to check for incoming requests constantly.
  // This is like checking your mailbox over and over.
  server.handleClient();
}
```

## Code Walkthrough

This program has 8 sections. Here is what each does:

### Section 1: Wi-Fi Settings

`const char* ssid` stores your Wi-Fi network name. You must change
`"YOUR_WIFI_NAME"` to your actual Wi-Fi name (keep the quotes). Same
for the password. The ESP32 needs these to connect to your network.

### Section 2: Web Server Setup

`WebServer server(80)` creates a web server object. Port 80 is the
default port for websites — when you type a URL in your browser, it
automatically tries port 80.

### Section 3: The Web Page (HTML)

The `R"HTML( ... )HTML"` syntax is called a "raw string literal." It
lets us write multi-line text without worrying about quotes and
backslashes. Everything between `R"HTML(` and `)HTML"` is the web page.

The web page is written in HTML (the structure) and CSS (the styling).
Here is what each part does:

| HTML/CSS | What It Does |
|----------|-------------|
| `<html>` | Tells the browser this is a web page |
| `<head>` | Hidden settings (title, styling) |
| `<title>` | What shows in the browser tab |
| `<style>` | CSS — controls colors, fonts, sizes |
| `<body>` | The visible part of the page |
| `<h1>` | A large heading |
| `<p>` | A paragraph of text |
| `<a href="/led/on">` | A link that goes to the URL `/led/on` when clicked |

The CSS makes the buttons look nice: green for ON, red for OFF, with
rounded corners and a dark background.

### Sections 4-6: URL Handlers

These are functions that run when someone visits a specific URL:

| URL Visited | Function That Runs | What Happens |
|-------------|-------------------|-------------|
| `http://[IP]/` | `handleRoot()` | Sends the HTML page |
| `http://[IP]/led/on` | `handleLedOn()` | Turns LED on, redirects back to `/` |
| `http://[IP]/led/off` | `handleLedOff()` | Turns LED off, redirects back to `/` |

The `server.send(303)` with the `Location: /` header tells the browser
"go back to the main page." This way, after clicking ON, you see the
page again instead of a blank screen.

### Section 7: Setup

This connects to Wi-Fi and starts the server. The `while` loop waits
until Wi-Fi is connected, printing dots so you can see progress. When
connected, it prints the IP address — **write this down, you need it
to open the website.**

### Section 8: Main Loop

`server.handleClient()` checks if anyone is trying to visit the website.
It must be called repeatedly, so it goes in `loop()` with nothing else
blocking it. No `delay()` calls in this loop — they would make the web
server unresponsive.

## Upload and Run

1. Change `ssid` and `password` to your Wi-Fi credentials
2. In Arduino IDE, select Tools > Board > "DOIT ESP32 DEVKIT V1"
3. Upload the code
4. Open the Serial Monitor (Tools > Serial Monitor, set to 115200)
5. Wait for it to say "Connected! IP address: 192.168.x.x"
6. Write down that IP address
7. On your phone (or computer), open a web browser
8. Type `http://192.168.x.x` (whatever IP the Serial Monitor showed)
9. You should see the Tree Controller page with ON and OFF buttons
10. Tap ON - the LED turns on. Tap OFF - the LED turns off.

## Science Byte: How the Internet Works (Simplified)

When you type a website address in your browser, here is what happens:

1. **Your browser** sends a message saying "give me the page at this
   address." This message is called an HTTP request.
2. **The server** (in this case, the ESP32) receives the request and
   sends back the HTML page. This is called an HTTP response.
3. **Your browser** reads the HTML and displays it on your screen.

When you click the ON button, your browser sends a request to
`http://[IP]/led/on`. The ESP32 receives it, runs the `handleLedOn()`
function (which turns on the LED), and sends back "go back to the main
page." Your browser follows that instruction and reloads the page.

This is exactly how every website works — Amazon, YouTube, Google. The
only difference is scale: their servers are bigger and the pages are
more complex, but the fundamental process is the same.

HTTP stands for HyperText Transfer Protocol. It is the set of rules
for how browsers and servers talk to each other.

## Hands-On Challenge

1. **Change the colors:** Edit the CSS in the HTML. Make the ON button
   blue and the OFF button orange. Change the background to a dark green.
2. **Add a third button:** Add a "BLINK" button that links to `/led/blink`.
   Create a new handler function that blinks the LED 5 times before
   redirecting back.
3. **Show the LED status:** This is harder. Add a variable that tracks
   whether the LED is on or off. Modify the HTML to include the current
   status. Hint: you will need to build the HTML string in the handler
   function instead of using a fixed PROGMEM string. (This is a stretch
   challenge — it is okay to skip it and come back later.)
4. **Access from another device:** Try opening the IP address from a
   different phone or tablet on the same Wi-Fi. It should work from
   any device on your network.

## What Success Looks Like

- You can open a web browser on your phone and see a page served by the ESP32
- Tapping buttons on the webpage turns the LED on and off
- You can explain that the browser sends an HTTP request and the ESP32 responds
- You understand that each button links to a URL, and each URL runs a C++ function
- You can modify the HTML to change the page's appearance

---

## Parent Prep and Troubleshooting

### Before the Session

- Know your Wi-Fi SSID and password (have them written down)
- Make sure the ESP32 and the phone/tablet are on the SAME Wi-Fi network
- If your Wi-Fi uses 2.4 GHz and 5 GHz with the same name, the ESP32 can
  only connect to 2.4 GHz. Most routers combine them; if devices have
  trouble finding the ESP32, check your router settings.
- Read through the HTML/CSS section. If the student has never seen HTML,
  the tags may look confusing. The key insight is: HTML tags are like
  Scratch blocks — `<h1>` is a heading block, `<p>` is a text block,
  `<a>` is a link block.

### Common Problems

**"Connecting to Wi-Fi......" forever (never connects)**
- Wrong SSID or password. Wi-Fi names are case-sensitive.
- ESP32 only supports 2.4 GHz Wi-Fi. If your network is 5 GHz only, it
  will not connect. You need a 2.4 GHz network.
- Special characters in Wi-Fi password can sometimes cause issues.

**Connected but can't open the page in browser**
- Make sure you typed `http://` before the IP address. Some browsers
  try to search for the IP instead of visiting it if you skip the `http://`.
- Make sure the phone/tablet is on the same Wi-Fi network as the ESP32.
- Try a different browser.
- Some home routers isolate wireless clients (AP isolation). If so,
  devices on Wi-Fi can't talk to each other. Check router settings.

**Page loads but buttons don't do anything**
- Check the Serial Monitor — does it print "LED turned ON via web"
  when you click? If yes, the button works but the LED wiring may be wrong.
- If the Serial Monitor shows nothing, the URL handlers may not be
  registered correctly. Check `server.on()` calls in setup.

**Page loads very slowly**
- This is normal. The ESP32 is a microcontroller, not a real web server.
  It handles one request at a time and has limited memory. A page load
  might take 1-2 seconds.

**"Guru Meditation Error" or crash**
- The ESP32 ran out of memory or hit a null pointer. This usually means
  a code error. Check that all your handler functions are correct and
  that you are not accessing invalid memory. Reboot the ESP32.

### About Wi-Fi Security Note for Parents

The Wi-Fi credentials are stored in plain text in the sketch. This is
standard for Arduino/ESP32 projects. When this project is published to
GitHub, make sure the sketch uses placeholder values (`YOUR_WIFI_NAME`)
not real credentials. The sketches in this repo already use placeholders.
