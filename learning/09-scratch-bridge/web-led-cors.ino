/*
 * Hack the Christmas Tree - Learning Mission 9: Scratch Bridge
 *
 * Same as Mission 3's web server, but with CORS headers added so
 * that Scratch/TurboWarp extensions can make requests to the ESP32-S3
 * from a different origin.
 *
 * Upload this to the ESP32-S3, then use the Scratch extension
 * (extension.js in this folder) in TurboWarp Desktop to control
 * the LED from Scratch blocks.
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
 */

#include <WiFi.h>
#include <WebServer.h>

// --- Wi-Fi Settings ---
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// --- Web Server ---
WebServer server(80);

int ledPin = 2;

// --- HTML Page (same as Mission 3) ---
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

// --- Helper: Add CORS headers to every response ---
// This allows Scratch/TurboWarp (running on your computer) to
// send requests to the ESP32-S3 (on your Wi-Fi network).
// Without CORS headers, the browser would block the request.
void sendCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

// --- URL Handlers ---
void handleRoot() {
  sendCORS();
  server.send(200, "text/html", HTML_PAGE);
}

void handleLedOn() {
  sendCORS();
  digitalWrite(ledPin, HIGH);
  Serial.println("LED ON (web/Scratch)");
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleLedOff() {
  sendCORS();
  digitalWrite(ledPin, LOW);
  Serial.println("LED OFF (web/Scratch)");
  server.sendHeader("Location", "/");
  server.send(303);
}

// Handle CORS preflight requests (browsers send these before fetch)
void handleOptions() {
  sendCORS();
  server.send(204);  // No content — just the headers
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

  // CORS preflight handler for each path
  server.on("/", HTTP_OPTIONS, handleOptions);
  server.on("/led/on", HTTP_OPTIONS, handleOptions);
  server.on("/led/off", HTTP_OPTIONS, handleOptions);

  server.begin();
  Serial.println("Web server started! Ready for Scratch.");
}

// --- Main Loop ---
void loop() {
  server.handleClient();
}
