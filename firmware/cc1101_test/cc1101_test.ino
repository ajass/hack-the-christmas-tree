/*
 * CC1101 Connection Test (diagnostic version)
 *
 * Adds step-by-step prints to find where the crash happens.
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
  Serial.println("STEP 1: Serial OK");
  Serial.flush();

  Serial.println("STEP 2: Starting SPI bus...");
  Serial.flush();
  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  Serial.println("STEP 2: SPI bus started");
  Serial.flush();

  Serial.println("STEP 3: Building config...");
  Serial.flush();
  ConfigFSK_t config;
  config.frequency = 433920000;
  Serial.println("STEP 3: Config built");
  Serial.flush();

  Serial.println("STEP 4: Calling radio.begin()...");
  Serial.flush();
  int state = radio.begin(config);
  Serial.println("STEP 4: radio.begin() returned");
  Serial.flush();

  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("OK — CC1101 found. SPI working.");
  } else {
    Serial.print("FAILED (code ");
    Serial.print(state);
    Serial.println(")");
    Serial.println("Check wiring and pin assignments.");
  }
}

void loop() {
  delay(10000);
}
