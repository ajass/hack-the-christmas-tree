/*
 * Hack the Christmas Tree - Learning Mission 3: Build a Website
 *
 * The ESP32-S3 hosts a web server that serves a control page.
 * Buttons on the page turn an LED on and off via HTTP requests.
 *
 * Board: ESP32-S3 N16R8
 * FQBN:  esp32:esp32:esp32s3
 *
 * LED: GPIO2
 * Wi-Fi: Client mode (connects to your home network)
 *
 * Before uploading:
 *   - Change ssid to your Wi-Fi network name
 *   - Change password to your Wi-Fi password
 *   - Keep the quotes around the name and password
 *
 * After uploading:
 *   - Open Serial Monitor at 115200 baud
 *   - Note the IP address that is printed
 *   - Open that IP in a web browser on the same Wi-Fi network
 */

#include <WiFi.h>
#include <WebServer.h>

// --- Wi-Fi Settings ---
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// --- Web Server ---
WebServer server(80);

int ledPin = 2;

// --- HTML Page ---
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
  <p>Control the LED below:</p>
  <a href="/led/on"  class="btn on">ON</a>
  <a href="/led/off" class="btn off">OFF</a>
</body>
</html>
)HTML";

// --- URL Handlers ---
void handleRoot() {
  server.send(200, "text/html", HTML_PAGE);
}

void handleLedOn() {
  digitalWrite(ledPin, HIGH);
  Serial.println("LED ON via web");
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleLedOff() {
  digitalWrite(ledPin, LOW);
  Serial.println("LED OFF via web");
  server.sendHeader("Location", "/");
  server.send(303);
}

// --- Setup ---
void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/led/on", handleLedOn);
  server.on("/led/off", handleLedOff);

  server.begin();
  Serial.println("Web server started!");
}

// --- Main Loop ---
void loop() {
  server.handleClient();
}
