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
// CS   = GPIO10 (J1-16)
// GDO0 = GPIO4  (J1-4)
// RST  = not connected
// GDO2 = not connected
// SCK  = GPIO12 (J1-18) — default FSPI on S3
// MISO = GPIO13 (J1-19) — default FSPI on S3
// MOSI = GPIO11 (J1-17) — default FSPI on S3

CC1101 radio = new Module(10, 4, RADIOLIB_NC, RADIOLIB_NC);

// Frequencies to scan (Hz)
const uint32_t frequencies[] = {
  433920000,  // 433.92 MHz
  315000000,  // 315.00 MHz
  868300000,  // 868.30 MHz
  915000000,  // 915.00 MHz
};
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

  // Enable OOK modulation (common for cheap remotes)
  radio.setOOK(true);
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
      Serial.print(frequencies[currentFreq] / 1000000.0);
      Serial.println(" MHz");
      Serial.println();
    }

    Serial.println("=== SIGNAL DETECTED ===");
    Serial.print("Frequency: ");
    Serial.print(frequencies[currentFreq] / 1000000.0);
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

    Serial.print("LQI: ");
    Serial.println(radio.getLQI());

    Serial.println("=========================");
    Serial.println();

  } else if (state != RADIOLIB_ERR_RX_TIMEOUT) {
    // Some error other than timeout
    // Don't spam the log for timeouts (normal when no signal)
    if (state != RADIOLIB_ERR_CRC_MISMATCH) {
      Serial.print("Receive error (code ");
      Serial.print(state);
      Serial.print(") at ");
      Serial.print(frequencies[currentFreq] / 1000000.0);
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
