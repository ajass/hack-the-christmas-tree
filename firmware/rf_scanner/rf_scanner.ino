/*
 * CC1101 RF Scanner — 433.92 MHz Receive Only
 *
 * Monitors RSSI for signal activity and attempts packet receive.
 * Does NOT transmit.
 *
 * Usage:
 *   1. Flash this sketch
 *   2. Open serial monitor at 115200 baud
 *   3. Press buttons on the tree remote
 *   4. Watch RSSI spike when remote transmits
 */

#include <RadioLib.h>
#include <SPI.h>

#define CS_PIN   10
#define GDO0_PIN  4
#define SCK_PIN   12
#define MISO_PIN  13
#define MOSI_PIN  11

SPIClass spi(FSPI);
CC1101 radio = new Module(CS_PIN, GDO0_PIN, MISO_PIN, SCK_PIN, spi,
                          SPISettings(2000000, MSBFIRST, SPI_MODE0));

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("CC1101 RF Scanner — 433.92 MHz");
  Serial.println("================================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);

  ConfigFSK_t config;
  config.frequency = 433920000;

  Serial.print("Initializing... ");
  int state = radio.begin(config);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("FAILED (code ");
    Serial.print(state);
    Serial.println(")");
    while (true) { delay(1000); }
  }
  Serial.println("OK");

  radio.setOOK(true);

  Serial.println("Listening. Press buttons on the remote.");
  Serial.println("RSSI will spike when a signal is detected.");
  Serial.println();
}

void loop() {
  // Read RSSI (signal strength)
  float rssi = radio.getRSSI();

  // Print RSSI bar — spike means signal activity
  Serial.print("RSSI: ");
  Serial.print(rssi);
  Serial.print(" dBm  ");

  // Visual bar
  int bars = map(constrain(rssi + 120, 0, 120), 0, 120, 0, 40);
  for (int i = 0; i < bars; i++) Serial.print("#");
  for (int i = bars; i < 40; i++) Serial.print(" ");

  // Flag if signal is strong
  if (rssi > -70) {
    Serial.print("  <<< SIGNAL");
  }

  Serial.println();

  // Also try to receive a packet
  String str;
  int state = radio.receive(str);

  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("=== PACKET RECEIVED ===");
    Serial.print("Data (hex): ");
    for (unsigned int i = 0; i < str.length(); i++) {
      Serial.print(str[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
    Serial.print("Length: ");
    Serial.print(str.length());
    Serial.println(" bytes");
    Serial.print("LQI: ");
    Serial.println(radio.getLQI());
    Serial.println("========================");
  }

  delay(100);
}
