/*
 * CC1101 RF Scanner — Receive Only
 *
 * Listens for RF signals from the Christmas tree remote.
 * Cycles through common sub-GHz frequencies until it finds activity.
 * Does NOT transmit. Receive only.
 *
 * Wiring: see 04-wiring-guide.md
 * All connections on ESP32-S3 J1 (left header)
 *
 * Usage:
 *   1. Flash this sketch
 *   2. Open serial monitor at 115200 baud
 *   3. Press buttons on the tree remote
 *   4. Watch for "SIGNAL DETECTED" messages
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

// Frequencies to scan (Hz)
const uint32_t frequencies[] = {
  433920000,  // 433.92 MHz
  315000000,  // 315.00 MHz
  868300000,  // 868.30 MHz
  915000000,  // 915.00 MHz
};
const int numFreqs = 4;
int currentFreq = 0;

unsigned long lastChange = 0;
const unsigned long SCAN_TIMEOUT = 30000;
bool locked = false;

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("CC1101 RF Scanner — Receive Only");
  Serial.println("=================================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  setFrequency(frequencies[currentFreq]);
  lastChange = millis();
}

void setFrequency(uint32_t freqHz) {
  float freqMHz = freqHz / 1000000.0;

  Serial.print("Listening on ");
  Serial.print(freqMHz);
  Serial.println(" MHz");
  Serial.println("Press buttons on the remote...");
  Serial.println();

  ConfigFSK_t config;
  config.frequency = freqHz;

  int state = radio.begin(config);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("Init failed (code ");
    Serial.print(state);
    Serial.println(")");
    Serial.println("Check wiring. Halting.");
    while (true) { delay(1000); }
  }

  radio.setOOK(true);
}

void loop() {
  String str;
  int state = radio.receive(str);

  if (state == RADIOLIB_ERR_NONE) {
    if (!locked) {
      locked = true;
      Serial.println("*** FREQUENCY LOCKED ***");
      Serial.print("Active frequency: ");
      Serial.print(frequencies[currentFreq] / 1000000.0);
      Serial.println(" MHz");
      Serial.println();
    }

    Serial.println("=== SIGNAL DETECTED ===");
    Serial.print("Frequency: ");
    Serial.print(frequencies[currentFreq] / 1000000.0);
    Serial.println(" MHz");

    Serial.print("Data (hex): ");
    for (unsigned int i = 0; i < str.length(); i++) {
      Serial.print(str[i], HEX);
      Serial.print(" ");
    }
    Serial.println();

    Serial.print("Length: ");
    Serial.print(str.length());
    Serial.println(" bytes");

    Serial.print("RSSI: ");
    Serial.print(radio.getRSSI());
    Serial.println(" dBm");

    Serial.print("LQI: ");
    Serial.println(radio.getLQI());

    Serial.println("=========================");
    Serial.println();

  } else if (state != RADIOLIB_ERR_RX_TIMEOUT) {
    if (state != RADIOLIB_ERR_CRC_MISMATCH) {
      Serial.print("Receive error (code ");
      Serial.print(state);
      Serial.print(") at ");
      Serial.print(frequencies[currentFreq] / 1000000.0);
      Serial.println(" MHz");
    }
  }

  if (!locked && (millis() - lastChange > SCAN_TIMEOUT)) {
    currentFreq = (currentFreq + 1) % numFreqs;
    Serial.println("--- No signal. Switching frequency. ---");
    setFrequency(frequencies[currentFreq]);
    lastChange = millis();
  }

  delay(10);
}
