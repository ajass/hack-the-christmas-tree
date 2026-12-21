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
 *
 * The scanner starts at 433.92 MHz (most common for cheap remotes).
 * If no signal is received within 30 seconds, it tries the next
 * frequency. When it finds activity, it stays on that frequency.
 *
 * Note: RadioLib's packet receive expects formatted packets with
 * sync words and preamble. Many cheap remotes use raw OOK with
 * simple encoders (EV1527, PT2262) that may not decode as clean
 * packets. If you see RSSI activity but no decoded data, the
 * frequency is right but we need to switch to raw OOK receive
 * mode in the next firmware iteration.
 */

#include <RadioLib.h>

// Pin assignments (J1 left header)
#define CS_PIN   10   // J1-16
#define GDO0_PIN  4   // J1-4
#define SCK_PIN   12  // J1-18
#define MISO_PIN  13  // J1-19
#define MOSI_PIN  11  // J1-17

SPIClass spi(FSPI);
CC1101 radio = new Module(CS_PIN, GDO0_PIN, MISO_PIN, SCK_PIN, spi,
                          SPISettings(2000000, MSBFIRST, SPI_MODE0));

// Frequencies to scan (MHz)
const float frequencies[] = {433.92, 315.00, 868.30, 915.00};
const int numFreqs = 4;
int currentFreq = 0;

// Timing
unsigned long lastChange = 0;
const unsigned long SCAN_TIMEOUT = 30000;  // 30 seconds per frequency
bool locked = false;  // true once we find the right frequency

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println();
  Serial.println("CC1101 RF Scanner — Receive Only");
  Serial.println("=================================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  setFrequency(frequencies[currentFreq]);
  lastChange = millis();
}

void setFrequency(float freq) {
  Serial.print("Listening on ");
  Serial.print(freq);
  Serial.println(" MHz");
  Serial.println("Press buttons on the remote...");
  Serial.println();

  int state = radio.begin(freq, 2.4, 5.0, 1000);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("Init failed (code ");
    Serial.print(state);
    Serial.println(")");
    Serial.println("Check wiring. Halting.");
    while (true) { delay(1000); }
  }
}

void loop() {
  // Try to receive a packet
  String str;
  int state = radio.receive(str);

  if (state == RADIOLIB_ERR_NONE) {
    // Got a packet — lock onto this frequency
    if (!locked) {
      locked = true;
      Serial.println("*** FREQUENCY LOCKED ***");
      Serial.print("Active frequency: ");
      Serial.print(frequencies[currentFreq]);
      Serial.println(" MHz");
      Serial.println();
    }

    Serial.println("=== SIGNAL DETECTED ===");
    Serial.print("Frequency: ");
    Serial.print(frequencies[currentFreq]);
    Serial.println(" MHz");

    // Print raw data as hex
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

    Serial.println("=========================");
    Serial.println();

  } else if (state != RADIOLIB_ERR_RX_TIMEOUT) {
    // Some error other than timeout
    // Don't spam the log for timeouts (normal when no signal)
    if (state != RADIOLIB_ERR_CRC_MISMATCH) {
      Serial.print("Receive error (code ");
      Serial.print(state);
      Serial.print(") at ");
      Serial.print(frequencies[currentFreq]);
      Serial.println(" MHz");
    }
  }

  // If not locked and timeout expired, try next frequency
  if (!locked && (millis() - lastChange > SCAN_TIMEOUT)) {
    currentFreq = (currentFreq + 1) % numFreqs;
    Serial.println("--- No signal. Switching frequency. ---");
    setFrequency(frequencies[currentFreq]);
    lastChange = millis();
  }

  delay(10);
}
