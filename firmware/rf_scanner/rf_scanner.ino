/*
 * CC1101 OOK Signal Capture via RSSI Sampling — 433.92 MHz
 *
 * GDO0 pin doesn't work on this module (unverified pin mapping).
 * Instead, sample the CC1101 RSSI register at high speed to detect
 * the OOK on/off pattern. Each SPI read takes ~30us, giving enough
 * resolution for typical 2.4 kbps remote protocols.
 *
 * Usage:
 *   1. Upload sketch
 *   2. Open serial monitor at 115200
 *   3. Press a button on the remote ONCE
 *   4. Pulse timing prints automatically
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
                          SPISettings(8000000, MSBFIRST, SPI_MODE0));

void cc1101Strobe(uint8_t cmd) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(cmd);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
}

void cc1101WriteReg(uint8_t addr, uint8_t value) {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(addr);
  spi.transfer(value);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
}

// Fast RSSI read — minimal overhead
uint8_t readRSSIRaw() {
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(0x34 | 0xC0);  // RSSI status register read
  uint8_t val = spi.transfer(0x00);
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();
  return val;
}

float rawToDbm(uint8_t raw) {
  int16_t rssi;
  if (raw >= 128) rssi = ((int16_t)raw - 256) / 2 - 74;
  else rssi = raw / 2 - 74;
  return (float)rssi;
}

// RSSI threshold: above this = signal ON, below = signal OFF
// Background noise is ~-88 dBm, remote signal is ~-45 dBm
// Threshold at -65 dBm cleanly separates them
#define RSSI_THRESHOLD_RAW  2  // raw value: (threshold+74)*2 = (-65+74)*2 = 18
// Actually let's use dBm directly for clarity
#define RSSI_THRESHOLD_DBM  -65

// Capture buffer
#define MAX_SAMPLES 2000
uint16_t timings[MAX_SAMPLES];  // duration in us of each on/off period
bool states[MAX_SAMPLES];       // true = ON (signal), false = OFF (no signal)
int sampleCount = 0;

bool capturing = false;
bool lastState = false;
unsigned long lastTransition = 0;

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println();
  Serial.println("CC1101 RSSI OOK Capture — 433.92 MHz");
  Serial.println("=======================================");
  Serial.println();

  spi.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  ConfigFSK_t config;
  config.frequency = 433920000;

  Serial.print("Init... ");
  int state = radio.begin(config);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("FAILED (");
    Serial.print(state);
    Serial.println(")");
    while (true) delay(1000);
  }
  Serial.println("OK");

  radio.setOOK(true);

  // Enter RX mode
  cc1101Strobe(0x34);
  delay(10);

  // Verify RX
  // Read MARCSTATE
  spi.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_PIN, LOW);
  spi.transfer(0x35 | 0xC0);
  uint8_t marcState = spi.transfer(0x00) & 0x1F;
  digitalWrite(CS_PIN, HIGH);
  spi.endTransaction();

  Serial.print("MARCSTATE: 0x");
  Serial.print(marcState, HEX);
  Serial.println(marcState == 0x0D ? " (RX)" : " (NOT RX!)");

  // Show baseline RSSI
  uint8_t rssiRaw = readRSSIRaw();
  Serial.print("Baseline RSSI: ");
  Serial.print(rawToDbm(rssiRaw), 0);
  Serial.println(" dBm");
  Serial.print("Threshold: ");
  Serial.print(RSSI_THRESHOLD_DBM);
  Serial.println(" dBm");

  Serial.println();
  Serial.println("Ready. Press a remote button.");
  Serial.println();
}

void loop() {
  // Read RSSI
  uint8_t rssiRaw = readRSSIRaw();
  float rssi = rawToDbm(rssiRaw);
  bool signalOn = (rssi > RSSI_THRESHOLD_DBM);

  if (!capturing) {
    // Check for signal start
    if (signalOn) {
      capturing = true;
      sampleCount = 0;
      lastState = true;
      lastTransition = micros();
      Serial.println(">>> SIGNAL DETECTED — capturing...");
      Serial.print("RSSI: ");
      Serial.print(rssi, 0);
      Serial.println(" dBm");
    }

    // Idle status every 2 seconds
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 2000) {
      Serial.print("Idle | RSSI: ");
      Serial.print(rssi, 0);
      Serial.println(" dBm");
      lastPrint = millis();
    }
  } else {
    // Capturing — record transitions
    if (signalOn != lastState) {
      unsigned long now = micros();
      unsigned long duration = now - lastTransition;

      if (sampleCount < MAX_SAMPLES) {
        timings[sampleCount] = (uint16_t)(duration / 10);  // 10us units
        states[sampleCount] = lastState;
        sampleCount++;
      }

      lastState = signalOn;
      lastTransition = now;
    }

    // End capture: signal gone for >100ms, or buffer full
    if (sampleCount >= MAX_SAMPLES ||
        (!signalOn && (micros() - lastTransition > 100000))) {

      // Record final state
      if (sampleCount < MAX_SAMPLES && sampleCount > 0) {
        timings[sampleCount] = (uint16_t)((micros() - lastTransition) / 10);
        states[sampleCount] = lastState;
        sampleCount++;
      }

      // Print results
      Serial.println();
      Serial.print(">>> CAPTURED ");
      Serial.print(sampleCount);
      Serial.println(" transitions:");
      Serial.println();

      Serial.println("Idx  | State | Duration(us)");
      Serial.println("-----+-------+------------");

      unsigned long total = 0;
      for (int i = 0; i < sampleCount; i++) {
        unsigned long dur = timings[i] * 10;
        Serial.print(i);
        if (i < 10) Serial.print("    ");
        else if (i < 100) Serial.print("   ");
        else Serial.print("  ");
        Serial.print(" | ");
        Serial.print(states[i] ? "ON " : "OFF");
        Serial.print("  | ");
        Serial.println(dur);
        total += dur;
      }

      Serial.println();
      Serial.print("Total: ");
      Serial.print(sampleCount);
      Serial.print(" transitions, ");
      Serial.print(total / 1000);
      Serial.println(" ms");
      Serial.println();
      Serial.println("Ready for next capture. Press a button.");
      Serial.println();

      capturing = false;
      sampleCount = 0;
    }
  }

  // Fast poll during capture, normal poll when idle
  if (capturing) {
    // No delay — poll as fast as possible
  } else {
    delay(10);
  }
}
