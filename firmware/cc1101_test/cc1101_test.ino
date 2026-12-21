/*
 * CC1101 Connection Test
 *
 * Verifies SPI communication between ESP32-S3 and CC1101.
 * Does NOT receive or transmit RF — just checks the wiring.
 *
 * Wiring: see 04-wiring-guide.md
 * All connections on ESP32-S3 J1 (left header)
 */

#include <RadioLib.h>
#include <SPI.h>

#define CS_PIN   10   // J1-16
#define GDO0_PIN  4   // J1-4
#define SCK_PIN   12  // J1-18
#define MISO_PIN  13  // J1-19
#define MOSI_PIN  11  // J1-17

SPIClass spi(FSPI);
CC1101 radio = new Module(CS_PIN, GDO0_PIN, MISO_PIN, SCK_PIN, spi,
                          SPISettings(2000000, MSBFIRST, SPI_MODE0));

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("CC1101 Connection Test");
  Serial.println("=======================");

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);

  ConfigFSK_t config;
  config.frequency = 433920000;  // 433.92 MHz in Hz

  Serial.print("Initializing CC1101... ");
  Serial.flush();
  int state = radio.begin(config);

  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("OK");
    Serial.println("CC1101 chip found. SPI communication working.");
    Serial.println("Ready for rf_scanner sketch.");
  } else {
    Serial.print("FAILED (code ");
    Serial.print(state);
    Serial.println(")");
    Serial.println();
    Serial.println("Troubleshooting:");
    Serial.println("  1. VCC on 3V3 (J1-1), NOT 5V (J1-21)");
    Serial.println("  2. GND on J1-22");
    Serial.println("  3. SCK=GPIO12, MISO=GPIO13, MOSI=GPIO11, CSN=GPIO10");
    Serial.println("  4. Check Dupont wires to CC1101 header pins");
  }
}

void loop() {
  delay(10000);
}
