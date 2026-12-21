/*
 * CC1101 Connection Test
 *
 * Verifies SPI communication between ESP32-S3 and CC1101.
 * Does NOT receive or transmit RF — just checks the wiring.
 *
 * Wiring: see 04-wiring-guide.md
 * All connections on ESP32-S3 J1 (left header)
 *
 * Expected output if wiring is correct:
 *   CC1101 Connection Test
 *   Initializing... OK
 *   CC1101 chip found. SPI communication working.
 *
 * If you get "FAILED", check:
 *   - VCC is on 3V3 (not 5V)
 *   - GND is connected
 *   - SCK, MISO, MOSI, CSN wires are not swapped
 *   - Board silkscreen matches the J1 pin layout
 */

#include <RadioLib.h>

// Pin assignments (J1 left header)
// CS   = GPIO10 (J1-16)
// GDO0 = GPIO4  (J1-4)
// RST  = not connected
// GDO2 = not connected
// SCK  = GPIO12 (J1-18) — default FSPI on S3
// MISO = GPIO13 (J1-19) — default FSPI on S3
// MOSI = GPIO11 (J1-17) — default FSPI on S3

CC1101 radio = new Module(10, 4, RADIOLIB_NC, RADIOLIB_NC);

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println();
  Serial.println("CC1101 Connection Test");
  Serial.println("=======================");

  // New RadioLib API: use ConfigFSK_t struct
  ConfigFSK_t config;
  config.frequency = 433920000;  // 433.92 MHz in Hz

  Serial.print("Initializing CC1101... ");
  int state = radio.begin(config);

  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("OK");
    Serial.println("CC1101 chip found. SPI communication working.");
    Serial.println();
    Serial.println("Wiring is correct. Ready for rf_scanner sketch.");
  } else {
    Serial.print("FAILED (code ");
    Serial.print(state);
    Serial.println(")");
    Serial.println();
    Serial.println("Troubleshooting:");
    Serial.println("  1. Check VCC is on 3V3 (J1-1), NOT 5V (J1-21)");
    Serial.println("  2. Check GND is on J1-22");
    Serial.println("  3. Check SCK=GPIO12, MISO=GPIO13, MOSI=GPIO11, CSN=GPIO10");
    Serial.println("  4. Verify board silkscreen matches J1 pin layout");
    Serial.println("  5. Check Dupont wire connections to CC1101 header pins");
  }
}

void loop() {
  // Nothing to do — test runs in setup()
  delay(10000);
}
